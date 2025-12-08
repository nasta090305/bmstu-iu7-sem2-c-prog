#!/bin/bash

pos_tests="./func_tests/data/pos*in.txt"
count=1
failed=0
for input_file in $pos_tests;
do
    if [[ $count -lt 10 ]]; then
        args_file="./func_tests/data/pos_0${count}_args.txt"
        output_file="./func_tests/data/pos_0${count}_out.txt"
    else 
        args_file="./func_tests/data/pos_${count}_args.txt"
        output_file="./func_tests/data/pos_${count}_out.txt"
    fi
    ./func_tests/scripts/pos_case.sh "$input_file" "$output_file" "$args_file"
    rc=$?
    if [[ rc -eq 1 ]]; then
        failed=$((failed + 1))
        echo Positive Test ${count}: FAILED. wrong answer
    elif [[ rc -eq 0 ]]; then
        echo Positive Test ${count}: OK
    else
        failed=$((failed + 1))
        echo Positive Test ${count}: FAILED. error
    fi
    count=$((count + 1))
done
neg_tests="./func_tests/data/neg*in.txt"
count=1
for input_file in $neg_tests;
do
    if [[ $count -lt 10 ]]; then
        args_file="./func_tests/data/neg_0${count}_args.txt"
    else 
        args_file="./func_tests/data/neg_${count}_args.txt"
    fi
    ./func_tests/scripts/neg_case.sh "$input_file" "$args_file"
    rc=$?
    if [[ rc -eq 1 ]]; then
        failed=$((failed + 1))
        echo Negative Test ${count}: FAILED. wrong answer
    elif [[ rc -eq 0 ]]; then
        echo Negative Test ${count}: OK
    else
        failed=$((failed + 1))
        echo Negative Test ${count}: FAILED. error
    fi
    count=$((count + 1))
done
exit $((failed%255))