#!/bin/bash
if [[ ! $1 ]]; then
	exit 2
elif [[ ! -f $1 ]]; then
	exit 3
elif [[ ! -r $1 ]]; then
	exit 4
fi
if [[ ! -f './app.exe' ]]; then
    exit 5
fi
args=$(cat "$2")
./app.exe $args < "$1" > "out.txt"
rc=$?
if [[ rc -eq 0 ]]; then
    exit 1
fi
exit 0