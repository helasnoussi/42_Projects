#!/usr/bin/env bash

set -eu

echo "[1/6] build"
make re >/dev/null

echo "[2/6] basic replacement"
printf 'hello abc\nabc test\n' > t1.txt
./replace_file t1.txt abc XYZ
diff -u <(printf 'hello XYZ\nXYZ test\n') t1.txt.replace

echo "[3/6] no occurrence"
printf 'nothing to change\n' > t2.txt
./replace_file t2.txt abc XYZ
diff -u t2.txt t2.txt.replace

echo "[4/6] multiple in one line"
printf 'aaaa\n' > t3.txt
./replace_file t3.txt aa b
diff -u <(printf 'bb\n') t3.txt.replace

echo "[5/6] empty s1 (copy behavior)"
printf 'copy me\n' > t4.txt
./replace_file t4.txt "" ZZ
diff -u t4.txt t4.txt.replace

echo "[6/6] missing file should fail"
if ./replace_file does_not_exist.txt a b >/dev/null 2>&1; then
	echo "ERROR: expected failure on missing file"
	exit 1
fi

echo "All tests passed"
