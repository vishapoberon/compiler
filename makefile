# Vishap Oberon master makefile.
#
# Makes sure configuration parameters are up to date and then hands off
# to src/tools/make/oberon.mk.

# Installation paths. The default is a conventional local Unix installation.
# Set INSTALLDIR explicitly to retain the historical self-contained layout,
# for example: INSTALLDIR=/opt/voc make.
PREFIX      ?=
DESTDIR     ?=
INSTALLDIR  ?=
BINDIR      ?=
LIBDIR      ?=

# The configurator applies defaults and resolves PREFIX versus explicit paths.
CONFIG_PATHS = PREFIX='$(PREFIX)' INSTALLDIR='$(INSTALLDIR)' BINDIR='$(BINDIR)' LIBDIR='$(LIBDIR)'




# To build and install the Oberon compiler and library on a Unix based
# OS (Linux/Mac/BSD etc.) or on cygwin, run:
#
#   make
#
# On FreeBSD use gmake; bundled tool makefiles require GNU make functions.
#
# To override your OSs default C compiler, first run
#
#   export CC=compiler
#
# Where compiler is one of:
#
#   clang
#   gcc
#   tcc
#   i686-w64-mingw32-gcc        (32 bit cygwin only)
#   x86_64-w64-mingw32-gcc      (64 bit cygwin only)
#
# (To build on native Windows use make.cmd, not this makefile. Make.cmd automatically
# assumes use of the Microsoft compiler cl.)




# C compiler data models and sizes and alignments of Oberon types.
#
# There are just three distinct data models that we build for:
#
#    44  -  32 bit pointers, 32 bit alignment
#    48  -  32 bit pointers, 64 bit alignment
#    88  -  64 bit pointers, 64 bit alignment
#
# Meaning of n bit alignment:
#
#    Individual variables of up to n bits are aligned in memory to
#    whole multiples of their own size, rounded up to a power of two.
#    Variables larger than n bits are aligned to n bits.
#
#    (n will always be a power of 2).
#
# Thus:
#
#                  Size     32 bit alignment   64 bit alignment
#                --------   ----------------   ----------------
# CHAR            1 byte         1 byte             1 byte
# INTEGER         4 bytes        4 bytes            4 bytes
# LONGINT         8 bytes        4 bytes            8 bytes
#
# Note that in practice for 32 and 64 bit systems, this only affects
# LONGINT.
#
# C data model names:
#
# name           32 bit types            64 bit types         alignment
# ---------   ------------------   ------------------------   ---------
# ILP32       int, long, pointer   long long                  32 or 64
# LP64        int                  long, long long, pointer      64
# LLP64       int, long            long long                     64




# Default target: complete build and confidence tests.
all:

# Display build and installation targets
usage:
	@echo ""
	@echo Usage:
	@echo ""
	@echo "  make"
	@echo ""
	@echo "      Does a full, clean build, and runs confidence tests."
	@echo "      An installation directory image is left in the local repository install directory."
	@echo ""
	@echo "Targets for building and installation:"
	@echo "  make clean         - Clean out the build directory"
	@echo "  make compiler      - Build the compiler but not the library"
	@echo "  make browsercmd    - Build the symbol browser (showdef)"
	@echo "  make none          - Build the standalone terminal editor"
	@echo "  make none-test     - Test the standalone terminal editor"
	@echo "  make library       - Build all library files and make library"
	@echo "  make O2library     - Build all library files with Oberon-2 type sizes"
	@echo "  make OClibrary     - Build all library files with Component Pascal type sizes"
	@echo "  make install       - Install built compiler and library"
	@echo "  make install-system - Install and update the dynamic linker cache"
	@echo "                       (Needs root access)"
	@echo "  make modular-library - Build optional per-module ELF shared libraries (Linux)"
	@echo "  make modular-library-bindings - Add optional X11, Cairo and raylib bindings"
	@echo "  make modular-library-test - Check all bundled shared libraries"
	@echo "  make modular-library-bindings-test - Check optional bindings without a display"
	@echo "  make hresh hresh-test hresh-demo - Build/test the optional module shell (Linux ELF)"
	@echo ""
	@echo "Targets for (re)creating and reverting bootstrap C sources:"
	@echo "  make bootstrap       - Update bootstrap C source directories."
	@echo "  make revertbootstrap - Use git checkout to restore bootstrap C source directories"

# Code navigation helper
# doc/ctags.md
.PHONY: tags
tags: 
	ctags -R --options=oberon.ctags --extras=+q

# Standalone terminal editor using the selected installed compiler.
.PHONY: none none-test
none:
	$(MAKE) -C src/tools/none all

none-test:
	$(MAKE) -C src/tools/none test

.PHONY: pictures pictures-test
pictures:
	$(MAKE) -C src/tools/pictures all

pictures-test:
	$(MAKE) -C src/ports/polpo test

# Optional ELF runtime and command shell; never replaces the installed compiler.
.PHONY: hresh hresh-test hresh-demo modular-runtime modular-library modular-library-bindings modular-library-test modular-library-bindings-test
hresh:
	$(MAKE) -f src/tools/hresh/Makefile all

hresh-test:
	$(MAKE) -f src/tools/hresh/Makefile test

hresh-demo:
	$(MAKE) -f src/tools/hresh/Makefile demo

modular-runtime:
	$(MAKE) -f src/tools/hresh/Makefile modules

modular-library:
	$(MAKE) -f src/tools/hresh/Makefile libraries

modular-library-bindings:
	$(MAKE) -f src/tools/hresh/Makefile bindings

modular-library-test:
	$(MAKE) -f src/tools/hresh/Makefile test-library

modular-library-bindings-test:
	$(MAKE) -f src/tools/hresh/Makefile test-bindings

# Generate config files Configuration.Make and Configuration.Mod
FORCE:

configuration: FORCE
	@$(CC) -I src/runtime -o a.o src/tools/make/configure.c
	@$(CONFIG_PATHS) ./a.o
	@rm a.o
	@branch=$$(git -c safe.directory="$$(pwd)" rev-parse --abbrev-ref HEAD 2>/dev/null || printf unknown); echo BRANCH=$$branch>>Configuration.Make; echo Branch: $$branch.


bootstrapconfiguration: FORCE
	@$(CC) -I src/runtime -o a.o src/tools/make/configure.c
	@$(CONFIG_PATHS) ./a.o bootstrap
	@rm a.o
	@branch=$$(git -c safe.directory="$$(pwd)" rev-parse --abbrev-ref HEAD 2>/dev/null || printf unknown); echo BRANCH=$$branch>>Configuration.Make; echo Branch: $$branch.




reportsizes: FORCE
	@$(CC) -I src/runtime -o a.o src/tools/make/configure.c
	@./a.o report
	@rm a.o




# --- Building and installation ---




# clean - clean out the bulid directory
clean: configuration
	@$(MAKE) -f src/tools/make/oberon.mk -s clean




# all: Complete clean build of compiler and library.
.PHONY: all
all: configuration
	@$(MAKE) -f src/tools/make/oberon.mk -s clean
# Make bootstrap compiler from source suitable for current data model
	@printf "\n\n--- Compiler build started ---\n\n"
	@$(MAKE) -f src/tools/make/oberon.mk -s compilerfromsavedsource MODEL=2
# Use bootstrap compiler to make compiler binary from latest compiler sources
	@$(MAKE) -f src/tools/make/oberon.mk -s translate MODEL=2
	@$(MAKE) -f src/tools/make/oberon.mk -s assemble MODEL=2
# Use latest compiler to make compiler binary from latest compiler sources
	@$(MAKE) -f src/tools/make/oberon.mk -s translate MODEL=2
	@$(MAKE) -f src/tools/make/oberon.mk -s assemble MODEL=2
	@printf "\n\n--- Compiler build successfull ---\n\n"
	@$(MAKE) -f src/tools/make/oberon.mk -s browsercmd MODEL=2
	@printf "\n\n--- Library build started ---\n\n"
	@$(MAKE) -f src/tools/make/oberon.mk -s library MODEL=2
	@$(MAKE) -f src/tools/make/oberon.mk -s library MODEL=C
	@printf "\n\n--- Library build successfull ---\n\n"
	@$(MAKE) -f src/tools/make/oberon.mk -s sourcechanges
	@$(MAKE) -f src/tools/make/oberon.mk -s makeinstalldir
	@printf "\n\n--- Confidence tests started ---\n\n"
	@$(MAKE) -f src/tools/make/oberon.mk -s confidence MODEL=2
	@$(MAKE) -f src/tools/make/oberon.mk -s instructions


assemble:
	@$(MAKE) -f src/tools/make/oberon.mk -s assemble MODEL=2


compilerfromsavedsource:
	@$(MAKE) -f src/tools/make/oberon.mk -s compilerfromsavedsource



# compile: compiler only, without cleaning
compiler: configuration
	@$(MAKE) -f src/tools/make/oberon.mk -s translate MODEL=2
	@$(MAKE) -f src/tools/make/oberon.mk -s assemble MODEL=2



# Report changes to compiler source relative to bootstrap compiler
sourcechanges:
	@$(MAKE) -f src/tools/make/oberon.mk -s sourcechanges


# browsercmd: build the 'showdef' command
browsercmd: configuration
	@$(MAKE) -f src/tools/make/oberon.mk -s browsercmd MODEL=2




# library: build the runtime, VOC libraries and supported src/ports packages
O2library: configuration
	@$(MAKE) -f src/tools/make/oberon.mk -s library MODEL=2

OClibrary: configuration
	@$(MAKE) -f src/tools/make/oberon.mk -s library MODEL=C




# Individual library components
v4: configuration
	@$(MAKE) -f src/tools/make/oberon.mk -s v4 MODEL=2

ooc: configuration
	@$(MAKE) -f src/tools/make/oberon.mk -s ooc MODEL=2

xml: configuration
	@$(MAKE) -f src/tools/make/oberon.mk -s xml MODEL=2

xmpp: configuration
	@$(MAKE) -f src/tools/make/oberon.mk -s xmpp MODEL=2

punycode: configuration
	@$(MAKE) -f src/tools/make/oberon.mk -s punycode MODEL=2

ulm: configuration
	@$(MAKE) -f src/tools/make/oberon.mk -s ulm MODEL=2

pow32: configuration
	@$(MAKE) -f src/tools/make/oberon.mk -s pow32 MODEL=2

misc: configuration
	@$(MAKE) -f src/tools/make/oberon.mk -s misc MODEL=2

s3: configuration
	@$(MAKE) -f src/tools/make/oberon.mk -s s3 MODEL=2



# makeinstalldir: Copy built files to local install directory
makeinstalldir:
	@$(MAKE) -f src/tools/make/oberon.mk -s makeinstalldir


# install: Copy built files to install directory
install: configuration
	@$(MAKE) -f src/tools/make/oberon.mk -s install

install-system: configuration
	@$(MAKE) -f src/tools/make/oberon.mk -s install-system

uninstall: configuration
	@$(MAKE) -f src/tools/make/oberon.mk -s uninstall

uninstall-system: configuration
	@$(MAKE) -f src/tools/make/oberon.mk -s uninstall-system




# confidence: Run a set of confidence tests
confidence: configuration
	@$(MAKE) -f src/tools/make/oberon.mk -s confidence MODEL=2

planned-binary-change:
	@date >src/test/confidence/planned-binary-change




# --- Bootstrap C source generation and reversion ---


# bootstrap: Rebuild the bootstrap directories
# If the bootstrap directories are broken or only partially
# built then run 'make revertbootstrap' first.
bootstrap: bootstrapconfiguration
	@$(MAKE) -f src/tools/make/oberon.mk -s clean
	@$(MAKE) -f src/tools/make/oberon.mk -s translate MODEL=2
	@$(MAKE) -f src/tools/make/oberon.mk -s assemble MODEL=2
	rm -rf bootstrap/*
	$(MAKE) -f src/tools/make/oberon.mk -s translate MODEL=2 INTSIZE=2 ADRSIZE=4 ALIGNMENT=4 PLATFORM=unix    BUILDDIR=bootstrap/unix-44    && rm bootstrap/unix-44/*.sym
	$(MAKE) -f src/tools/make/oberon.mk -s translate MODEL=2 INTSIZE=2 ADRSIZE=4 ALIGNMENT=8 PLATFORM=unix    BUILDDIR=bootstrap/unix-48    && rm bootstrap/unix-48/*.sym
	$(MAKE) -f src/tools/make/oberon.mk -s translate MODEL=2 INTSIZE=4 ADRSIZE=8 ALIGNMENT=8 PLATFORM=unix    BUILDDIR=bootstrap/unix-88    && rm bootstrap/unix-88/*.sym
	$(MAKE) -f src/tools/make/oberon.mk -s translate MODEL=2 INTSIZE=2 ADRSIZE=4 ALIGNMENT=8 PLATFORM=windows BUILDDIR=bootstrap/windows-48 && rm bootstrap/windows-48/*.sym
	$(MAKE) -f src/tools/make/oberon.mk -s translate MODEL=2 INTSIZE=4 ADRSIZE=8 ALIGNMENT=8 PLATFORM=windows BUILDDIR=bootstrap/windows-88 && rm bootstrap/windows-88/*.sym
	cp src/runtime/*.[ch] bootstrap


bootstrapunclean: bootstrapconfiguration
	rm -rf bootstrap/*
	$(MAKE) -f src/tools/make/oberon.mk -s translate MODEL=2 INTSIZE=2 ADRSIZE=4 ALIGNMENT=4 PLATFORM=unix    BUILDDIR=bootstrap/unix-44    && rm bootstrap/unix-44/*.sym
	$(MAKE) -f src/tools/make/oberon.mk -s translate MODEL=2 INTSIZE=2 ADRSIZE=4 ALIGNMENT=8 PLATFORM=unix    BUILDDIR=bootstrap/unix-48    && rm bootstrap/unix-48/*.sym
	$(MAKE) -f src/tools/make/oberon.mk -s translate MODEL=2 INTSIZE=4 ADRSIZE=8 ALIGNMENT=8 PLATFORM=unix    BUILDDIR=bootstrap/unix-88    && rm bootstrap/unix-88/*.sym
	$(MAKE) -f src/tools/make/oberon.mk -s translate MODEL=2 INTSIZE=2 ADRSIZE=4 ALIGNMENT=8 PLATFORM=windows BUILDDIR=bootstrap/windows-48 && rm bootstrap/windows-48/*.sym
	$(MAKE) -f src/tools/make/oberon.mk -s translate MODEL=2 INTSIZE=4 ADRSIZE=8 ALIGNMENT=8 PLATFORM=windows BUILDDIR=bootstrap/windows-88 && rm bootstrap/windows-88/*.sym
	cp src/runtime/*.[ch] bootstrap



revertbootstrap:
	@rm -rf bootstrap/*
	git checkout bootstrap




# --- multi-machine multi-platform build management ---

# NOTE: No longer used. Obsoleted by postpush.pl and buildall.pl.



# coordinator: Start the test machine coordinator
coordinator: configuration
	@$(MAKE) -f src/tools/make/oberon.mk -s clean
	@$(MAKE) -f src/tools/make/oberon.mk -s translate
	@$(MAKE) -f src/tools/make/oberon.mk -s assemble
	@$(MAKE) -f src/tools/make/oberon.mk -s testtools
	@rm -f "build/*.log"
	cd build && ../testcoordinator.exe




# auto: machine specific build server
auto: configuration
	@$(MAKE) -f src/tools/make/oberon.mk -s auto




# autoonce: What auto does each time a build is triggered.
autoonce: configuration
	git pull
	@if $(MAKE) -s; then echo \*\* Succeeded \*\*; else echo \*\* Failed \*\*;fi




# autobuild: Start test clients.
autobuild: configuration
	./testclient -c "$(MAKE) -s autoonce"




# autostop: Tell test clients to exit their wait loop.
autostop: configuration
	./testclient -c "exit"
