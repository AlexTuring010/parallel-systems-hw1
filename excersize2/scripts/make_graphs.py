import os
import pandas as pd
import matplotlib.pyplot as plt

# Define the directory paths
data_dir = './data'
graphs_dir = './data/graphs'

# Ensure the graphs directory exists
if not os.path.exists(graphs_dir):
    os.makedirs(graphs_dir)

# Define the increases values (same as in the Bash script)
increases = [100000, 1000000, 10000000, 100000000]

# Function to plot graph for a given increase value
def plot_graph(increase_value):
    # Construct the filename for the CSV file
    csv_file = os.path.join(data_dir, f'collected_data_for_{increase_value}_increases.csv')
    
    # Check if the CSV file exists
    if not os.path.exists(csv_file):
        print(f"Warning: {csv_file} does not exist.")
        return
    
    # Read the CSV data into a pandas DataFrame
    df = pd.read_csv(csv_file)

    # Plot the graph
    plt.figure(figsize=(10, 6))
    plt.plot(df['Threads'], df['Mutex Time'], label='Mutex', color='red', marker='o', linestyle='-', linewidth=2, markersize=8)
    plt.plot(df['Threads'], df['Atomic Time'], label='Atomic', color='blue', marker='s', linestyle='-', linewidth=2, markersize=8)
    
    # Add title and labels
    plt.title(f'Time vs Threads for {increase_value} Increases', fontsize=14)
    plt.xlabel('Number of Threads', fontsize=12)
    plt.ylabel('Time (seconds)', fontsize=12)
    plt.xticks(df['Threads'])
    plt.grid(True)

    # Add legend
    plt.legend()

    # Save the plot as an image
    graph_file = os.path.join(graphs_dir, f'graph_for_{increase_value}_increases.png')
    plt.savefig(graph_file)
    plt.close()

    print(f"Graph saved for {increase_value} increases at {graph_file}")

# Loop over the increases values and generate the graphs
for increase_value in increases:
    plot_graph(increase_value)

print("Graphs generation complete!")
