CC = gcc
CFLAGS ?= -std=c11 -O2 -Wall -Wextra -Wpedantic
LDLIBS += -lm
BUILD = ../../build
PROGRAM = $(BUILD)/4.3-huffman
SOURCES = 4.3-huffman.c support/4.3-main.c support/4.3-input.c support/4.3-tables.c support/4.3-tree.c support/4.3-compare.c ../lab-viewer.c
HEADERS = support/4.3.h ../lab-table.h ../lab-viewer.h
BASELINES = $(BUILD)/4.3-shannon.o $(BUILD)/4.3-fano.o
VIEWER_LIBS =
ifeq ($(OS),Windows_NT)
VIEWER_LIBS = -lshell32
endif

.PHONY: all run report clean
.DELETE_ON_ERROR:

all: $(PROGRAM)

$(BUILD):
	mkdir -p "$@"

$(BUILD)/4.3-shannon.o: ../4.1-shannon/4.1-shannon.c ../4.1-shannon/support/4.1.h Makefile | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) -Dmake_codes=shannon_make_codes -c "$<" -o "$@"

$(BUILD)/4.3-fano.o: ../4.2-fano/4.2-fano.c ../4.2-fano/support/4.2.h Makefile | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) -Dmake_codes=fano_make_codes -c "$<" -o "$@"

$(PROGRAM): $(SOURCES) $(HEADERS) $(BASELINES) Makefile | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) $(SOURCES) $(BASELINES) $(LDFLAGS) $(LDLIBS) $(VIEWER_LIBS) -o "$@"

run: $(PROGRAM)
	$(PROGRAM)

report: $(PROGRAM)
	SAOD_NO_BROWSER=1 $(PROGRAM) > "$(BUILD)/4.3-results.txt"

clean:
	rm -f "$(PROGRAM)" $(BASELINES) "$(BUILD)/4.3-huffman-tree.svg" "$(BUILD)/4.3-results.txt"
