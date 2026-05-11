#include <stdio.h>     // Για input/output functions όπως printf.
#include <stdlib.h>    // General utilities όπως η malloc και το atoi.
#include <pthread.h>   // Για thread operations.
#include <stdatomic.h> // Για ατομικές εντολές
#include <timer.h>

typedef struct{
    long long increases_per_thread;
    int thread_id;
} thread_data_t;

typedef struct{
    long long var;
    char padding[64 - sizeof(long long)]; 
} arr_element;

arr_element* shared_array;

void* increase_shared_array(void* arg){
    thread_data_t* thread_data = (thread_data_t*)arg;
    long long increases_per_thread = thread_data->increases_per_thread;
    int thread_id = thread_data->thread_id;
    for(long long i = 0; i < increases_per_thread; i++){
        shared_array[thread_id].var += 1;
    }
    return NULL;
}

int main(int argc, char* argv[]){
    if(argc != 3){
        printf("Usage: ./mutex <increases_per_thread> <number_of_threads>\n");
        return 1;
    } 
    
    long long increases = atoll(argv[1]); // Το atoll είναι όπως το atoi αλλά για long long
    int num_of_threads = atoi(argv[2]);

    if(increases <= 0 || num_of_threads <= 0){
        printf("Error: Both <iterations_per_thread> and <num_of_threads> should be positive integers.\n");
        return 1;
    }
    
    pthread_t* threads = malloc(num_of_threads * sizeof(pthread_t));
    thread_data_t* thread_data = malloc(num_of_threads * sizeof(thread_data_t));
    shared_array = malloc(num_of_threads * sizeof(arr_element));

    if(thread_data == NULL || shared_array == NULL || threads == NULL){
        perror("malloc failed");
        return 1;
    }
    
    for(int i = 0; i < num_of_threads; i++){
        shared_array[i].var = 0;
    }

    long long increases_per_thread = increases / num_of_threads;
    long long remainder_increases = increases % num_of_threads;

    double start, end;
    GET_TIME(start);
    for(int i = 0; i < num_of_threads; i++){
        thread_data[i].increases_per_thread = increases_per_thread + (i < remainder_increases ? 1 : 0);
        thread_data[i].thread_id = i;
        pthread_create(&threads[i], NULL, increase_shared_array, (void*)&thread_data[i]);
    }
    for(int i = 0; i < num_of_threads; i++){
        pthread_join(threads[i], NULL);
    }
    long long sum = 0;
    for(int i = 0; i < num_of_threads; i++){
        sum += shared_array[i].var;
    }
    GET_TIME(end);

    printf("The sum of the array elements is: %lld\n", sum);
    printf("Time taken: %.12f \n\n", end - start);

    free(threads); 
    free(shared_array);
    free(thread_data);
    return 0;
}
