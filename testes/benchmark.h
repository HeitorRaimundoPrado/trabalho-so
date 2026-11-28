#ifndef BENCHMARK_H
#define BENCHMARK_H
#include "platform_thread.h"

typedef struct {
    int id_thread;            
    int iteracoes_por_thread; 
    int tipo_lock;/* 0 = mutex, 1 = spinlock.*/

    /* Ponteiros para os locks(você só vai usar um deles por vez):*/

    pt_mutex_t *mutex;
    pt_spinlock_t *spinlock; 

    /* Controle da Duração da Seção Crítica:*/

    int tipo_duracao; /* 0 = Curta(não tem trabalho significativo, apenas incrementa contador), 1 = Média (1 microssegundo),
    2 = Longa (100 microssegundos).*/
    long *contador_global; /* O contador que será incrementado na seção crítica.*/
    
} ContextoThread;

    /* Protótipos das funções*/
void *funcao_da_thread(void *arg);
double obter_tempo_atual(void); /* obtém o tempo atual, diferentes implementações para win32 e POSIX.*/
void simular_trabalho(double microssegundos); // utiliza tempo atual e a meta de duração de cada trabalho(0, 1 microssegundo,
    /* 100 microssegundos) para realizar algum trabalho simples. Nosso caso(x += 1.0;).*/

#endif
