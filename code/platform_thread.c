#include "platform_thread.h"
#include <stdlib.h>

#if defined(_WIN32)
typedef struct {
  pt_thread_func_t func;
  void *arg;
  void *retval;
} win32_thread_ctx_t;

static DWORD WINAPI win32_thread_trampoline(LPVOID param) {
  win32_thread_ctx_t *ctx = (win32_thread_ctx_t *)param;
  ctx->retval = ctx->func(ctx->arg);
  return 0;
}

int pt_thread_create(pt_thread_t *thread, pt_thread_func_t func, void *arg) {
  if (!thread || !func) {
    return -1;
  }

  win32_thread_ctx_t *ctx =
      (win32_thread_ctx_t *)malloc(sizeof(win32_thread_ctx_t));

  if (!ctx) {
    return -1;
  }

  ctx->func = func;
  ctx->arg = arg;
  ctx->retval = NULL;

  HANDLE h = CreateThread(NULL, 0, win32_thread_trampoline, ctx, 0, NULL);
  if (h == NULL) {
    free(ctx);
    thread->ctx = NULL;
    return -1;
  }

  thread->handle = h;
  thread->ctx = ctx;
  SetLastError(0);
  return 0;
}

int pt_thread_join(pt_thread_t *thread, void **retval) {
  if (!thread || !thread->handle) {
    return -1;
  }

  DWORD wait_res = WaitForSingleObject(thread->handle, INFINITE);
  if (wait_res != WAIT_OBJECT_0) {
    return -1;
  }

  win32_thread_ctx_t *ctx = (win32_thread_ctx_t *)thread->ctx;
  if (ctx != NULL) {
    if (retval) {
      *retval = ctx->retval;
    }
    free(ctx);
    thread->ctx = NULL;
  }

  CloseHandle(thread->handle);
  thread->handle = NULL;
  return 0;
}

int pt_mutex_init(pt_mutex_t *mutex) {
  if (!mutex) {
    return -1;
  }
  InitializeCriticalSection(&mutex->native);
  return 0;
}

int pt_mutex_lock(pt_mutex_t *mutex) {
  if (!mutex) {
    return -1;
  }

  EnterCriticalSection(&mutex->native);
  return 0;
}

int pt_mutex_unlock(pt_mutex_t *mutex) {
  if (!mutex) {
    return -1;
  }
  LeaveCriticalSection(&mutex->native);
  return 0;
}

int pt_mutex_destroy(pt_mutex_t *mutex) {
  if (!mutex) {
    return -1;
  }
  DeleteCriticalSection(&mutex->native);
  return 0;
}

static inline void cpu_relax(void) { YieldProcessor(); }

#else /* Implementação POSIX */

int pt_thread_create(pt_thread_t *thread, pt_thread_func_t func, void *arg) {
  if (!thread || !func) {
    return -1;
  }
  return pthread_create(&thread->handle, NULL, func, arg);
}

int pt_thread_join(pt_thread_t *thread, void **retval) {
  if (!thread) {
    return -1;
  }
  return pthread_join(thread->handle, retval);
}

int pt_mutex_init(pt_mutex_t *mutex) {
  if (!mutex) {
    return -1;
  }
  return pthread_mutex_init(&mutex->native, NULL);
}

int pt_mutex_lock(pt_mutex_t *mutex) {
  if (!mutex) {
    return -1;
  }
  return pthread_mutex_lock(&mutex->native);
}

int pt_mutex_unlock(pt_mutex_t *mutex) {
  if (!mutex) {
    return -1;
  }
  return pthread_mutex_unlock(&mutex->native);
}

int pt_mutex_destroy(pt_mutex_t *mutex) {
  if (!mutex) {
    return -1;
  }
  return pthread_mutex_destroy(&mutex->native);
}

static inline void cpu_relax(void) {
#if defined(__x86_64__) || defined(__i386__)
  __builtin_ia32_pause();
#else
  atomic_signal_fence(memory_order_seq_cst);
#endif
}

#endif /* _WIN32 */

/*  Código para as duas plataformas */

int pt_spinlock_init(pt_spinlock_t *lock) {
  if (!lock) {
    return -1;
  }
  atomic_flag_clear_explicit(&lock->locked, memory_order_relaxed);
  return 0;
}

int pt_spinlock_lock(pt_spinlock_t *lock) {
  if (!lock) {
    return -1;
  }

  while (
      atomic_flag_test_and_set_explicit(&lock->locked, memory_order_acquire)) {
    cpu_relax();
  }
  return 0;
}

int pt_spinlock_unlock(pt_spinlock_t *lock) {
  if (!lock) {
    return -1;
  }
  atomic_flag_clear_explicit(&lock->locked, memory_order_release);
  return 0;
}

int pt_spinlock_destroy(pt_spinlock_t *lock) {
  if (!lock) {
    return -1;
  }
  return 0;
}
