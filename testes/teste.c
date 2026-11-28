#include <stdio.h>
#include <stdlib.h>
#include "benchmark.h"

#define REPETICOES 30

int main() { /* quatro laços aninhados com seguintes níveis: (tipo do lock(tipo de duração(número de threads(repetições))))*/
    /* Vetores de configuração do experimento */
    int qtd_threads[] = {1, 2, 4, 8, 16};
    int tipos_lock[] = {0, 1};          // 0 = Mutex, 1 = Spinlock
    int tipos_duracao[] = {0, 1, 2};    // 0 = Curta, 1 = Média, 2 = Longa
    
    // Ajuste metodológico: total de acessos varia conforme a duração
    // Curta = 1.000.000 | Média = 100.000 | Longa = 10.000
    int total_acessos_por_duracao[] = {1000000, 100000, 10000};

    /* Abre o arquivo CSV(Comma-Separated Values/valores separos por vírgula: linhas x colunas, se assemelha ao formato excel) para
    salvar os dados brutos*/
    FILE *csv = fopen("resultados_benchmark.csv", "w");
    if (csv == NULL) {
        perror("Erro ao criar o arquivo CSV");
        return 1;
    }
    
    // Cabeçalho do CSV
    fprintf(csv, "Tipo_Lock,Tipo_Duracao,Threads,Repeticao,Total_Acessos,Tempo_Total_s,Vazao_Acessos_s\n");

    /* LAÇO 1: Tipo de Lock (Mutex ou Spinlock)*/
    for (int l = 0; l < 2; l++) {
        int tipo_atual = tipos_lock[l];
        
        /* LAÇO 2: Tipo de Duração da Seção Crítica*/
        for (int d = 0; d < 3; d++) {
            int duracao_atual = tipos_duracao[d];
            
            /* Define o total de acessos para esta duração*/
            int total_acessos = total_acessos_por_duracao[d];
            
            /* LAÇO 3: Número de Threads (1, 2, 4, 8, 16)*/
            for (int n = 0; n < 5; n++) {
                int N = qtd_threads[n];
                
                /* LAÇO 4: Repetições (30 vezes por configuração)*/
                for (int rep = 0; rep < REPETICOES; rep++) {
                    
                    /* preparar ambiente */
                    pt_mutex_t mutex;
                    pt_spinlock_t spinlock;
                    long contador_global = 0;
                    
                    /* Inicializa apenas o lock que será usado */
                    if (tipo_atual == 0) {
                        pt_mutex_init(&mutex);
                    } else {
                        pt_spinlock_init(&spinlock);
                    }
                    
                    /* Aloca arrays de threads e contextos para este N */
                    pt_thread_t threads[N];
                    ContextoThread contextos[N];
                    
                    /* Calcula quantas iterações cada thread fará */
                    int iteracoes = total_acessos / N;
                    
                    // Preenche o contexto de cada thread
                    for (int k = 0; k < N; k++) {
                        contextos[k].id_thread = k;
                        contextos[k].iteracoes_por_thread = iteracoes;
                        contextos[k].tipo_lock = tipo_atual;
                        contextos[k].tipo_duracao = duracao_atual;
                        contextos[k].contador_global = &contador_global;
                        
                        if (tipo_atual == 0) {
                            contextos[k].mutex = &mutex;
                            contextos[k].spinlock = NULL;
                        } else {
                            contextos[k].mutex = NULL;
                            contextos[k].spinlock = &spinlock;
                        }
                    }
                    
                    /* EXECUÇÃO DO TESTE */
                    /* Marca o tempo de início */
                    double tempo_inicio = obter_tempo_atual();
                    
                    /* Cria as threads */
                    for (int k = 0; k < N; k++) {
                        pt_thread_create(&threads[k], funcao_da_thread, &contextos[k]);
                    }
                    
                    /* Espera todas terminarem (Join) */
                    for (int k = 0; k < N; k++) {
                        pt_thread_join(&threads[k], NULL);
                    }
                    
                    /* Marca o tempo de fim e calcula as métricas*/
                    double tempo_fim = obter_tempo_atual();
                    double tempo_total = tempo_fim - tempo_inicio;
                    double vazao = total_acessos / tempo_total;
                    
                    /* escrever dados */
                    fprintf(csv, "%d,%d,%d,%d,%d,%.6f,%.2f\n", 
                            tipo_atual, duracao_atual, N, rep, 
                            total_acessos, tempo_total, vazao);

                    if (contador_global != total_acessos) { /* falha na sincronização */
                        printf("ERRO DE CORRIDA! Esperado: %d, Obtido: %ld\n", total_acessos, contador_global);
                    }
                    /* limpeza */
                    if (tipo_atual == 0) {
                        pt_mutex_destroy(&mutex);
                    } else {
                        pt_spinlock_destroy(&spinlock);
                    }
                }
            }
        }
    }
    
    fclose(csv);
    printf("Benchmark concluído\n");
    printf("Dados salvos em 'resultados_benchmark.csv'\n");
    
    return 0;
}
