/* ============================================================
   main.c
   Estrutura de Dados I - UFPB - Projeto Final: Dijkstra

   Le um grafo ponderado e uma origem, executa o algoritmo de
   Dijkstra e mostra a menor distancia e o caminho ate cada vertice.

   Uso:  ./dijkstra [arquivo] [-v]
     arquivo  grafo no formato descrito no README (se omitido, le da
              entrada padrao)
     -v       mostra o passo a passo de cada iteracao

   Formato da entrada:
     n m eh_digrafo origem
     orig dest peso          (m linhas)
   ============================================================ */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Grafo.h"

/* Mostra a tabela final: v, dist, ant e o caminho. */
static void mostraResultado(int n, int ini, float *dist, int *ant) {
    int v;
    printf("Menores caminhos a partir de %d:\n", ini);
    printf("%-3s %-6s %-4s %s\n", "v", "dist", "ant", "caminho");
    for (v = 0; v < n; v++) {
        printf("%-3d ", v);
        if (dist[v] >= DIST_INF) {
            printf("%-6s %-4d sem caminho\n", "inf", ant[v]);
        } else {
            printf("%-6g %-4d ", dist[v], ant[v]);
            imprimeCaminho(ant, v);
            printf("\n");
        }
    }
}

int main(int argc, char *argv[]) {
    FILE *f = stdin;
    const char *nome = NULL;
    int passos = 0;
    int n, m, eh_digrafo, ini, k, grau_max;
    int *orig = NULL, *dest = NULL, *deg = NULL, *ant = NULL;
    float *peso = NULL, *dist = NULL;
    Grafo *gr = NULL;
    int ret = 1;

    for (k = 1; k < argc; k++) {
        if (strcmp(argv[k], "-v") == 0)
            passos = 1;
        else
            nome = argv[k];
    }
    if (nome != NULL) {
        f = fopen(nome, "r");
        if (f == NULL) {
            printf("erro: nao foi possivel abrir %s\n", nome);
            return 1;
        }
    }

    if (fscanf(f, "%d %d %d %d", &n, &m, &eh_digrafo, &ini) != 4 ||
        n <= 0 || m < 0 || ini < 0 || ini >= n) {
        printf("erro: primeira linha invalida (esperado: n m eh_digrafo origem)\n");
        goto fim;
    }

    orig = (int*) malloc((m > 0 ? m : 1) * sizeof(int));
    dest = (int*) malloc((m > 0 ? m : 1) * sizeof(int));
    peso = (float*) malloc((m > 0 ? m : 1) * sizeof(float));
    deg = (int*) calloc(n, sizeof(int));
    dist = (float*) malloc(n * sizeof(float));
    ant = (int*) malloc(n * sizeof(int));
    if (!orig || !dest || !peso || !deg || !dist || !ant) {
        printf("erro: falta de memoria\n");
        goto fim;
    }

    /* le as arestas e conta os graus para dimensionar grau_max */
    for (k = 0; k < m; k++) {
        if (fscanf(f, "%d %d %f", &orig[k], &dest[k], &peso[k]) != 3) {
            printf("erro: aresta %d incompleta\n", k + 1);
            goto fim;
        }
        if (orig[k] < 0 || orig[k] >= n || dest[k] < 0 || dest[k] >= n) {
            printf("erro: aresta %d com vertice fora de 0..%d\n", k + 1, n - 1);
            goto fim;
        }
        if (peso[k] < 0) {
            printf("erro: aresta %d com peso negativo (o Dijkstra exige pesos >= 0)\n", k + 1);
            goto fim;
        }
        deg[orig[k]]++;
        if (!eh_digrafo)
            deg[dest[k]]++;
    }
    grau_max = 1;
    for (k = 0; k < n; k++)
        if (deg[k] > grau_max)
            grau_max = deg[k];

    gr = cria_Grafo(n, grau_max, 1);
    if (gr == NULL) {
        printf("erro: falha ao criar o grafo\n");
        goto fim;
    }
    for (k = 0; k < m; k++)
        insereAresta(gr, orig[k], dest[k], eh_digrafo, peso[k]);

    printf("Lista de adjacencia (%s):\n", eh_digrafo ? "digrafo" : "nao dirigido");
    imprime_Grafo(gr);
    printf("\n");

    if (dijkstra_Grafo(gr, ini, dist, ant, passos) < 0) {
        printf("erro: o Dijkstra nao pode ser executado\n");
        goto fim;
    }
    if (passos)
        printf("\n");
    mostraResultado(n, ini, dist, ant);
    ret = 0;

fim:
    libera_Grafo(gr);
    free(orig);
    free(dest);
    free(peso);
    free(deg);
    free(dist);
    free(ant);
    if (f != stdin)
        fclose(f);
    return ret;
}
