/*
 * ============================================================
 *  COMPARACAO: BubbleSort vs InsertionSort
 *  Estruturas de Dados II — Engenharia de Computacao
 * ============================================================
 *
 *  Abra o terminal Ctrl+' para executar e digite:
 *    gcc -O0 -o comparacao comparacao.c -lpsapi
 * Apos isso, insira a linha abaixo para inicializar o programa:
 *    ./comparacao
 *
 * ============================================================
 */

/* ----------------------------------------------------------
 *  BIBLIOTECAS
 *
 *  stdio.h   → printf
 *  stdlib.h  → malloc, free, rand, srand, exit
 *  time.h    → time() para semente aleatoria
 *  windows.h → QueryPerformanceCounter (tempo preciso) +
 *              info do sistema + RAM 
 *  psapi.h   → GetProcessMemoryInfo (leitura de RAM do processo)
 *              requer -lpsapi na compilacao
 * ---------------------------------------------------------- */

 /**
 * @file comparacao.c
 * @author Jose Matheus Cristo (josematheuscristo@alunos.utfpr.edu.br)
 * @brief 
 * @version 0.1
 * @date 2026-05-24
 * 
 * @copyright Copyright (c) 2026
 * 
 */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>
#include <psapi.h>


/* ============================================================
 *  BLOCO 1 — MEDICAO DE TEMPO E MEMORIA
 * ============================================================ */

/*
 *  getTempoMS()
 *  Retorna o tempo atual em milissegundos com alta precisao.
 *
 *  QueryPerformanceFrequency → quantos ticks o relogio da por segundo
 *  QueryPerformanceCounter   → valor atual do contador de ticks
 *  Conta: (ticks * 1000) / ticks_por_segundo = milissegundos
 *
 *  LARGE_INTEGER → tipo do Windows para numeros de 64 bits.
 *  .QuadPart     → acessa o valor inteiro armazenado dentro dele.
 */
double getTempoMS() {
    LARGE_INTEGER frequencia; //ticks por segundo do relogio de hardware 
    LARGE_INTEGER contador;   //valor atual do contador

    QueryPerformanceFrequency(&frequencia);
    QueryPerformanceCounter(&contador);

    return (double)contador.QuadPart * 1000.0 / (double)frequencia.QuadPart;
}

/*
 *  getRamPicoKB()
 *  Retorna o pico de uso de RAM deste processo em KB.
 *  PeakWorkingSetSize = maior valor de RAM desde que o programa iniciou.
 */
size_t getRamPicoKB() {
    PROCESS_MEMORY_COUNTERS info;
    GetProcessMemoryInfo(GetCurrentProcess(), &info, sizeof(info));
    return (size_t)(info.PeakWorkingSetSize / 1024);
}


/* ============================================================
 *  BLOCO 2 — INFORMACOES DO SISTEMA
 * ============================================================ */

void imprimirInfoSistema() {
    MEMORYSTATUSEX memoria;
    memoria.dwLength = sizeof(MEMORYSTATUSEX);
    GlobalMemoryStatusEx(&memoria);

    SYSTEM_INFO cpu;
    GetSystemInfo(&cpu);

    char nomePC[256];
    DWORD tamanhoNome = sizeof(nomePC);
    GetComputerNameA(nomePC, &tamanhoNome);

    printf("  Maquina        : %s\n", nomePC);
    printf("  RAM Total      : %llu MB\n", memoria.ullTotalPhys / (1024 * 1024));
    printf("  RAM Disponivel : %llu MB\n", memoria.ullAvailPhys / (1024 * 1024));
    printf("  Uso atual      : %lu%%\n",   memoria.dwMemoryLoad);
    printf("  Nucleos logicos: %lu\n",     cpu.dwNumberOfProcessors);
}


/* ============================================================
 *  BLOCO 3 — GERADORES DE VETOR
 * ============================================================ */

//Valores em ordem aleatoria
void gerarAleatorio(int *v, int n) {
    for (int i = 0; i < n; i++)
        v[i] = rand() % (n * 10);
}

//Valores em ordem crescente: 0, 1, 2, 3, ... 
void gerarOrdenado(int *v, int n) {
    for (int i = 0; i < n; i++)
        v[i] = i;
}

//Valores em ordem decrescente: n, n-1, n-2, ..., 1
void gerarInverso(int *v, int n) {
    for (int i = 0; i < n; i++)
        v[i] = n - i;
}


/* ============================================================
 *  BLOCO 4 — ALGORITMOS DE ORDENACAO
 *
 *  Por que long long e nao int nos contadores?
 *  Para 50.000 elementos no pior caso o numero de operacoes
 *  pode ultrapassar 2 bilhoes (limite do int).
 *  long long suporta ate ~9,2 quintilhoes.
 * ============================================================ */

/*
 *  BubbleSort 
 *  Flag houveTroca encerra cedo se o vetor ja estiver ordenado.
 */
void bubbleSort(int *v, int n, long long *trocas, long long *comparacoes) {
    *trocas      = 0;
    *comparacoes = 0;

    int i, j;
    int houveTroca;

    for (i = 0; i < n - 1; i++) {
        houveTroca = 0;

        for (j = 0; j < n - i - 1; j++) {
            (*comparacoes)++;

            if (v[j] > v[j + 1]) {
                int temp   = v[j];
                v[j]       = v[j + 1];
                v[j + 1]   = temp;
                (*trocas)++;
                houveTroca = 1;
            }
        }

        if (!houveTroca) break;
    }
}

/*
 *  InsertionSort 
 *  Pega cada elemento (chosen/escolhido) e insere na
 *  posicao correta dentro da parte ja ordenada do vetor.
 */
void insertionSort(int *v, int n, long long *trocas, long long *comparacoes) {
    *trocas      = 0;
    *comparacoes = 0;

    int i, j;
    int escolhido; //equivalente ao 'chosen'

    for (i = 1; i < n; i++) {
        escolhido = v[i];
        j = i - 1;

        while (j >= 0 && escolhido < v[j]) {
            (*comparacoes)++;
            v[j + 1] = v[j];
            j = j - 1;
            (*trocas)++;
        }

        //conta a comparacao que encerrou o while
        if (j >= 0) (*comparacoes)++;

        v[j + 1] = escolhido;
    }
}


/* ============================================================
 *  BLOCO 5 — EXECUCAO DE UM TESTE
 *
 *  Cronometragem com QueryPerformanceCounter:
 *
 *    double tempoInicio = getTempoMS();
 *    //ordenacao
 *    double tempoMS = getTempoMS() - tempoInicio;
 *    double tempoS  = tempoMS / 1000.0
 *
 *  Muito mais preciso que clock() para vetores menores,
 *  resolucao de nanosegundos no hardware do Windows.
 * ============================================================ */

void executarTeste(const char *nomeAlgo,
                   const char *nomeCenario,
                   int n,
                   void (*gerador)  (int *, int),
                   void (*algoritmo)(int *, int, long long *, long long *)) {

    //malloc: reserva espaco na memoria para o vetor
    int *vetor = (int *)malloc(n * sizeof(int));
    if (vetor == NULL) {
        printf("ERRO: sem memoria para n=%d\n", n);
        exit(1);
    }

    gerador(vetor, n); //preenche o vetor conforme o cenario 

    // --- cronometragem --- 
    double tempoInicio = getTempoMS();            //marca o inicio           

    long long trocas, comparacoes;
    algoritmo(vetor, n, &trocas, &comparacoes);   //executa a ordenacao      

    double tempoMS = getTempoMS() - tempoInicio;  //diferenca = tempo gasto  
    double tempoS  = tempoMS / 1000.0;            //converte ms para segundos

    size_t ramPico = getRamPicoKB();

    free(vetor); //libera a memoria reservada pelo malloc 

    printf("  %-14s | %-10s | %6d | %10.4f ms | %9.6f s | %13lld | %13lld | %7zu KB\n",
           nomeAlgo, nomeCenario, n,
           tempoMS, tempoS, trocas, comparacoes, ramPico);
}


/* ============================================================
 *  BLOCO 6 — MAIN
 * ============================================================ */

int main() {

    //srand(time(NULL)): garante sequencia aleatoria diferente a cada execucao 
    srand((unsigned int)time(NULL));

    printf("============================================================\n");
    printf("  COMPARACAO: BubbleSort vs InsertionSort\n");
    printf("  Estruturas de Dados II — Engenharia de Computacao\n");
    printf("============================================================\n\n");

    imprimirInfoSistema();

    printf("\n");
    printf("  Algoritmo      | Cenario    |      N | Tempo (ms)   | Tempo (s)   |        Trocas |  Comparacoes  | RAM Pico\n");
    printf("  ---------------|------------|--------|--------------|-------------|---------------|---------------|----------\n");

    int tamanhos[] = {10000, 20000, 30000, 40000, 50000};
    int nTam = 5;

    for (int t = 0; t < nTam; t++) {
        int n = tamanhos[t];

        executarTeste("BubbleSort",    "Aleatorio", n, gerarAleatorio, bubbleSort);
        executarTeste("BubbleSort",    "Ordenado",  n, gerarOrdenado,  bubbleSort);
        executarTeste("BubbleSort",    "Inverso",   n, gerarInverso,   bubbleSort);

        printf("  ---------------|------------|--------|--------------|-------------|---------------|---------------|----------\n");

        executarTeste("InsertionSort", "Aleatorio", n, gerarAleatorio, insertionSort);
        executarTeste("InsertionSort", "Ordenado",  n, gerarOrdenado,  insertionSort);
        executarTeste("InsertionSort", "Inverso",   n, gerarInverso,   insertionSort);

        if (t < nTam - 1)
            printf("  ===============|============|========|==============|=============|===============|===============|==========\n");
    }

    printf("\n============================================================\n");
    printf("  Benchmark concluido.\n");
    printf("============================================================\n\n");

    return 0;
}
