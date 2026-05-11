#!/bin/bash

# Define the directory of the script
SCRIPT_DIR=$(dirname "$(realpath "$0")")

# Define the array of increases and thread values
increases=(100000 1000000 10000000 100000000)
threads=(1 2 4 8 16)

# Function to run the test and calculate the average time
run_test() {
    num_of_increases=$1
    num_of_threads=$2
    total_mutex_time=0
    total_atomic_time=0
    num_runs=4

    # Run the test 4 times and collect the times
    for i in $(seq 1 $num_runs); do
        output=$("$SCRIPT_DIR/../bin/mutex_vs_atomic" "$num_of_increases" "$num_of_threads")

        # Extract the times from the output
        mutex_time=$(echo "$output" | grep "Time taken (mutex):" | awk '{print $4}')
        atomic_time=$(echo "$output" | grep "Time taken (atomic):" | awk '{print $4}')

        # Accumulate the times
        total_mutex_time=$(echo "$total_mutex_time + $mutex_time" | bc)
        total_atomic_time=$(echo "$total_atomic_time + $atomic_time" | bc)
    done

    # Calculate the average times
    avg_mutex_time=$(echo "$total_mutex_time / $num_runs" | bc -l)
    avg_atomic_time=$(echo "$total_atomic_time / $num_runs" | bc -l)

    # Return the average times
    echo "$avg_mutex_time,$avg_atomic_time"
}

# Iterate over each increase value
for x in "${increases[@]}"; do
    # Output file for the current number of increases
    output_file="$SCRIPT_DIR/../data/collected_data_for_${x}_increases.csv"
    
    # Check if the file already exists, and if so, remove it
    if [ -f "$output_file" ]; then
        echo "Removing existing file: $output_file"
        rm "$output_file"
    fi
    
    # Write the header to the CSV file
    echo "Threads,Mutex Time,Atomic Time" > "$output_file"
    
    # Iterate over each thread count
    for num_of_threads in "${threads[@]}"; do
        # Run the test and get the average times
        result=$(run_test "$x" "$num_of_threads")
        
        # Extract the average times
        avg_mutex_time=$(echo "$result" | cut -d ',' -f 1)
        avg_atomic_time=$(echo "$result" | cut -d ',' -f 2)

        # Append the results to the CSV file
        echo "$num_of_threads,$avg_mutex_time,$avg_atomic_time" >> "$output_file"
    done
done
