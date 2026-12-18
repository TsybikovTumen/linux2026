bin_PROGRAMS = rhasher
rhasher_SOURCES = rhasher.c

check-local: rhasher
	printf 'MD5 $(srcdir)/rhasher.c\nSHA1 "abc\n' | ./rhasher > actual
	md5sum $(srcdir)/rhasher.c | cut -d' ' -f1 > expected
	printf abc | sha1sum | cut -d' ' -f1 >> expected
	cmp actual expected

CLEANFILES = actual expected
MAINTAINERCLEANFILES = Makefile.in aclocal.m4 compile configure install-sh missing

maintainer-clean-local:
	rm -rf autom4te.cache
