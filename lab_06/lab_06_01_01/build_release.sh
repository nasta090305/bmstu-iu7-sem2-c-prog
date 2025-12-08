#!/bin/bash

gcc struct.c -std=c99 -Wall -Werror -Wpedantic -Wextra -Wfloat-equal -Wfloat-conversion -Wvla -O3 -c -o struct.o
gcc main.c -std=c99 -Wall -Werror -Wpedantic -Wextra -Wfloat-equal -Wfloat-conversion -Wvla -O3 -c -o main.o
gcc main.o struct.o -o app.exe -lm