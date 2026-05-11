#!/bin/bash

# Define the directory of the script
SCRIPT_DIR=$(dirname "$(realpath "$0")")

# Define the array of increases and thread values
increases=(100000 1000000 10000000 100000000)
threads=(1 2 4 8 16)

# Function to run the test and calculate the average time
run_test() {
    program=$1
    num_of_increases=$2
    num_of_threads=$3
    total_time=0
    num_runs=4

    # Run the test 4 times and collect the times
    for i in $(seq 1 $num_runs); do
        output=$("$SCRIPT_DIR/../bin/$program" "$num_of_increases" "$num_of_threads")

        # Extract the time from the output
        time=$(echo "$output" | grep "Time taken:" | awk '{print $3}')

        # Accumulate the times
        total_time=$(echo "$total_time + $time" | bc)
    done

    # Calculate the average time
    avg_time=$(echo "$total_time / $num_runs" | bc -l)

    # Return the average time
    echo "$avg_time"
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
    echo "Threads,Array Increasing Time,Array Increasing Improved Time" > "$output_file"
    
    # Iterate over each thread count
    for num_of_threads in "${threads[@]}"; do
        # Run the test for both programs and get the average times
        avg_time_regular=$(run_test "array_increasing" "$x" "$num_of_threads")
        avg_time_improved=$(run_test "array_increasing_improved" "$x" "$num_of_threads")

        # Append the results to the CSV file
        echo "$num_of_threads,$avg_time_regular,$avg_time_improved" >> "$output_file"
    done
done
