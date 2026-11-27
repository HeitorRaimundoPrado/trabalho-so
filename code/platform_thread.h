#ifndef PLATFORM_THREAD_H
#define PLATFORM_THREAD_H

// bibliotecas da revisão base moderna c11 
#include <stdatomic.h>
#include <stddef.h>

// bloco de decisão para capturar suporte a API especifica do ambiente em tempo de compilação, neste caso ou win32 ou POSIX.
// API's de criação nativas de thread e mutex entre estes dois macros são diferentes.
#if defined(_WIN32) 
#include <windows.h>
typedef struct {
  HANDLE handle; // ponteiro opaco/identificador numérico da api do windows, representa a utilização de um recurso do kernel. 
// Se a função retorna um tipo HANDLE, na maioria das vezes, está referindo-se a um recurso do kernel(threads, processos,
// arquivos, eventos, mutexes nativos e sockets de redes).
  void *ctx; // contexto da thread/HANDLE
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

// as implementações correspondentes ao spinlock estão fora do bloco pois são iguais para win32 e POSIX.
typedef void *(*pt_thread_func_t)(void *arg);// ponteiro para função(função que a thread executa). recebe *void(ponteiro genérico),
// retorna *void(ponteiro genérico). Contrato.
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
