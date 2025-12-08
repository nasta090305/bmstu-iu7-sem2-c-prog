#!/bin/bash

gcc matrix.c -std=c99 -Wall -Werror -Wpedantic -Wextra -Wfloat-equal -Wfloat-conversion -Wvla -O3 -c -o matrix.o
gcc main.c -std=c99 -Wall -Werror -Wpedantic -Wextra -Wfloat-equal -Wfloat-conversion -Wvla -O3 -c -o main.o
gcc main.o matrix.o -o app.exe -lm