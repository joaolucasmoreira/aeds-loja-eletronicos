#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "ordenacao/ordenacao.h"
#define QUANT_TAMANHOS 5
#define LIMITE_QUADRATICOS 10000
int main(void){
 const int tamanhos[QUANT_TAMANHOS]={100,1000,10000,100000,200000};
 const char *nomes[]={"Bubble Sort","Insertion Sort","Selection Sort","Merge Sort","Quick Sort","Heap Sort"};
 void(*metodos[])(Produto[],int,EstatisticasOrdenacao*)={bubbleSort,insertionSort,selectionSort,mergeSort,quickSort,heapSort};
 FILE *csv=fopen("resultados_ordenacao.csv","w");if(!csv){perror("Nao foi possivel criar CSV");return 1;}
 fprintf(csv,"metodo,tamanho,tempo_segundos,comparacoes,trocas_movimentacoes,status\n");srand(42);
 printf("============================================================\n TESTES DE ORDENACAO - CATALOGO DE PRODUTOS\n Criterio: codigo do produto (ordem crescente)\n============================================================\n");
 for(int t=0;t<QUANT_TAMANHOS;t++){int n=tamanhos[t];Produto *original=malloc((size_t)n*sizeof(Produto));if(!original){fprintf(stderr,"Memoria insuficiente para %d elementos.\n",n);fclose(csv);return 1;}
  for(int i=0;i<n;i++){original[i].codigo=rand();snprintf(original[i].nome,sizeof(original[i].nome),"Produto %d",i+1);strcpy(original[i].marca,"Marca teste");strcpy(original[i].categoria,"Geral");original[i].preco=10.0f+(float)(i%500);original[i].quantidade=i%100;}
  printf("\n--- Vetor com %d elementos ---\n",n);
  for(int m=0;m<6;m++){
   if((m==0||m==1||m==2)&&n>LIMITE_QUADRATICOS){printf("%-16s: nao executado neste tamanho (custo quadratico muito alto)\n",nomes[m]);fprintf(csv,"\"%s\",%d,,,,NAO EXECUTADO - custo O(n^2)\n",nomes[m],n);continue;}
   Produto *copia=malloc((size_t)n*sizeof(Produto));if(!copia){free(original);fclose(csv);return 1;}memcpy(copia,original,(size_t)n*sizeof(Produto));EstatisticasOrdenacao e={0,0};clock_t ini=clock();metodos[m](copia,n,&e);clock_t fim=clock();double tempo=(double)(fim-ini)/CLOCKS_PER_SEC;
   int ok=1;for(int i=1;i<n;i++)if(copia[i-1].codigo>copia[i].codigo){ok=0;break;}
   printf("%-16s: %10.6f s | comparacoes: %llu | trocas/mov.: %llu | %s\n",nomes[m],tempo,e.comparacoes,e.trocas,ok?"OK":"ERRO");fprintf(csv,"\"%s\",%d,%.9f,%llu,%llu,%s\n",nomes[m],n,tempo,e.comparacoes,e.trocas,ok?"OK":"ERRO");free(copia);
  }free(original);
 }
 fclose(csv);printf("\nTestes concluidos. Resultados salvos em resultados_ordenacao.csv\nBubble, Insertion e Selection foram limitados a 10.000 elementos devido ao custo O(n^2).\n");return 0;
}
