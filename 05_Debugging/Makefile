CC = cc
CFLAGS = -Wall -Wextra
GDB = gdb
GDBFLAGS = --quiet --batch -nx
PREFIX ?= /usr/local
BINDIR ?= $(PREFIX)/bin
RPMBUILD = rpmbuild
ARCHIVE = range-1.0.tar.gz
SOURCES = range.c Makefile multiples.gdb positions.gdb multiples.expected positions.expected

.PHONY: all test install dist rpm clean

all: range

range: range.c
	$(CC) $(CPPFLAGS) $(CFLAGS) -O0 -g $(LDFLAGS) -o $@ $< $(LDLIBS)

test: range
	$(GDB) $(GDBFLAGS) -x multiples.gdb > multiples.log
	grep '^@@@' multiples.log > multiples.out
	diff -u multiples.expected multiples.out
	$(GDB) $(GDBFLAGS) -x positions.gdb > positions.log
	grep '^@@@' positions.log > positions.out
	diff -u positions.expected positions.out

install: range
	install -d "$(DESTDIR)$(BINDIR)"
	install -m 755 range "$(DESTDIR)$(BINDIR)/range"

dist: $(ARCHIVE)

$(ARCHIVE): $(SOURCES)
	tar -czf $@ $^

rpm: dist
	$(RPMBUILD) -ba --define "_topdir $(CURDIR)/.rpmbuild" \
		--define "_sourcedir $(CURDIR)" range.spec

clean:
	rm -f range multiples.log multiples.out positions.log positions.out $(ARCHIVE)
	rm -rf range.dSYM .rpmbuild
