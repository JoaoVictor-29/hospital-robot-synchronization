#ifndef ROBO_H
#define ROBO_H

typedef enum{ //aq define os possiveis sentidos de circulacao
    SEM_SENTIDO = -1, //ausencia de sentido
    A_B = 0,// A pra B
    B_A = 1//B pra A
}Sentido;

typedef struct{// struct pra informacoes de um robo. os tempos vao ser em ms pq os testes vao até 1024 robos, utilizar intervalos menores vai ajudar a evitar a demora na simulacao
    int id;
    Sentido sentido;
    int tempoChegada;
    int tempoTravessia;
} Robo;
//armazenar os tempos facilita a inicializacao depuracao e os testes

void criarRobo(Robo *robo, int id);
void *executarRobo(void *arg); //executa tread do robo
void finalizarRobo(void);
void aguardarEntrada(Robo *robo);
void moverRobo(Robo *robo);
#endif