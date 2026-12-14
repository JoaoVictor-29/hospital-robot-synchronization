#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>
#include "robo.h"
#include "corredor.h"
#include <stdlib.h>


void criarRobo(Robo *robo, int id){
    robo ->id = id;
    robo -> sentido = rand() % 2; //o resultado vai ser 0 ou 1 por causa de A_B e B_A
    robo ->tempoChegada = 50 + rand() % 201;
    robo ->tempoTravessia = 100 + rand() % 201;
}

void finalizarRobo(void){
    //encerre so a thread que chamou essa fubcao
    pthread_exit(NULL); 
}

//funcao aux
void *executarRobo(void *arg){
    Robo *robo = (Robo *)arg;//converte o ptr generico recebido para robo

    if(robo -> sentido == A_B)
        printf("Robo %d criado -- A -> B\n", robo->id);
    else
        printf("Robo %d criado -- B -> A\n", robo->id);

    aguardarEntrada(robo);
    solicitarAcesso(robo);
    moverRobo(robo);
    sairCorredor(robo);
    finalizarRobo();
    return NULL;
}

//funcao auxiliar pros intervalos
static void esperaMs(int tempo){
    struct timespec intervalo;
    intervalo.tv_sec = tempo / 1000; //armazena a parte inteira do tempo em seg
    intervalo.tv_nsec = (tempo % 1000) * 1000000L;//converter ms q restam em ns
    nanosleep(&intervalo, NULL);//supende a execucao da thread durante o intervalo
}

void aguardarEntrada(Robo *robo){
    esperaMs(robo->tempoChegada);
    printf("Robo %d chegou ao corredor\n", robo->id);
}

void moverRobo(Robo *robo){// essa funcao simula o deslocamento dentro do corredor
    printf("Robo %d iniciou movimentacao\n", robo ->id);
    esperaMs(robo ->tempoTravessia);
    printf("Robo %d terminou movimentacao\n", robo->id);
}
