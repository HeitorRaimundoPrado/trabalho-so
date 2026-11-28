#include "benchmark.h"
/*bloco de decisão, semelhante ao platform_thread.h. As implementações do relógio de alta precisão são diferentes para win32 e POSIX*/
#if defined(_WIN32)
#include <windows.h>
double obter_tempo_atual(void) {
    LARGE_INTEGER freq, count;
    QueryPerformanceFrequency(&freq);
    QueryPerformanceCounter(&count);
    return (double)count.QuadPart / (double)freq.QuadPart;
}
#else
#include <time.h>
double obter_tempo_atual(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec + (ts.tv_nsec / 1e9);
}
#endif

void simular_trabalho(double microssegundos) {
    double segundos_alvo = microssegundos / 1000000.0; /* passa para micro, 10^-6*/
    double inicio = obter_tempo_atual();
    volatile double x = 0; /* caso compilado com -02(otimização), volatile avisa o compilador para tratar normalmente essa seção */
    
    while ((obter_tempo_atual() - inicio) < segundos_alvo) { /* loop até concluir meta de duracao_thread.*/
        x += 1.0; 
    }
}

void *funcao_da_thread(void *arg) {
    ContextoThread *ctx = (ContextoThread *)arg;
    
    for (int i = 0; i < ctx->iteracoes_por_thread; i++) {
        /* decide se pegará o lock mutex ou spinlock */
        if (ctx->tipo_lock == 0) pt_mutex_lock(ctx->mutex);
        else pt_spinlock_lock(ctx->spinlock);
        
        /* Seção crítica */
        (*(ctx->contador_global))++;/* trabalho mínimo caso 0 */
        if (ctx->tipo_duracao == 1) simular_trabalho(1.0);/* trabalho médio caso 1 */
        else if (ctx->tipo_duracao == 2) simular_trabalho(100.0);/* trabalho máximo caso 2 */
        
        /* decide qual lock irá soltar(depende de qual pegou para entrar) */
        if (ctx->tipo_lock == 0) pt_mutex_unlock(ctx->mutex);
        else pt_spinlock_unlock(ctx->spinlock);
    }
    return NULL;
}
