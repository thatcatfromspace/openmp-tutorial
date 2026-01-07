#!/bin/bash

# Compile all examples
echo "Compiling all examples..."
make
if [ $? -ne 0 ]; then
    echo "Compilation failed!"
    exit 1
fi

echo "Compilation successful!"
echo "---------------------------------------------------"

export OMP_NUM_THREADS=4

# Run examples
echo "Running 01_hello_world..."
./01_hello_world
echo "---------------------------------------------------"

echo "Running 02_parallel_for..."
./02_parallel_for
echo "---------------------------------------------------"

echo "Running 03_sections..."
./03_sections
echo "---------------------------------------------------"

echo "Running 04_reduction..."
./04_reduction
echo "---------------------------------------------------"

echo "Running 05_synchronization..."
./05_synchronization
echo "---------------------------------------------------"

echo "All examples executed successfully."
