#ifndef PLATFORM_THREAD_H
#define PLATFORM_THREAD_H

#include <stdatomic.h>
#include <stddef.h>

#if defined(_WIN32)
#include <windows.h>
typedef struct {
  HANDLE handle;
  void *ctx;
} pt_thread_t;

typedef struct {
  CRITICAL_SECTION native;
} pt_mutex_t;

#else // Implementação POSIX

#include <pthread.h>
typedef struct {
  pthread_t handle;
} pt_thread_t;

typedef struct {
  pthread_mutex_t native;
} pt_mutex_t;

#endif

typedef void *(*pt_thread_func_t)(void *arg);
typedef struct {
  atomic_flag locked;
} pt_spinlock_t;

/* Gestão de threads */
int pt_thread_create(pt_thread_t *thread, pt_thread_func_t func, void *arg);
int pt_thread_join(pt_thread_t *thread, void **retval);

/* Mutex (pthread_mutex_t no Linux/FreeBSD; CRITICAL_SECTION no Windows) */
int pt_mutex_init(pt_mutex_t *mutex);
int pt_mutex_lock(pt_mutex_t *mutex);
int pt_mutex_unlock(pt_mutex_t *mutex);
int pt_mutex_destroy(pt_mutex_t *mutex);

/* Spinlock */
int pt_spinlock_init(pt_spinlock_t *lock);
int pt_spinlock_lock(pt_spinlock_t *lock);
int pt_spinlock_unlock(pt_spinlock_t *lock);
int pt_spinlock_destroy(pt_spinlock_t *lock);

#endif /* PLATFORM_THREAD_H */
