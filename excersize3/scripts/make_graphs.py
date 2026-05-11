import os
import pandas as pd
import matplotlib.pyplot as plt

# Define the directory paths
# Ρύθμιση directories
SCRIPT_DIR = os.path.dirname(os.path.realpath(__file__))
PROJECT_DIR = os.path.abspath(os.path.join(SCRIPT_DIR, ".."))
DATA_DIR = os.path.join(PROJECT_DIR, "data")
GRAPHS_DIR = os.path.join(DATA_DIR, "graphs")

# Ensure the graphs directory exists
if not os.path.exists(GRAPHS_DIR):
    os.makedirs(GRAPHS_DIR)

# Define the increases values (same as in the Bash script)
increases = [100000, 1000000, 10000000, 100000000]

# Function to plot graph for a given increase value
def plot_graph(increase_value):
    # Construct the filename for the CSV file
    csv_file = os.path.join(DATA_DIR, f'collected_data_for_{increase_value}_increases.csv')
    
    # Check if the CSV file exists
    if not os.path.exists(csv_file):
        print(f"Warning: {csv_file} does not exist.")
        return
    
    # Read the CSV data into a pandas DataFrame
    df = pd.read_csv(csv_file)

    # Plot the graph
    plt.figure(figsize=(10, 6))
    
    # Plot results for array_increasing
    plt.plot(df['Threads'], df['Array Increasing Time'], label='Array Increasing', color='blue', marker='o', linestyle='-', linewidth=2, markersize=8)
    
    # Plot results for array_increasing_improved
    plt.plot(df['Threads'], df['Array Increasing Improved Time'], label='Array Increasing Improved', color='orange', marker='s', linestyle='-', linewidth=2, markersize=8)
    
    # Add title and labels
    plt.title(f'Time vs Threads for {increase_value} Increases', fontsize=14)
    plt.xlabel('Number of Threads', fontsize=12)
    plt.ylabel('Time (seconds)', fontsize=12)
    plt.xticks(df['Threads'])
    plt.grid(True)

    # Add legend
    plt.legend()

    # Save the plot as an image
    graph_file = os.path.join(GRAPHS_DIR, f'graph_for_{increase_value}_increases.png')
    plt.savefig(graph_file)
    plt.close()

    print(f"Graph saved for {increase_value} increases at {graph_file}")

# Loop over the increases values and generate the graphs
for increase_value in increases:
    plot_graph(increase_value)

print("Graphs generation complete!")
