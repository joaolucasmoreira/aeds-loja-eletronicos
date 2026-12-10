#include <stdlib.h>
#include "ordenacao.h"

static void trocar(Produto *a, Produto *b, EstatisticasOrdenacao *e) {
    Produto aux = *a; *a = *b; *b = aux; e->trocas++;
}
void bubbleSort(Produto v[], int n, EstatisticasOrdenacao *e) {
    for (int i=0;i<n-1;i++) { int mudou=0; for (int j=0;j<n-i-1;j++) { e->comparacoes++; if(v[j].codigo>v[j+1].codigo){trocar(&v[j],&v[j+1],e);mudou=1;} } if(!mudou)break; }
}
void insertionSort(Produto v[], int n, EstatisticasOrdenacao *e) {
    for(int i=1;i<n;i++){Produto chave=v[i];int j=i-1;while(j>=0){e->comparacoes++;if(v[j].codigo>chave.codigo){v[j+1]=v[j];e->trocas++;j--;}else break;}v[j+1]=chave;e->trocas++;}
}
void selectionSort(Produto v[], int n, EstatisticasOrdenacao *e) {
    for(int i=0;i<n-1;i++){int menor=i;for(int j=i+1;j<n;j++){e->comparacoes++;if(v[j].codigo<v[menor].codigo)menor=j;}if(menor!=i)trocar(&v[i],&v[menor],e);}
}
static void merge(Produto v[],Produto a[],int ini,int meio,int fim,EstatisticasOrdenacao *e){int i=ini,j=meio+1,k=ini;while(i<=meio&&j<=fim){e->comparacoes++;if(v[i].codigo<=v[j].codigo)a[k++]=v[i++];else a[k++]=v[j++];e->trocas++;}while(i<=meio){a[k++]=v[i++];e->trocas++;}while(j<=fim){a[k++]=v[j++];e->trocas++;}for(i=ini;i<=fim;i++){v[i]=a[i];e->trocas++;}}
static void mergeRec(Produto v[],Produto a[],int ini,int fim,EstatisticasOrdenacao *e){if(ini>=fim)return;int meio=ini+(fim-ini)/2;mergeRec(v,a,ini,meio,e);mergeRec(v,a,meio+1,fim,e);merge(v,a,ini,meio,fim,e);}
void mergeSort(Produto v[],int n,EstatisticasOrdenacao *e){if(n<2)return;Produto *a=malloc((size_t)n*sizeof(Produto));if(!a)return;mergeRec(v,a,0,n-1,e);free(a);}
static int particionar(Produto v[],int baixo,int alto,EstatisticasOrdenacao *e){int pivo=v[baixo+(alto-baixo)/2].codigo,i=baixo-1,j=alto+1;for(;;){do{i++;e->comparacoes++;}while(v[i].codigo<pivo);do{j--;e->comparacoes++;}while(v[j].codigo>pivo);if(i>=j)return j;trocar(&v[i],&v[j],e);}}
static void quickRec(Produto v[],int baixo,int alto,EstatisticasOrdenacao *e){if(baixo<alto){int p=particionar(v,baixo,alto,e);quickRec(v,baixo,p,e);quickRec(v,p+1,alto,e);}}
void quickSort(Produto v[],int n,EstatisticasOrdenacao *e){if(n>1)quickRec(v,0,n-1,e);}
static void heapify(Produto v[],int n,int raiz,EstatisticasOrdenacao *e){int maior=raiz,esq=2*raiz+1,dir=2*raiz+2;if(esq<n){e->comparacoes++;if(v[esq].codigo>v[maior].codigo)maior=esq;}if(dir<n){e->comparacoes++;if(v[dir].codigo>v[maior].codigo)maior=dir;}if(maior!=raiz){trocar(&v[raiz],&v[maior],e);heapify(v,n,maior,e);}}
void heapSort(Produto v[],int n,EstatisticasOrdenacao *e){for(int i=n/2-1;i>=0;i--)heapify(v,n,i,e);for(int i=n-1;i>0;i--){trocar(&v[0],&v[i],e);heapify(v,i,0,e);}}
