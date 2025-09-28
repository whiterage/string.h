
SHELL   := /bin/bash
CC      ?= clang
CFLAGS  ?= -std=c11 -O0 -g -Wall -Wextra -Werror
INC     := -I.


CHECK_CFLAGS := $(shell pkg-config --cflags check 2>/dev/null)
CHECK_LIBS   := $(shell pkg-config --libs   check 2>/dev/null)


STR_DIR   := command_string
SPF_DIR   := sprintf
BUILD_DIR := build
OBJ_DIR   := $(BUILD_DIR)/obj
TEST_DIR  := test


STR_SRCS  := $(wildcard $(STR_DIR)/*.c)
SPF_SRCS  := $(wildcard $(SPF_DIR)/*.c)
LIB_SRCS  := $(STR_SRCS) $(SPF_SRCS)

STR_OBJS  := $(patsubst $(STR_DIR)/%.c,$(OBJ_DIR)/$(STR_DIR)/%.o,$(STR_SRCS))
SPF_OBJS  := $(patsubst $(SPF_DIR)/%.c,$(OBJ_DIR)/$(SPF_DIR)/%.o,$(SPF_SRCS))
LIB_OBJS  := $(STR_OBJS) $(SPF_OBJS)

LIB_NAME  := s21_string.a
LIB_PATH  := $(BUILD_DIR)/$(LIB_NAME)

TEST_SRCS := $(wildcard $(TEST_DIR)/*.c)
TEST_BINS := $(patsubst $(TEST_DIR)/%.c,$(TEST_DIR)/%,$(TEST_SRCS))


CLANG_FORMAT ?= clang-format
CPPCHECK     ?= cppcheck
CPPCHECK_OPTS = --enable=all --std=c11 --inconclusive --quiet \
                --suppress=missingIncludeSystem \
                --suppress=normalCheckLevelMaxBranches \
                -I. $(INC) \
                $(STR_DIR) $(SPF_DIR) $(TEST_DIR)
VALGRIND     ?= valgrind
UNAME_S      := $(shell uname -s)

SRC_EXTS     := c h
SRC_GLOBS    := $(foreach e,$(SRC_EXTS),$(STR_DIR)/*.$(e)) \
                 $(foreach e,$(SRC_EXTS),$(SPF_DIR)/*.$(e)) \
                 $(foreach e,$(SRC_EXTS),$(TEST_DIR)/*.$(e))
SOURCES_ALL  := $(wildcard $(SRC_GLOBS))


.PHONY: all lib tests test clean coverage fmt fmt-check cppcheck memcheck ci


all: $(LIB_PATH) $(TEST_BINS)


$(LIB_PATH): $(LIB_OBJS)
	@mkdir -p $(BUILD_DIR)
	ar rcs $@ $^
	ranlib $@

$(OBJ_DIR)/$(STR_DIR)/%.o: $(STR_DIR)/%.c
	@mkdir -p $(OBJ_DIR)/$(STR_DIR)
	$(CC) $(CFLAGS) $(INC) -c $< -o $@

$(OBJ_DIR)/$(SPF_DIR)/%.o: $(SPF_DIR)/%.c
	@mkdir -p $(OBJ_DIR)/$(SPF_DIR)
	$(CC) $(CFLAGS) $(INC) -c $< -o $@

s21_string.a: $(LIB_PATH)
	@cp -f $(LIB_PATH) $@


$(TEST_DIR)/%: $(TEST_DIR)/%.c $(LIB_PATH)
	$(CC) $(CFLAGS) $(INC) $(CHECK_CFLAGS) -o $@ $< $(LIB_PATH) $(CHECK_LIBS) -lm

tests: $(TEST_BINS)
	@set -e; for t in $(TEST_BINS); do echo ">> $$t"; ./$$t; done

test: tests


gcov_report: clean
	$(MAKE) CFLAGS="$(CFLAGS) --coverage" $(LIB_PATH)
	@for t in $(TEST_SRCS); do \
	  exe="$(TEST_DIR)/$$(basename $${t} .c)"; \
	  $(CC) $(CFLAGS) --coverage $(INC) $(CHECK_CFLAGS) -o $$exe $$t $(LIB_PATH) $(CHECK_LIBS) -lm; \
	done
	@set -e; for t in $(TEST_BINS); do ./$$t; done
	@mkdir -p $(BUILD_DIR)/coverage && \
	 (gcovr -r . --html --html-details -o $(BUILD_DIR)/coverage/index.html || echo "gcovr not found")


fmt:
	@$(CLANG_FORMAT) -i $(SOURCES_ALL)

fmt-check:
	@$(CLANG_FORMAT) --Werror --dry-run $(SOURCES_ALL)


.PHONY: cppcheck
cppcheck:
	@echo "Running cppcheck..."
	@$(CPPCHECK) --enable=all --std=c11 --inconclusive --quiet \
	  --suppress=missingIncludeSystem \
	  -I. $(INC) \
	  $(STR_DIR) $(SPF_DIR) $(TEST_DIR)


memcheck: $(TEST_BINS)
ifeq ($(UNAME_S),Darwin)
	@echo "Using leaks (macOS)"
	@set -e; for t in $(TEST_BINS); do \
	  echo ">>> leaks $$t"; \
	  leaks --atExit -- $$t >/dev/null || { echo "Leaks found in $$t"; exit 1; }; \
	done
else
	@echo "Using Valgrind"
	@$(VALGRIND) --leak-check=full --show-leak-kinds=all \
	            --errors-for-leak-kinds=all --track-origins=yes \
	            --error-exitcode=1 $(TEST_BINS)
endif


ci: fmt-check cppcheck tests memcheck
	@echo "✓ All checks passed"


clean:
	rm -rf $(BUILD_DIR) $(TEST_BINS)
	@find $(TEST_DIR) -type f \( -name '*.gcda' -o -name '*.gcno' -o -name '*.gcov' \) -delete 2>/dev/null || true
	@find .          -type f \( -name '*.gcda' -o -name '*.gcno' -o -name '*.gcov' \) -delete 2>/dev/null || true
	@find $(TEST_DIR) -type d -name '*.dSYM' -prune -exec rm -rf {} + 2>/dev/null || true
	@find .           -type d -name '*.dSYM' -prune -exec rm -rf {} + 2>/dev/null || true