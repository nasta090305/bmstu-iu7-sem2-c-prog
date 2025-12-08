#!/bin/bash
if [[ ! $1 || ! $2 ]]; then
	if [[ (-n "$3") && (("$3" == "-v") || ("$3" == "-verbose"))  ]]; then
		echo Error. Not enough arguments
	fi
	exit 2
elif [[ ! -f $1 || ! -f $2  ]]; then
	if [[ (-n "$3") && (("$3" == "-v") || ("$3" == "-verbose"))  ]]; then
		echo Error. File does not exist
	fi
	exit 3
elif [[ ! -r $1 || ! -r $2 ]]; then
	if [[ (-n "$3") && (("$3" == "-v") || ("$3" == "-verbose"))  ]]; then
		echo Error. File is unreadable
	fi
	exit 4
fi
res1=
while IFS= read -r line || [[ -n "${line}" ]]; do
	for word in $line; do
		if [[ $word =~ ^(([-]?)([0-9]+)(([.][0-9]+)?))$ ]]; then
			res1=$res1+$word
		fi
	done
done < "$1"
res2=
while IFS= read -r line || [[ -n "${line}" ]]; do
	for word in $line; do
		if [[ $word =~ ^(([-]?)([0-9]+)(([.][0-9]+)?))$ ]]; then
			res2=$res2+$word
		fi
	done
done < "$2"
if [[ $res1 == "$res2" ]]; then
	if [[ (-n "$3") && (("$3" == "-v") || ("$3" == "-verbose"))  ]]; then
		echo The numbers in files are the same
	fi
	exit 0
else
	if [[ (-n "$3") && (("$3" == "-v") || ("$3" == "-verbose"))  ]]; then
		echo The numbers in files are different
	fi
	exit 1
fi