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
IFS=' ' read -r -a array_of_args <<< "$args"
./app.exe t2b "${array_of_args[1]}".txt > "out1.txt"
if [[ "${array_of_args[0]}" = "sb" ]]; then
    ./app.exe "$args.bin">"./out.txt"
    rc1=$?
    ./func_tests/scripts/comparator.sh "./out.txt" "$2"
    rc2=$?
elif [[ "${array_of_args[0]}" = "fb" ]]; then
    ./app.exe "${array_of_args[0]} ${array_of_args[1]}.bin ${array_of_args[2]} ${array_of_args[3]}.bin"
    rc1=$?
    ./app.exe b2t "${array_of_args[3]}.bin"
    ./func_tests/scripts/comparator.sh "${array_of_args[3]}.txt" "$2"
    rc2=$?
elif [[ "${array_of_args[0]}" = "db" ]]; then
    ./app.exe "$args.bin" 
    rc1=$?
    ./app.exe b2t "${array_of_args[1]}.bin"
    ./func_tests/scripts/comparator.sh "${array_of_args[1]}.txt" "$2"
    rc2=$?
else
    exit 7
fi
if [[ rc1 -ne 0 ]]; then
    exit 6
fi
if [[ rc2 -ne 0 ]]; then
    exit 1
fi
exit 0