#ifndef ORDENACAO_H
#define ORDENACAO_H
#include "../produto/produto.h"
typedef struct { unsigned long long comparacoes; unsigned long long trocas; } EstatisticasOrdenacao;
void bubbleSort(Produto vetor[], int tamanho, EstatisticasOrdenacao *estatisticas);
void insertionSort(Produto vetor[], int tamanho, EstatisticasOrdenacao *estatisticas);
void selectionSort(Produto vetor[], int tamanho, EstatisticasOrdenacao *estatisticas);
void mergeSort(Produto vetor[], int tamanho, EstatisticasOrdenacao *estatisticas);
void quickSort(Produto vetor[], int tamanho, EstatisticasOrdenacao *estatisticas);
void heapSort(Produto vetor[], int tamanho, EstatisticasOrdenacao *estatisticas);
#endif
