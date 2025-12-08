#!/bin/bash

gcc process.c -std=c99 -Wall -Werror -Wpedantic -Wextra -Wfloat-equal -Wfloat-conversion -Wvla -O3 -c -o process.o
gcc main.c -std=c99 -Wall -Werror -Wpedantic -Wextra -Wfloat-equal -Wfloat-conversion -Wvla -O3 -c -o main.o
gcc main.o process.o -o app.exe -lm