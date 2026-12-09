/* ============================================================
   Grafo.c
   Estrutura de Dados I - UFPB - Projeto Final
   Implementacao do grafo por lista de adjacencia em vetores
   (TAD das Aulas 12 e 13) e do algoritmo de Dijkstra.

   As funcoes cria_Grafo, libera_Grafo, insereAresta, removeAresta,
   imprime_Grafo e imprimeCaminho vem do material do professor
   (repositorio exemplosed1). A funcao dijkstra_Grafo e o algoritmo
   escolhido para o projeto.
   ============================================================ */

#include <stdio.h>
#include <stdlib.h>
#include "Grafo.h"

/* eh_ponderado: 1 se as arestas tem peso.
   nro_vert:     numero de vertices (0 .. nro_vert - 1).
   grau_max:     numero maximo de vizinhos de cada vertice.
   arestas:      arestas[v] aponta para uma linha de grau_max inteiros
                 com os vizinhos de v.
   pesos:        mesma organizacao de arestas; NULL se nao ponderado.
   grau:         grau[v] = quantidade de vizinhos ja inseridos em v. */
struct grafo {
    int eh_ponderado;
    int nro_vert;
    int grau_max;
    int **arestas;
    float **pesos;
    int *grau;
};

/* ------------------------------------------------------------
   Criacao e destruicao
   ------------------------------------------------------------ */

Grafo* cria_Grafo(int nro_vert, int grau_max, int eh_ponderado) {
    Grafo *gr;
    int v;
    if (nro_vert <= 0 || grau_max <= 0)
        return NULL;
    gr = (Grafo*) malloc(sizeof(struct grafo));
    if (gr == NULL)
        return NULL;
    gr->nro_vert = nro_vert;
    gr->grau_max = grau_max;
    gr->eh_ponderado = (eh_ponderado != 0) ? 1 : 0;
    gr->arestas = NULL;
    gr->pesos = NULL;

    gr->grau = (int*) calloc(nro_vert, sizeof(int));
    if (gr->grau == NULL) {
        free(gr);
        return NULL;
    }

    /* calloc no vetor de ponteiros: linhas ainda nao alocadas valem
       NULL, o que permite liberar com seguranca em caso de falha */
    gr->arestas = (int**) calloc(nro_vert, sizeof(int*));
    if (gr->arestas == NULL) {
        libera_Grafo(gr);
        return NULL;
    }
    for (v = 0; v < nro_vert; v++) {
        gr->arestas[v] = (int*) malloc(grau_max * sizeof(int));
        if (gr->arestas[v] == NULL) {
            libera_Grafo(gr);
            return NULL;
        }
    }

    if (gr->eh_ponderado) {
        gr->pesos = (float**) calloc(nro_vert, sizeof(float*));
        if (gr->pesos == NULL) {
            libera_Grafo(gr);
            return NULL;
        }
        for (v = 0; v < nro_vert; v++) {
            gr->pesos[v] = (float*) malloc(grau_max * sizeof(float));
            if (gr->pesos[v] == NULL) {
                libera_Grafo(gr);
                return NULL;
            }
        }
    }
    return gr;
}

void libera_Grafo(Grafo* gr) {
    int v;
    if (gr == NULL)
        return;
    if (gr->arestas != NULL) {
        for (v = 0; v < gr->nro_vert; v++)
            free(gr->arestas[v]);
        free(gr->arestas);
    }
    if (gr->pesos != NULL) {
        for (v = 0; v < gr->nro_vert; v++)
            free(gr->pesos[v]);
        free(gr->pesos);
    }
    free(gr->grau);
    free(gr);
}

/* ------------------------------------------------------------
   Operacoes sobre arestas
   ------------------------------------------------------------ */

int insereAresta(Grafo* gr, int orig, int dest, int eh_digrafo, float peso) {
    if (gr == NULL)
        return 0;
    if (orig < 0 || orig >= gr->nro_vert)
        return 0;
    if (dest < 0 || dest >= gr->nro_vert)
        return 0;
    if (gr->grau[orig] == gr->grau_max)     /* linha cheia */
        return 0;

    gr->arestas[orig][gr->grau[orig]] = dest;
    if (gr->eh_ponderado)
        gr->pesos[orig][gr->grau[orig]] = peso;
    gr->grau[orig]++;

    /* nao dirigido: insere a direcao oposta. O argumento 1 impede
       que a chamada recursiva repita o processo. */
    if (eh_digrafo == 0)
        insereAresta(gr, dest, orig, 1, peso);
    return 1;
}

int removeAresta(Grafo* gr, int orig, int dest, int eh_digrafo) {
    int i = 0;
    if (gr == NULL)
        return 0;
    if (orig < 0 || orig >= gr->nro_vert)
        return 0;
    if (dest < 0 || dest >= gr->nro_vert)
        return 0;

    while (i < gr->grau[orig] && gr->arestas[orig][i] != dest)
        i++;
    if (i == gr->grau[orig])                /* aresta inexistente */
        return 0;

    /* o ultimo vizinho ocupa a posicao removida */
    gr->grau[orig]--;
    gr->arestas[orig][i] = gr->arestas[orig][gr->grau[orig]];
    if (gr->eh_ponderado)
        gr->pesos[orig][i] = gr->pesos[orig][gr->grau[orig]];

    if (eh_digrafo == 0)
        removeAresta(gr, dest, orig, 1);
    return 1;
}

/* ------------------------------------------------------------
   Consulta
   ------------------------------------------------------------ */

void imprime_Grafo(Grafo* gr) {
    int v, i;
    if (gr == NULL)
        return;
    for (v = 0; v < gr->nro_vert; v++) {
        printf("  %d (grau %d):", v, gr->grau[v]);
        for (i = 0; i < gr->grau[v]; i++) {
            if (gr->eh_ponderado)
                printf(" %d(%g)", gr->arestas[v][i], gr->pesos[v][i]);
            else
                printf(" %d", gr->arestas[v][i]);
        }
        printf("\n");
    }
}

/* ------------------------------------------------------------
   Dijkstra
   ------------------------------------------------------------ */

/* Escreve uma distancia: o numero, ou "inf" para DIST_INF. */
static void mostraDist(float d) {
    if (d >= DIST_INF)
        printf("inf");
    else
        printf("%g", d);
}

/* Mostra os vetores dist e ant (a tabela dos slides). */
static void mostraEstado(Grafo* gr, float* dist, int* ant) {
    int v;
    printf("    v:   ");
    for (v = 0; v < gr->nro_vert; v++)
        printf(" %4d", v);
    printf("\n    dist:");
    for (v = 0; v < gr->nro_vert; v++) {
        if (dist[v] >= DIST_INF)
            printf(" %4s", "inf");
        else
            printf(" %4g", dist[v]);
    }
    printf("\n    ant: ");
    for (v = 0; v < gr->nro_vert; v++)
        printf(" %4d", ant[v]);
    printf("\n");
}

int dijkstra_Grafo(Grafo* gr, int ini, float* dist, int* ant, int passos) {
    int *fechado;
    int v, u, i, w, iteracao = 0, cont = 0;
    float novo;

    if (gr == NULL || !gr->eh_ponderado)
        return -1;
    if (ini < 0 || ini >= gr->nro_vert)
        return -1;

    /* Dijkstra exige pesos nao negativos */
    for (v = 0; v < gr->nro_vert; v++)
        for (i = 0; i < gr->grau[v]; i++)
            if (gr->pesos[v][i] < 0)
                return -1;

    fechado = (int*) calloc(gr->nro_vert, sizeof(int));   /* todos abertos */
    if (fechado == NULL)
        return -1;

    /* Passo 1: inicializa */
    for (v = 0; v < gr->nro_vert; v++) {
        dist[v] = DIST_INF;
        ant[v] = -1;
    }
    dist[ini] = 0;
    if (passos) {
        printf("Estado inicial:\n");
        mostraEstado(gr, dist, ant);
    }

    while (1) {
        /* Passo 2: escolhe o aberto alcancavel de menor dist */
        u = -1;
        for (v = 0; v < gr->nro_vert; v++)
            if (!fechado[v] && dist[v] < DIST_INF)
                if (u == -1 || dist[v] < dist[u])
                    u = v;
        if (u == -1)                /* nao ha mais aberto alcancavel */
            break;

        /* Passo 3: fecha u e relaxa as arestas que saem dele */
        fechado[u] = 1;
        cont++;
        iteracao++;
        if (passos) {
            printf("Iteracao %d: fecha o vertice %d (dist ", iteracao, u);
            mostraDist(dist[u]);
            printf(")\n");
        }
        for (i = 0; i < gr->grau[u]; i++) {
            w = gr->arestas[u][i];
            if (fechado[w]) {       /* distancia ja definitiva */
                if (passos)
                    printf("  %d -> %d: ja fechado, ignora\n", u, w);
                continue;
            }
            novo = dist[u] + gr->pesos[u][i];
            if (passos) {
                printf("  %d -> %d: %g + %g = %g < ", u, w,
                       dist[u], gr->pesos[u][i], novo);
                mostraDist(dist[w]);
                printf("? ");
            }
            if (novo < dist[w]) {   /* relaxamento */
                dist[w] = novo;
                ant[w] = u;
                if (passos)
                    printf("sim, atualiza\n");
            } else if (passos) {
                printf("nao\n");
            }
        }
        if (passos)
            mostraEstado(gr, dist, ant);
        /* Passo 4: repete ate nao haver aberto alcancavel */
    }
    free(fechado);
    return cont;
}

void imprimeCaminho(int* ant, int v) {
    if (ant[v] != -1) {
        imprimeCaminho(ant, ant[v]);
        printf(" -> ");
    }
    printf("%d", v);
}
