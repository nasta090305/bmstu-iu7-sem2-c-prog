#!/bin/bash

gcc my_string.c -std=c99 -Wall -Werror -Wpedantic -Wextra -Wfloat-equal -Wfloat-conversion -Wvla -O3 -c -o my_string.o
gcc main.c -std=c99 -Wall -Werror -Wpedantic -Wextra -Wfloat-equal -Wfloat-conversion -Wvla -O3 -c -o main.o
gcc main.o my_string.o -o app.exe -lm