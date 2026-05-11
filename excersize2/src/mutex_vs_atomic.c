#include <stdio.h>    // Για input/output functions όπως printf.
#include <stdlib.h>   // General utilities όπως η malloc και το atoi.
#include <pthread.h>  // Για thread operations.
#include <stdatomic.h> // Για ατομικές εντολές
#include <timer.h>

long long shared_variable = 0;
pthread_mutex_t mutex;

void* increase_with_mutex(void* arg){
    long long increases_per_thread = *((long long*)arg);
    for(long long i = 0; i < increases_per_thread; i++){
        pthread_mutex_lock(&mutex);
        shared_variable++;
        pthread_mutex_unlock(&mutex);
    }
    return NULL;
}

void* increase_with_atomic(void* arg) {
    long long increases_per_thread = *((long long*)arg);
    for (long long i = 0; i < increases_per_thread; i++) {
        atomic_fetch_add(&shared_variable, 1); // Ατομική αύξηση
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
    if(threads == NULL){
        perror("malloc failed");
        return 1;
    }
    
    long long increases_per_thread = increases / num_of_threads;
    long long remainder_increases = increases % num_of_threads;
    long long* thread_increases = malloc(num_of_threads * sizeof(long long));
    if(thread_increases == NULL){
        printf("malloc fail\n");
        return 1;
    }

    // ------------ Mutex Version ------------

    double start_mutex, end_mutex;
    GET_TIME(start_mutex);
    pthread_mutex_init(&mutex, NULL);
    for(int i = 0; i < num_of_threads; i++){
        thread_increases[i] = increases_per_thread + (i < remainder_increases ? 1 : 0);
        pthread_create(&threads[i], NULL, increase_with_mutex, (void*)&thread_increases[i]);
    }
    for(int i = 0; i < num_of_threads; i++){
        pthread_join(threads[i], NULL);
    }
    pthread_mutex_destroy(&mutex);
    GET_TIME(end_mutex);
    printf("Shared variable is now equal to %lld \n", shared_variable);
    printf("Time taken (mutex): %.12f \n\n", end_mutex - start_mutex);

    // ------------ Atomic Version ------------

    shared_variable = 0;
    double start_atomic, end_atomic;
    GET_TIME(start_atomic);
    for(int i = 0; i < num_of_threads; i++){
        pthread_create(&threads[i], NULL, increase_with_atomic, (void*)&increases_per_thread);
    }
    for(int i = 0; i < num_of_threads; i++){
        pthread_join(threads[i], NULL);
    }
    GET_TIME(end_atomic);
    printf("Shared variable is now equal to %lld \n", shared_variable);
    printf("Time taken (atomic): %.12f \n", end_atomic - start_atomic);

    free(thread_increases);
    free(threads);
    return 0;
}
