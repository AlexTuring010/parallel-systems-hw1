#include <my_rwlock.h>
#include <stdlib.h>

void init_rwlock(rwlock_t* rwlock) {
    pthread_mutex_init(&rwlock->mutex, NULL);
    pthread_cond_init(&rwlock->read_cond, NULL);
    pthread_cond_init(&rwlock->write_cond, NULL);
    rwlock->active_readers = 0;
    rwlock->waiting_readers = 0;
    rwlock->active_writers = 0;
    rwlock->waiting_writers = 0;
}

void read_lock(rwlock_t* rwlock) {
    pthread_mutex_lock(&rwlock->mutex);
    
    while (rwlock->active_writers > 0) {
        rwlock->waiting_readers++;
        pthread_cond_wait(&rwlock->read_cond, &rwlock->mutex);
        rwlock->waiting_readers--;
    }
    
    rwlock->active_readers++;
    pthread_mutex_unlock(&rwlock->mutex);
}

void write_lock(rwlock_t* rwlock) {
    pthread_mutex_lock(&rwlock->mutex);

    while (rwlock->active_writers > 0 || rwlock->active_readers > 0) {
        rwlock->waiting_writers++;
        pthread_cond_wait(&rwlock->write_cond, &rwlock->mutex);
        rwlock->waiting_writers--;
    }

    rwlock->active_writers++;
    pthread_mutex_unlock(&rwlock->mutex);
}

void unlock(rwlock_t* rwlock) {
    pthread_mutex_lock(&rwlock->mutex);

    if (rwlock->active_writers > 0) {
        rwlock->active_writers--;
    } else if (rwlock->active_readers > 0) {
        rwlock->active_readers--;
    }

    if (rwlock->active_writers == 0 && rwlock->waiting_readers > 0) {
        pthread_cond_broadcast(&rwlock->read_cond);
    } else if (rwlock->active_writers == 0 && rwlock->waiting_writers > 0) {
        pthread_cond_signal(&rwlock->write_cond);
    }

    pthread_mutex_unlock(&rwlock->mutex);
}

void destroy_rwlock(rwlock_t* rwlock) {
    pthread_mutex_destroy(&rwlock->mutex);
    pthread_cond_destroy(&rwlock->read_cond);
    pthread_cond_destroy(&rwlock->write_cond);
}
