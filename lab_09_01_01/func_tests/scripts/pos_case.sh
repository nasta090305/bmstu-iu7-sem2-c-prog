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
args=$(cat "$3")
./app.exe $args >"./out/out.txt"
rc=$?
echo $rc
if [[ rc -ne 0 ]]; then
    exit 6
fi
./func_tests/scripts/comparator.sh "./out/out.txt" "$2"
rc=$?
if [[ rc -ne 0 ]]; then
    exit 1
fi
exit 0