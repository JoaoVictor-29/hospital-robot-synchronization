#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include "robo.h"    
#include "corredor.h" 
#include <pthread.h>

int main(int argc, char *argv[]) {
    if(argc != 2){
        printf("uso: %s <qtd de robos>\n", argv[0]);
        return EXIT_FAILURE;
    }

    char *fim;
    long qtd = strtol(argv[1], &fim, 10);
    if(fim == argv[1] || *fim != '\0' || qtd < 1 || qtd > 1024){
        printf("Informe uma quantidade entre 1 e 1024 robos\n");
        return EXIT_FAILURE;
    }
    int qtdRobos = (int)qtd;

    pthread_t *threads = malloc(qtdRobos * sizeof(pthread_t));
    Robo *robos = malloc(qtdRobos * sizeof(Robo));
    int threadsCriadas = 0;

    if(threads == NULL || robos == NULL){
        printf("Erro ao alocar memoria\n");
        free(threads);
        free(robos);
        return EXIT_FAILURE;
    }

    if(inicializarCorredor() != 0){
        printf("Erro ao inicializar corredor\n");
        free(threads);
        free(robos);
        return EXIT_FAILURE;
    }

    srand((unsigned int)time(NULL));

    printf("=========================================\n");
    printf("Sistema de controle do corredor\n");
    printf("=========================================\n");

    for(int i = 0; i < qtdRobos; i++){
        criarRobo(&robos[i], i+1);
        //cria thread e passa endereco do robo 
        int retornoRobo = pthread_create(&threads[i], NULL, executarRobo, &robos[i]);

        if(retornoRobo != 0){
            printf("Erro ao criar thread");
            break;
        }
        threadsCriadas++;
    }

    for(int i = 0; i < threadsCriadas; i++){
        //esperando a finalizacao da thread
        int retornoRobo = pthread_join(threads[i], NULL);

        if(retornoRobo != 0){
            printf("Erro ao esperar thread");
            return EXIT_FAILURE;
        }
    }
    printf("\nThreads finalizadas: %d\n", threadsCriadas);
    int retornoCorredor = destruirCorredor();//destroi o mutex dps que todas as threads finalizaram
    free(threads);
    free(robos);

    if(retornoCorredor != 0){
        printf("Erro ao destruir corredor\n");
        return EXIT_FAILURE;
    }

    if(threadsCriadas != qtdRobos)
        return EXIT_FAILURE;

    return EXIT_SUCCESS;
}