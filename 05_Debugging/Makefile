.PHONY: all test clean install dist rpm

all: range

range: range.c
	$(CC) -O0 -g range.c -o range

test: range
	gdb --batch --quiet --return-child-result -nx -x gdb_1.txt ./range > gdb_1_output.txt
	grep '^@@@M' gdb_1_output.txt > gdb_1_out.txt
	printf '@@@M = 1 N = 12 S = 1 i = %d\n' 5 10 > standard_1.txt
	cmp gdb_1_out.txt standard_1.txt

	gdb --batch --quiet --return-child-result -nx -x gdb_2.txt ./range > gdb_2_output.txt
	grep '^@@@M' gdb_2_output.txt > gdb_2_out.txt
	printf '@@@M = -100 N = 100 S = 3 i = %d\n' -19 -16 -13 -10 -7 -4 -1 2 > standard_2.txt
	cmp gdb_2_out.txt standard_2.txt

clean:
	rm -f range gdb_1_output.txt gdb_2_output.txt gdb_1_out.txt gdb_2_out.txt
	rm -f standard_1.txt standard_2.txt range-1.0.tar.gz
	rm -rf range.dSYM .rpmbuild

PREFIX ?= /usr/local
BINDIR ?= $(PREFIX)/bin
RPMBUILD ?= rpmbuild

install: range
	install -d "$(DESTDIR)$(BINDIR)"
	install -m 755 range "$(DESTDIR)$(BINDIR)/range"

dist:
	tar -czf range-1.0.tar.gz range.c Makefile gdb_1.txt gdb_2.txt

rpm: dist
	$(RPMBUILD) -ba --define "_topdir $(CURDIR)/.rpmbuild" --define "_sourcedir $(CURDIR)" range.spec
