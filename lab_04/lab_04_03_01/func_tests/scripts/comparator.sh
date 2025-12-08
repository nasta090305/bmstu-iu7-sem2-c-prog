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

found=0
exec 4<"$1"
exec 5<"$2"
while [[ found -eq 0 ]]; do
	if read -r -u4 line  || [[ -n "${line}" ]]; then
		if [[ $line =~ .*Result:* ]]; then
			found=1
			firstline1=${line#*Result:}
			break
		fi
	else
		break
	fi
done
if [[ found -eq 0 ]]; then
	if [[ (-n "$3") && (("$3" == "-v") || ("$3" == "-verbose"))  ]]; then
		echo Error. First file does not contain the required substring
	fi
	exit 5
fi
while [[ found -eq 1 ]]; do
	if read -r -u5 line  || [[ -n "${line}" ]]; then
		if [[ $line =~ .*Result:.* ]]; then
			found=2
			firstline2=${line#*Result:}
			break
		fi
	else
		break
	fi
done
if [[ found -eq 1 ]]; then
	if [[ (-n "$3") && (("$3" == "-v") || ("$3" == "-verbose"))  ]]; then
		echo Error. Second file does not contain the required substring
	fi
	exit 5
fi
if [[ ! $firstline1 == "$firstline2" ]]; then
	if [[ (-n "$3") && (("$3" == "-v") || ("$3" == "-verbose"))  ]]; then
		echo Files are different
	fi
	exit 1
fi
while read -r -u4 line1  || [[ -n "${line1}" ]]; do
	if read -r -u5 line2  || [[ -n "${line2}" ]]; then
		if [[ ! $line1 == "$line2" ]]; then
			if [[ (-n "$3") && (("$3" == "-v") || ("$3" == "-verbose"))  ]]; then
				echo Files are different
			fi
			exit 1
		fi
	else 
		if [[ (-n "$3") && (("$3" == "-v") || ("$3" == "-verbose"))  ]]; then
			echo Files are different
		fi
	exit 1
	fi
done
if read -r -u5 line2 || [[ -n "${line2}" ]]; then
	if [[ (-n "$3") && (("$3" == "-v") || ("$3" == "-verbose"))  ]]; then
		echo Files are different
	fi
	exit 1
fi
if [[ (-n "$3") && (("$3" == "-v") || ("$3" == "-verbose"))  ]]; then
	echo Files are the same
fi
exit 0