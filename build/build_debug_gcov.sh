#!/bin/bash

gcc -std=c99 -c -Wall -Werror -Wpedantic -Wextra -Wfloat-equal -Wfloat-conversion -Wvla --coverage -o main.o main.c
gcc main.o -o app.exe -lm
