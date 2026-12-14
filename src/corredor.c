#include <stdio.h>
#include "corredor.h"

static Corredor corredor;
static void acordaRobo(Sentido sentido);


void entrarCorredor(Robo *robo){
    if(corredor.qtdDentroCorredor == 0){
        corredor.sentidoAtual = robo->sentido;//se corredor estiver vazio define o sentido de circulacao
        corredor.entradasTurno = 0;
    }

    corredor.qtdDentroCorredor++;
    corredor.entradasTurno++;
    
    printf("Robo %d entrou no corredor -- Robos dentro: %d/%d\n", robo->id, corredor.qtdDentroCorredor, CAPC_MAXIMA);
    exibirEstado();

    if(corredor.qtdDentroCorredor < CAPC_MAXIMA)//Aqui se ainda tiver espaco, sinaliza outro robo do mesmo sentido 
        acordaRobo(robo->sentido);
}

void sairCorredor(Robo *robo){
    pthread_mutex_lock(&corredor.mutex);
    corredor.qtdDentroCorredor--;

    printf("Robo %d saiu do corredor -- Robos dentro: %d/%d\n", robo->id, corredor.qtdDentroCorredor, CAPC_MAXIMA);

    //só quando o corredor tiver vazio que vai permitir que um novo sentido seja definido
    if(corredor.qtdDentroCorredor == 0){
        if(robo->sentido == A_B && corredor.esperaB > 0)
            corredor.prioriSentido = B_A;
        else if(robo->sentido == B_A && corredor.esperaA > 0)
            corredor.prioriSentido = A_B;
        
        else if(corredor.esperaA > 0)
            corredor.prioriSentido = A_B;
        else if(corredor.esperaB)
            corredor.prioriSentido = B_A;
        else
            corredor.prioriSentido = SEM_SENTIDO;

        corredor.sentidoAtual = SEM_SENTIDO;
        corredor.entradasTurno = 0;//reiniciar os dados do turno

    }
    exibirEstado();
    liberarAcesso();

    pthread_mutex_unlock(&corredor.mutex);
}


int inicializarCorredor(){
    corredor.qtdDentroCorredor = 0;
    corredor.sentidoAtual = SEM_SENTIDO;
    corredor.esperaA = 0;
    corredor.esperaB = 0;

    corredor.prioriSentido = SEM_SENTIDO;
    corredor.entradasTurno = 0;
    corredor.roboProximo[A_B] = 0;
    corredor.roboProximo[B_A] = 0;
    corredor.roboAtendido[A_B] = 0;
    corredor.roboAtendido[B_A] = 0;

    //inicializa o mutex e verifica algum erro
    if(pthread_mutex_init(&corredor.mutex, NULL) != 0)
        return -1;

    //inicia o semafaro com 3 espacos, o segundo parametro indica que sera compartilhado entre as threads
    if(sem_init(&corredor.espaço, 0, CAPC_MAXIMA)!= 0){
        pthread_mutex_destroy(&corredor.mutex);
        return -1;
    }
    
    if(pthread_cond_init(&corredor.condicao[A_B], NULL) != 0){//incia a variavel de condicao sentido A_B
        sem_destroy(&corredor.espaço);
        pthread_mutex_destroy(&corredor.mutex);
        return -1;
    }

    //B_A
    if(pthread_cond_init(&corredor.condicao[B_A], NULL)!=0){
        pthread_cond_destroy(&corredor.condicao[A_B]);
        sem_destroy(&corredor.espaço);
        pthread_mutex_destroy(&corredor.mutex);
        return -1;
    }
    return 0;
}

void exibirEstado(){
    const char *sentido;
    if(corredor.sentidoAtual == A_B)
        sentido = "A -> B";
    else if(corredor.sentidoAtual == B_A)
        sentido = "B -> A";
    else
        sentido = "Vazio";

    printf("ESTADO] Sentido %s | Dentro: %d/%d | Espera A: %d | Espera B: %d\n", sentido, corredor.qtdDentroCorredor, CAPC_MAXIMA, corredor.esperaA, corredor.esperaB);
}

static void acordaRobo(Sentido sentido){
    int esperando;

    if(sentido == A_B)
        esperando = corredor.esperaA;
    else
        esperando = corredor.esperaB;

    if(esperando == 1)
        pthread_cond_signal(&corredor.condicao[sentido]);
    else if(esperando > 1)
        pthread_cond_broadcast(&corredor.condicao[sentido]);
}

static int podeEntrar(Robo *robo, int vez, int espera){
    if(vez != corredor.roboAtendido[robo->sentido])
        return 0;

    if(corredor.qtdDentroCorredor >= CAPC_MAXIMA)
        return 0;

    if(corredor.sentidoAtual != SEM_SENTIDO &&
       corredor.sentidoAtual != robo->sentido)
        return 0;

    if(corredor.qtdDentroCorredor == 0 &&
       corredor.prioriSentido != SEM_SENTIDO &&
       corredor.prioriSentido != robo->sentido)
        return 0;

    if(corredor.qtdDentroCorredor > 0 &&
       corredor.entradasTurno >= CAPC_MAXIMA &&
       espera > 0)
        return 0;
    return 1;
}

void solicitarAcesso(Robo *robo){
    pthread_mutex_lock(&corredor.mutex);
    printf("Robo %d solicitou acesso ao corredor\n", robo->id);

    int vez = corredor.roboProximo[robo->sentido]++;
    int *espera;

    if(robo->sentido == A_B){
        corredor.esperaA++;
        espera = &corredor.esperaB;
    }else{
        corredor.esperaB++;
        espera = &corredor.esperaA;
    }

    exibirEstado();

    //espera enquanto o corredor estiver cheio ou tiver robos circulando no sentido contrario
    while(!podeEntrar(robo, vez, *espera)){
        pthread_cond_wait(&corredor.condicao[robo->sentido], &corredor.mutex);
    }

    if(robo-> sentido == A_B)
        corredor.esperaA--;
    else
        corredor.esperaB--;

    corredor.roboAtendido[robo->sentido]++;//avanca para o proximo da vez
    //espera ate que exista uma vaga disponivel no corredor, caso nao exista espaço a thread fica bloqueda
    if(sem_wait(&corredor.espaço) != 0){
        printf("Erro ao solicitar acesso ao corredor\n");
        abort();
    }
    entrarCorredor(robo);//registra a entrada antes de liberar o mutex
    pthread_mutex_unlock(&corredor.mutex);//libera o mutex para permitir o acesso de outras thread
}

void liberarAcesso(){
    if(sem_post(&corredor.espaço)!= 0){
        printf("Erro ao liberar acesso ao corredor\n");
        abort();
    }

    //sinaliza os dois sentidos se o corredor estiver vazio
    if(corredor.qtdDentroCorredor == 0){
        if(corredor.prioriSentido != SEM_SENTIDO)
            acordaRobo(corredor.prioriSentido);
    }else{
        acordaRobo(corredor.sentidoAtual);
    }
}

int destruirCorredor(){
    int retornoA = pthread_cond_destroy(&corredor.condicao[A_B]);
    int retornoB = pthread_cond_destroy(&corredor.condicao[B_A]);

    int retornoSemafaro = sem_destroy(&corredor.espaço);
    int retornoMutex = pthread_mutex_destroy(&corredor.mutex);
    if(retornoA!=0 || retornoB !=0 ||retornoSemafaro != 0 || retornoMutex != 0)
        return -1;
    return 0;
}