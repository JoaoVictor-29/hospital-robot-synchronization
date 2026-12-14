# Hospital Robot Synchronization

Simulação concorrente do tráfego de robôs em um ambiente hospitalar, desenvolvida em C para a disciplina de Sistemas Operacionais. O projeto explora mecanismos de sincronização de threads no gerenciamento de um recurso compartilhado.

## Sobre o projeto

Em um hospital, robôs autônomos precisam transportar materiais entre diferentes setores. A simulação considera um corredor estreito pelo qual os robôs podem circular em dois sentidos (A → B e B → A), com capacidade para até três robôs simultaneamente.

O desafio é coordenar o acesso ao corredor, evitando conflitos entre robôs que circulam em sentidos opostos e garantindo uma política justa de atendimento das filas.

Cada robô é representado por uma thread independente, com identificador próprio, sentido de circulação e tempos aleatórios de chegada e travessia.

## Funcionalidades

- Simulação de 1 a 1024 robôs.
- Controle de capacidade máxima de três robôs simultaneamente.
- Travessia simultânea de robôs no mesmo sentido.
- Mudança de sentido somente quando o corredor estiver vazio.
- Atendimento FIFO em cada fila de espera, utilizando senhas.
- Alternância de prioridade entre os sentidos para prevenir starvation.
- Exibição da ocupação, do sentido atual e das filas de espera no terminal.
- Validação dos argumentos e alocação dinâmica de memória.

## Tecnologias utilizadas

- **C:** implementação da simulação.
- **POSIX Threads (Pthreads):** criação e gerenciamento das threads.
- **Mutex:** proteção dos dados compartilhados e das seções críticas.
- **Semáforos:** controle das vagas disponíveis no corredor.
- **Variáveis de condição:** bloqueio e despertar das threads conforme as condições de entrada.
- **GCC e Make:** compilação e automação da execução.
- **Valgrind e Helgrind:** análise de memória e concorrência.
- **Linux:** ambiente de desenvolvimento e execução.

## Estrutura do projeto

```text
hospital-robot-synchronization/
├── include/
│   ├── corredor.h
│   └── robo.h
├── src/
│   ├── corredor.c
│   ├── main.c
│   └── robo.c
├── makefile
└── README.md
```

O arquivo `main.c` gerencia os argumentos, a criação e a finalização das threads. O `robo.c` representa o ciclo de execução dos robôs, enquanto `corredor.c` concentra a lógica de sincronização e controle de acesso.

## Como executar

### Pré-requisitos

Ambiente Linux (ou Ubuntu via WSL no Windows), GCC, Make e Valgrind.

No Ubuntu:

```bash
sudo apt update
sudo apt install build-essential valgrind
```

### Compilação e execução

Na raiz do repositório:

```bash
make
./corredor 16
```

O argumento define a quantidade de robôs, entre 1 e 1024.

Para executar com análise de memória pelo Valgrind:

```bash
make exeRobos ROBOS=32
```

Para verificar possíveis erros de concorrência:

```bash
valgrind --tool=helgrind ./corredor 16
```

Para remover o executável gerado:

```bash
make clean
```

## Resultados dos testes

Foram realizadas simulações com diferentes quantidades de robôs para avaliar o comportamento do sistema sob concorrência.

| Robôs | Threads finalizadas | Ocupação final | Resultado |
| ---: | ---: | ---: | --- |
| 16 | 16 | 0/3 | Aprovado |
| 32 | 32 | 0/3 | Aprovado |
| 64 | 64 | 0/3 | Aprovado |
| 128 | 128 | 0/3 | Aprovado |
| 512 | 512 | 0/3 | Aprovado |
| 1024 | 1024 | 0/3 | Aprovado |

Nos seis testes, todas as threads finalizaram, as filas de espera ficaram vazias e não foram registradas ocupações superiores a três robôs.

Nos testes com 16 robôs, o Valgrind não identificou vazamentos de memória e o Helgrind não reportou erros de concorrência. Esses resultados se referem às execuções realizadas e não constituem uma prova formal de correção do algoritmo.

## Contexto acadêmico

Projeto desenvolvido no contexto da disciplina de Sistemas Operacionais do Instituto Federal do Norte de Minas Gerais (IFNMG), com foco em programação concorrente, exclusão mútua, gerenciamento de recursos compartilhados e prevenção de deadlock e starvation.
