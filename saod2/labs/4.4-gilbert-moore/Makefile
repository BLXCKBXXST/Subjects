CC = gcc
CFLAGS ?= -std=c11 -O2 -Wall -Wextra -Wpedantic
LDLIBS += -lm
BUILD = ../../build
PROGRAM = $(BUILD)/4.4-gilbert-moore
SOURCES = 4.4-gilbert-moore.c support/4.4-main.c support/4.4-input.c support/4.4-tables.c support/4.4-tree.c support/4.4-compare.c ../lab-viewer.c
HEADERS = support/4.4.h ../lab-table.h ../lab-viewer.h
BASELINES = $(BUILD)/4.4-shannon.o $(BUILD)/4.4-fano.o $(BUILD)/4.4-huffman.o
VIEWER_LIBS =
ifeq ($(OS),Windows_NT)
VIEWER_LIBS = -lshell32
endif

.PHONY: all run report clean
.DELETE_ON_ERROR:

all: $(PROGRAM)

$(BUILD):
	mkdir -p "$@"

$(BUILD)/4.4-shannon.o: ../4.1-shannon/4.1-shannon.c ../4.1-shannon/support/4.1.h Makefile | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) -Dmake_codes=shannon_make_codes -c "$<" -o "$@"

$(BUILD)/4.4-fano.o: ../4.2-fano/4.2-fano.c ../4.2-fano/support/4.2.h Makefile | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) -Dmake_codes=fano_make_codes -c "$<" -o "$@"

$(BUILD)/4.4-huffman.o: ../4.3-huffman/4.3-huffman.c ../4.3-huffman/support/4.3.h Makefile | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) -Dmake_codes=huffman_make_codes -c "$<" -o "$@"

$(PROGRAM): $(SOURCES) $(HEADERS) $(BASELINES) Makefile | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) $(SOURCES) $(BASELINES) $(LDFLAGS) $(LDLIBS) $(VIEWER_LIBS) -o "$@"

run: $(PROGRAM)
	$(PROGRAM)

report: $(PROGRAM)
	SAOD_NO_BROWSER=1 $(PROGRAM) > "$(BUILD)/4.4-results.txt"

clean:
	rm -f "$(PROGRAM)" $(BASELINES) "$(BUILD)/4.4-gilbert-moore-tree.svg" "$(BUILD)/4.4-results.txt"
