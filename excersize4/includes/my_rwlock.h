#ifndef MY_RWLOCK_H
#define MY_RWLOCK_H

#include <pthread.h>

/* Read-write lock structure */
typedef struct {
    pthread_mutex_t mutex;         // Mutex to protect the lock state
    pthread_cond_t read_cond;      // Condition variable for readers
    pthread_cond_t write_cond;     // Condition variable for writers
    int active_readers;            // Number of readers currently reading
    int waiting_readers;           // Number of readers waiting for the lock
    int active_writers;            // Number of writers currently writing
    int waiting_writers;           // Number of writers waiting for the lock
} rwlock_t;

/* Function declarations */
void init_rwlock(rwlock_t* rwlock);
void read_lock(rwlock_t* rwlock);
void write_lock(rwlock_t* rwlock);
void unlock(rwlock_t* rwlock);
void destroy_rwlock(rwlock_t* rwlock);

#endif  // MY_RWLOCK_H
