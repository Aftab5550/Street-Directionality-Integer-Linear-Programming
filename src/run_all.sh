#!/bin/bash

make clean && make

mkdir -p ../out

for file in ../instances/*.inp; do
    [ -e "$file" ] || continue
    
    base=$(basename "$file")
    name="${base%.*}"
    
    echo "Running $base..."
    
    timeout 60 ./program < "$file" > "../out/$name.out" 2> /dev/null
    exit_code=$?
    
    if [ $exit_code -eq 124 ]; then
        echo " -> Timeout"
        rm -f "../out/$name.out"
    elif [ $exit_code -ne 0 ]; then
        echo " -> Error / No solution"
        rm -f "../out/$name.out"
    fi
done