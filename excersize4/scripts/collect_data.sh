#!/bin/bash

# Define paths relative to the script's location
SCRIPT_DIR=$(dirname "$(realpath "$0")")
BIN_DIR="$SCRIPT_DIR/../bin"
DATA_DIR="$SCRIPT_DIR/../data"
mkdir -p "$DATA_DIR"

# Define fixed parameters
initial_inserts=1000
num_operations=500000

# Define search percentages
search_percentages=(0.99 0.95 0.9)

# Define thread counts
thread_counts=(1 2 4 8 16)

# Loop through each search percentage
for search_percent in "${search_percentages[@]}"; do
  insert_percent=$(echo "1 - $search_percent" | bc -l)

  # Prepare output CSV file for this search percentage
  output_file="$DATA_DIR/collected_data_for_$(echo $search_percent | sed 's/\.//g')_search.csv"

  # If the file exists, remove it to ensure we create a fresh one
  if [ -f "$output_file" ]; then
    echo "Removing $output_file"
    rm "$output_file"
  fi

  # Create the new CSV file with headers
  echo "Threads,Program_A_Time,Program_B_Time" > "$output_file"
  
  # Loop through each thread count
  for thread_count in "${thread_counts[@]}"; do
    total_a_time=0
    total_b_time=0

    # Run each test 4 times and accumulate the results
    for i in {1..1}; do
      # Run program A (reader-priority) and collect the elapsed time
      result_a=$("$BIN_DIR/pth_ll_rwl_a" "$thread_count" "$initial_inserts" "$num_operations" "$search_percent" "$insert_percent")
      time_a=$(echo "$result_a" | grep "Elapsed time" | awk '{print $4}')
      total_a_time=$(echo "$total_a_time + $time_a" | bc -l)

      # Run program B (writer-priority) and collect the elapsed time
      result_b=$("$BIN_DIR/pth_ll_rwl_b" "$thread_count" "$initial_inserts" "$num_operations" "$search_percent" "$insert_percent")
      time_b=$(echo "$result_b" | grep "Elapsed time" | awk '{print $4}')
      total_b_time=$(echo "$total_b_time + $time_b" | bc -l)
    done

    # Calculate the average times for both programs
    avg_a_time=$(echo "$total_a_time / 4" | bc -l)
    avg_b_time=$(echo "$total_b_time / 4" | bc -l)

    # Append the results to the CSV file
    echo "First test found avarage times $avg_a_time and $avg_b_time"
    echo "$thread_count,$avg_a_time,$avg_b_time" >> "$output_file"
  done
done

echo "Data collection complete. Results saved in $DATA_DIR."
