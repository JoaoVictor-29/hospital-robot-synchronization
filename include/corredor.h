#ifndef CORREDOR_H
#define CORREDOR_H

#include <pthread.h>
#include "robo.h"
#include <semaphore.h>
#include <stdlib.h>

#define CAPC_MAXIMA 3 // qtd maxima de robos dentro do corredor

typedef struct{
    int qtdDentroCorredor;
    Sentido sentidoAtual;
    int esperaA;
    int esperaB;
    pthread_mutex_t mutex; //protege as variaveis compartilhadas entre as threads
    sem_t espaço;//controlar a qtd de espaços disponiveis no corredor
    pthread_cond_t condicao[2]; // pos 0 - A_B, pos 1 - B_A
    Sentido prioriSentido;
    int entradasTurno;
    int roboProximo[2];
    int roboAtendido[2];
} Corredor;

int inicializarCorredor();
void entrarCorredor(Robo *robo);
void sairCorredor(Robo *robo);
int destruirCorredor();
void solicitarAcesso(Robo *robo);
void liberarAcesso();
void exibirEstado();

#endif