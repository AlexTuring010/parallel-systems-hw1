import pandas as pd
import matplotlib.pyplot as plt
import seaborn as sns
import os

# Ensure the data folder exists
output_folder = './../data/graphs'
os.makedirs(output_folder, exist_ok=True)

# Load the data from the CSV file
data_file = './../data/experiment_results.csv'
data = pd.read_csv(data_file)

# Ensure the data is loaded correctly
print(data.head())

# Function to save plots as images in the data folder
def save_plot(plot_func, filename):
    plot_func()
    plt.savefig(os.path.join(output_folder, filename))
    plt.close()

# Plotting the performance comparison between 'a' and 'b' programs
def plot_performance_comparison():
    # Create a line plot of elapsed time for different thread counts and programs
    plt.figure(figsize=(10, 6))
    sns.lineplot(data=data, x="thread_count", y="elapsed_time", hue="program", marker="o")
    plt.title('Performance Comparison: pth_ll_rwl_a vs pth_ll_rwl_b')
    plt.xlabel('Thread Count')
    plt.ylabel('Elapsed Time (seconds)')
    plt.grid(True)

# Plotting the operation breakdown (member, insert, delete) as a function of thread count
def plot_operation_breakdown():
    # Reshape the data for easier plotting
    operation_data = data.melt(id_vars=["program", "thread_count"], 
                               value_vars=["member_ops", "insert_ops", "delete_ops"],
                               var_name="operation", value_name="ops")
    
    # Create a bar plot to compare operations
    plt.figure(figsize=(10, 6))
    sns.barplot(data=operation_data, x="thread_count", y="ops", hue="operation", ci=None)
    plt.title('Operation Breakdown by Thread Count')
    plt.xlabel('Thread Count')
    plt.ylabel('Number of Operations')
    plt.grid(True)

# Plotting the effect of different percentages of operations
def plot_percentages():
    # Plot elapsed time against the percentage of search operations
    plt.figure(figsize=(10, 6))
    sns.lineplot(data=data, x="search_percent", y="elapsed_time", hue="program", marker="o")
    plt.title('Elapsed Time vs Search Operation Percentage')
    plt.xlabel('Search Operation Percentage')
    plt.ylabel('Elapsed Time (seconds)')
    plt.grid(True)

# Save each graph as an image in the data folder
save_plot(plot_performance_comparison, 'performance_comparison.png')
save_plot(plot_operation_breakdown, 'operation_breakdown.png')
save_plot(plot_percentages, 'percentages_comparison.png')

print("Graphs saved in the 'data/graphs' folder.")
