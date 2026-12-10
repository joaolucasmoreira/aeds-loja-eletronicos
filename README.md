# AEDS I - Loja de Eletrônicos

Projeto em C desenvolvido para as atividades avaliativas da disciplina.

## Estruturas implementadas
- **Vetor:** cadastro de produtos (Parte 1).
- **Lista encadeada:** cadastro de clientes.
- **Fila:** clientes aguardando atendimento (FIFO).
- **Pilha:** histórico de operações da loja (LIFO).
- **Árvore binária de busca:** catálogo de produtos organizado pelo código.
- **Ordenação (Parte 3):** seis métodos para ordenar um vetor de produtos pelo código.

## Parte 3 - Métodos de ordenação
Foram implementados Bubble Sort, Insertion Sort, Selection Sort, Merge Sort, Quick Sort e Heap Sort. O programa de testes gera vetores com 100, 1.000, 10.000, 100.000 e 200.000 produtos, executa os métodos e registra tempo, comparações e trocas/movimentações.

### Compilar e executar o sistema principal
Na pasta raiz:

```bash
gcc -std=c11 -Wall -Wextra main.c produto/produto.c cliente/cliente.c fila/fila.c pilha/pilha.c arvore/arvore.c -o main.exe
```

No PowerShell:

```powershell
.\main.exe
```

### Compilar e executar os testes de ordenação

```bash
gcc -std=c11 -O2 -Wall -Wextra benchmark.c ordenacao/ordenacao.c -o benchmark.exe
```

No PowerShell:

```powershell
.\benchmark.exe
```

O programa gera `resultados_ordenacao.csv`, que pode ser aberto no Excel ou LibreOffice Calc.
