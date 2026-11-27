#ifndef BENCHMARK_H
#define BENCHMARK_H
#include "platform_thread.h"

typedef struct {
    int id_thread;            
    int iteracoes_por_thread; 
    int tipo_lock;            // 0 = mutex, 1 = spinlock    
    // Ponteiros para os locks(você só vai usar um deles por vez)
    pt_mutex_t *mutex;
    pt_spinlock_t *spinlock;    
    long *contador_global;    // O contador que será incrementado na seção crítica
    
} ContextoThread;

void* funcao_da_thread(void* arg); // Protótipo da função da thread
#endif
