CC = gcc
CFLAGS ?= -std=c11 -O2 -Wall -Wextra -Wpedantic
LDLIBS += -lm
BUILD = ../../build
PROGRAM = $(BUILD)/4.1-shannon
SOURCES = 4.1-shannon.c support/4.1-main.c support/4.1-input.c support/4.1-tables.c support/4.1-svg.c ../lab-viewer.c
HEADERS = support/4.1.h ../lab-table.h ../lab-viewer.h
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
	SAOD_NO_BROWSER=1 $(PROGRAM) > "$(BUILD)/4.1-results.txt"

clean:
	rm -f "$(PROGRAM)" "$(BUILD)/4.1-shannon-tree.svg" "$(BUILD)/4.1-results.txt"
