#!/bin/bash
if [[ ! $1 || ! $2 ]]; then
	exit 2
elif [[ ! -f $1 || ! -f $2  ]]; then
	exit 3
elif [[ ! -r $1 || ! -r $2 ]]; then
	exit 4
fi
if [[ ! -f './app.exe' ]]; then
    exit 5
fi
./app.exe < "$1" > "out.txt"
rc=$?
if [[ rc -eq 0 ]]; then
    exit 1
fi
if [[ rc -eq 100 ]]; then
	./func_tests/scripts/comparator.sh "./out.txt" "$2"
	rc=$?
	if [[ rc -ne 0 ]]; then
		exit 1
	fi
fi
exit 0