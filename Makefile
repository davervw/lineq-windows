CC ?= cc
CPPFLAGS ?=
CFLAGS ?= -O2
LDFLAGS ?=
LDLIBS ?= -lm

LINUX_X64_SOURCES = frac.c gcf.c linefns.c main.c plot_console_text.c
LINUX_X64_FLAGS = -m64 -std=c11 -Wall -Wextra -Wpedantic
LINUX_X64_OUTPUT = build/linux-x64/LineEquations

.PHONY: linux-x64

linux-x64: $(LINUX_X64_OUTPUT)

$(LINUX_X64_OUTPUT): $(LINUX_X64_SOURCES) frac.h gcf.h linefns.h plot_console.h
	mkdir -p $(@D)
	$(CC) $(CPPFLAGS) $(CFLAGS) $(LINUX_X64_FLAGS) $(LDFLAGS) -o $@ $(LINUX_X64_SOURCES) $(LDLIBS)
