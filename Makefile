#
#	Makefile for native Monte Carlo builds with Signaloid UxHw support.
#
#	Copyright (c) 2026, Signaloid.
#
#	Targets:
#	  local-build        - Build for native execution with the GSL compat layer
#	  local-run          - Build and run Monte Carlo for output 0
#	  clean              - Remove build artifacts
#

#
#	Include `config.mk` first, so that the variables it sets cannot
#	overwrite the ones this Makefile defines below. `config.mk` is the
#	source list shared with the Signaloid cloud build.
#
include src/config.mk

CC = gcc
CXX = g++

#
#	Use `gnu11` rather than `c11`: the UxHw compatibility shim calls the
#	POSIX `random()` and `srandom()`, which a strict ISO C dialect does
#	not declare.
#
CFLAGS = -std=gnu11 -Wall -Wextra -O2 -Isrc

#
#	`config.mk` sets `CXXFLAGS` for the Signaloid cloud compiler. Those flags
#	(`-mlong-double-64`, `-Wno-literal-range`) do not suit a native `g++`
#	build against the system QuantLib, so replace them here. Current
#	QuantLib releases (1.36 and later, as shipped by Ubuntu 26.04, Homebrew
#	and MacPorts) require C++17.
#
CXXFLAGS = -std=c++17 -Wall -Wextra -O2 -Isrc
LDFLAGS = -lQuantLib -lm -lgsl -lgslcblas

#
#	Platform-specific paths. On macOS, GSL and QuantLib are not on the
#	default search path, so locate them under MacPorts (/opt/local),
#	Homebrew on Apple Silicon (/opt/homebrew) or Homebrew on Intel
#	(/usr/local).
#
UNAME := $(shell uname)
ifeq ($(UNAME), Darwin)
    ifneq ($(wildcard /opt/local/include/gsl),)
        CFLAGS   += -I/opt/local/include
        CXXFLAGS += -I/opt/local/include
        LDFLAGS  += -L/opt/local/lib
    else ifneq ($(wildcard /opt/homebrew/include/gsl),)
        CFLAGS   += -I/opt/homebrew/include
        CXXFLAGS += -I/opt/homebrew/include
        LDFLAGS  += -L/opt/homebrew/lib
    else ifneq ($(wildcard /usr/local/include/gsl),)
        CFLAGS   += -I/usr/local/include
        CXXFLAGS += -I/usr/local/include
        LDFLAGS  += -L/usr/local/lib
    endif
endif

SRCDIR = src
BUILDDIR = build
TARGET = demo-native-mc

#
#	`config.mk` omits `uxhw.c`, because the Signaloid cloud compiler
#	provides the UxHw API natively. The native Monte Carlo build has to
#	compile the compatibility shim in explicitly.
#
SOURCES := $(addprefix $(SRCDIR)/,$(SOURCES)) $(SRCDIR)/uxhw.c

OBJECTS = $(patsubst $(SRCDIR)/%.cpp,$(BUILDDIR)/%.o,$(SOURCES:$(SRCDIR)/%.c=$(BUILDDIR)/%.o))

#
#	Have the compiler write a `.d` file next to each object, listing the
#	headers it included, so that editing a header such as `kernel.h`
#	rebuilds every object that uses it. `-MP` adds an empty rule per
#	header, so deleting a header does not break the build.
#
DEPFLAGS = -MMD -MP
DEPENDENCIES = $(OBJECTS:.o=.d)

.PHONY: all build-local local-build run-local local-run clean

all: local-build

local-build: $(TARGET)

#
#	Link with `g++` so that the C++ standard library that QuantLib needs is
#	pulled in.
#
$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS)

$(BUILDDIR)/%.o: $(SRCDIR)/%.c | $(BUILDDIR)
	$(CC) $(CFLAGS) $(DEPFLAGS) -c -o $@ $<

$(BUILDDIR)/%.o: $(SRCDIR)/%.cpp | $(BUILDDIR)
	$(CXX) $(CXXFLAGS) $(DEPFLAGS) -c -o $@ $<

$(BUILDDIR):
	mkdir -p $(BUILDDIR)

run-local: local-build
	./$(TARGET) -M 10000 -S 0 -T

build-local: local-build

local-run: run-local

clean:
	rm -rf $(BUILDDIR) $(TARGET)

-include $(DEPENDENCIES)
