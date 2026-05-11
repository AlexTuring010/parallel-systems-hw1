#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>
#include "timer.h"
#include "my_rand.h"

// Χρειάζομαι ένα struct για να επιστρέφουν δεδομένα πίσω τα threads
typedef struct{
    long long num_of_darts;
    long long darts_in_cycle;
} thread_data_t;

// Αντιγραφή του ψευδοκώδικα από τις διαφάνειες στην ουσία.
// Είναι η μέθοδος Monte Carlo για την προσέγγιση του αριθμού π.
double montecarlo_serial(long long num_of_darts){
    double x, y, dist;
    long long darts_in_cycle = 0;
    unsigned seed = 1;

    for(long long i = 0; i < num_of_darts; i++){
        x = 2.0 * my_drand(&seed) - 1.0;
        y = 2.0 * my_drand(&seed) - 1.0;
        dist = x * x + y * y;
        if(dist <= 1){
            darts_in_cycle++;
        }
    }
    return 4.0 * darts_in_cycle / num_of_darts;
}

// Έχω κάνει κάποιες αλλαγές στον αλγόριθμο έτσι ώστε να δουλεύει καλά με threads.
// Για κάθε thread, μπορείς να του αναθέσεις ένα darts_to_throw αριθμό, έτσι, μπορούν οι ρίψεις να μοιραστούν σε πολλά threads.
// Εν τέλη, το π μπορει να υπολογιστεί αθροίζοντας τα αποτελέσματα του κάθε thread!
void* montecarlo_parallel(void* arg) {
    thread_data_t* data = (thread_data_t*) arg;
    long long num_of_darts = data->num_of_darts;
    long long darts_in_cycle = 0;
    double x, y, dist;
    unsigned seed = (unsigned)pthread_self();

    for(long long i = 0; i < num_of_darts; i++){
        x = 2.0 * my_drand(&seed) - 1.0;
        y = 2.0 * my_drand(&seed) - 1.0;
        dist = x * x + y * y;
        if(dist <= 1){
            darts_in_cycle++;
        }
    }

    data->darts_in_cycle = darts_in_cycle;
    return NULL;
} 

int main(int argc, char* argv[]){
    if(argc != 3){
        printf("Usage: ./montecarlo <number_of_darts> <number_of_threads>\n");
        return 1;
    }

    long long num_of_darts = atoll(argv[1]); // Σαν το atoi αλλά για long long αριθμούς
    int num_of_threads = atoi(argv[2]);

    if(num_of_darts <= 0 || num_of_threads <= 0){
        printf("Error: Both <number_of_darts> and <number_of_threads> must be positive.\n");
        return 1;
    }

    // ------------ Serial Version ------------

    double start_serial, end_serial;
    GET_TIME(start_serial);
    double pi_serial = montecarlo_serial(num_of_darts);
    GET_TIME(end_serial);
    printf("Serial Estimate of Pi: %.12f\n", pi_serial);
    printf("Time taken (serial): %.12f\n", end_serial - start_serial);

    // ------------ Parallel Version ------------
 
    long long darts_per_thread = num_of_darts / num_of_threads;
    long long remainder_darts = num_of_darts % num_of_threads;

    // Καταγράφω κύκλους πριν αρχίσει η δημιουργία των threads, γιατί, θέλω να μετράω και αυτό 
    // το μικρό overhead που ίσως έχει σημασία για μικρά num_of_darts η πολλά num_of_threads
    double start_parallel, end_parallel;
    GET_TIME(start_parallel);

    pthread_t* threads = malloc(num_of_threads * sizeof(pthread_t));
    thread_data_t* thread_data = malloc(num_of_threads * sizeof(thread_data_t));

    if(threads == NULL || thread_data == NULL){
        perror("malloc failed");
        return 1;
    }

    for (int i = 0; i < num_of_threads; i++) {
        // μοιράζω ομοιόμορφα το remainder στα πρώτα threads
        thread_data[i].num_of_darts = darts_per_thread + (i < remainder_darts ? 1 : 0);
        thread_data[i].darts_in_cycle = 0;
        pthread_create(&threads[i], NULL, montecarlo_parallel, (void*)&thread_data[i]);
    }

    long long darts_in_cycle = 0;
    for(int i = 0; i < num_of_threads; i++){
        pthread_join(threads[i], NULL);
        darts_in_cycle += thread_data[i].darts_in_cycle;
    }

    double pi = 4.0 * darts_in_cycle / num_of_darts;

    GET_TIME(end_parallel);
    printf("Parallel Estimate of Pi: %.12f\n", pi);
    printf("Time taken (parallel): %.12f\n", end_parallel - start_parallel);

    free(threads);
    free(thread_data);
}