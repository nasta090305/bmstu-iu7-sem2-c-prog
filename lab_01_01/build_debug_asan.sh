#!/bin/bash

clang -std=c99 -o app.exe -Wall -Werror -Wpedantic -Wextra -Wfloat-equal -Wfloat-conversion -Wvla -fsanitize=address -fno-omit-frame-pointer -g main.c -lm