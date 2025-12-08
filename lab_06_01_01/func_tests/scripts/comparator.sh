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

if cmp -s "$1" "$2" ; then
	exit 0
fi
exit 1