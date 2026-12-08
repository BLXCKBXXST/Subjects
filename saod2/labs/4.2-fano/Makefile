CC = gcc
CFLAGS ?= -std=c11 -O2 -Wall -Wextra -Wpedantic
LDLIBS += -lm
BUILD = ../../build
PROGRAM = $(BUILD)/4.2-fano
SOURCES = 4.2-fano.c support/4.2-main.c support/4.2-input.c support/4.2-tables.c support/4.2-svg.c ../lab-viewer.c
HEADERS = support/4.2.h ../lab-table.h ../lab-viewer.h
VIEWER_LIBS =
ifeq ($(OS),Windows_NT)
VIEWER_LIBS = -lshell32
endif

.PHONY: all run report clean
.DELETE_ON_ERROR:

all: $(PROGRAM)

$(BUILD):
	mkdir -p "$@"

$(PROGRAM): $(SOURCES) $(HEADERS) Makefile | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) $(SOURCES) $(LDFLAGS) $(LDLIBS) $(VIEWER_LIBS) -o "$@"

run: $(PROGRAM)
	$(PROGRAM)

report: $(PROGRAM)
	SAOD_NO_BROWSER=1 $(PROGRAM) > "$(BUILD)/4.2-results.txt"

clean:
	rm -f "$(PROGRAM)" "$(BUILD)/4.2-fano-tree.svg" "$(BUILD)/4.2-fano-a2-tree.svg" "$(BUILD)/4.2-results.txt"
