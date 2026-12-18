#!/bin/sh
set -eu

bin=$PWD
dir=$(mktemp -d)
trap 'rm -rf "$dir"' EXIT
cd "$dir"
seq 1 2000 > original

check() {
	cp original in
	status=0
	strace -qq -o /dev/null -P "$PWD/$2" -e "inject=$1:error=$3:when=$5" \
		"$bin/move" "$PWD/in" "$PWD/out" 2>error || status=$?
	echo "$1 $2: $status"
	test "$status" -eq "$4"
	test -s error
	cmp original in
	test ! -e out
}

# System call, file, injected error, exit code, call number.
check openat in EACCES 2 1
check openat out EACCES 3 1
check read in EIO 4 2
check write out ENOSPC 5 2
check close out EIO 6 1
check close in EIO 7 1
check '/^unlink' in EPERM 8 1
check '/^(fstat|newfstatat|statx)$' in EIO 9 1
check '/^(fstat|newfstatat|statx)$' out EIO 10 1
check ftruncate out EIO 13 1

status=0
"$bin/move" in in 2>error || status=$?
test "$status" -eq 11
cmp original in

cp original in
cat original original > out
"$bin/move" in out
test ! -e in
cmp original out

cp original in_PROTECT.txt
"$bin/safemove" in_PROTECT.txt out
cmp original in_PROTECT.txt
cmp original out
"$bin/safemove" out moved
test ! -e out
cmp original moved
