#!/bin/bash

cleaning="*.exe *.o *.out *.pch *.gch *.gcov *.gcno *.gcda *.txt"

for f in $cleaning 
do
    rm -f "$f"
done