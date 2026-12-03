#!/bin/bash

#compile and run program
set -e
gcc main.c -o main -lraylib
./main
