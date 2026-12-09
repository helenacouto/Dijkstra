/* ============================================================
   Grafo.h
   Estrutura de Dados I - UFPB - Projeto Final
   Grafo ponderado por lista de adjacencia em vetores, com o
   algoritmo de Dijkstra.

   Base: TAD das Aulas 12 e 13 (pasta lista-adjacencia e busca do
   repositorio exemplosed1), conforme BACKES, A. R. Algoritmos e
   Estruturas de Dados em Linguagem C. Rio de Janeiro: LTC, 2023.
   Capitulo 10, secoes 10.3 e 10.5.3.

   Cada vertice v tem uma linha arestas[v] com grau_max posicoes.
   grau[v] conta os vizinhos ja inseridos: os vizinhos de v estao
   em arestas[v][0 .. grau[v] - 1] e os pesos em pesos[v][...].

   Os vertices sao numerados de 0 a nro_vert - 1. Um grafo nao
   dirigido e guardado como um digrafo com as duas direcoes de cada
   aresta: o parametro eh_digrafo de cada operacao escolhe.

   Grafo e um tipo opaco: os campos de struct grafo ficam em Grafo.c.
   ============================================================ */

#ifndef GRAFO_H
#define GRAFO_H

/* Valor que representa o infinito em dist[]: vertice ainda nao
   alcancado. Qualquer distancia real e bem menor que isso. */
#define DIST_INF 1.0e30f

typedef struct grafo Grafo;

/* --- criacao e destruicao ---------------------------------- */

/* Cria um grafo com nro_vert vertices, cada um com espaco para ate
   grau_max vizinhos. Se eh_ponderado for 1, aloca tambem os pesos.
   Devolve NULL se nro_vert <= 0, grau_max <= 0 ou se alguma
   alocacao falhar. Custo O(nro_vert). */
Grafo* cria_Grafo(int nro_vert, int grau_max, int eh_ponderado);

/* Libera as linhas, os vetores de ponteiros, grau e a estrutura.
   Custo O(nro_vert). */
void libera_Grafo(Grafo* gr);

/* --- operacoes sobre arestas --------------------------------
   Devolvem 1 em caso de sucesso e 0 caso contrario. ---------- */

/* Insere a aresta (orig, dest) com o dado peso no fim da linha de
   orig. Se eh_digrafo for 0, insere tambem (dest, orig). Falha se
   gr for NULL, se algum vertice for invalido ou se a linha estiver
   cheia. Custo O(1). */
int insereAresta(Grafo* gr, int orig, int dest, int eh_digrafo, float peso);

/* Remove a aresta (orig, dest). Se eh_digrafo for 0, remove tambem
   (dest, orig). Falha se a aresta nao existir. Custo O(grau_max). */
int removeAresta(Grafo* gr, int orig, int dest, int eh_digrafo);

/* --- consulta ----------------------------------------------- */

/* Mostra a lista de adjacencia: uma linha por vertice, com o grau,
   os vizinhos e os pesos entre parenteses. */
void imprime_Grafo(Grafo* gr);

/* --- Dijkstra ------------------------------------------------
   Menor caminho de ini ate todos os vertices alcancaveis, em um
   grafo ponderado com pesos NAO NEGATIVOS.

   dist e ant devem ter espaco para nro_vert elementos (alocados por
   quem chama). Ao final:
     dist[v] = menor distancia de ini ate v, ou DIST_INF se v nao
               for alcancavel;
     ant[v]  = vertice anterior a v no menor caminho, ou -1 (para
               ini e para os inalcancaveis).
   Se passos for diferente de 0, mostra cada iteracao: o vertice
   fechado, os relaxamentos e os vetores dist e ant.

   Devolve a quantidade de vertices fechados (os alcancaveis a
   partir de ini), ou -1 se gr for NULL, se gr nao for ponderado,
   se ini for invalido, se houver peso negativo ou se faltar memoria.
   Custo O(|V|^2 + |A|). ---------------------------------------- */
int dijkstra_Grafo(Grafo* gr, int ini, float* dist, int* ant, int passos);

/* Imprime o caminho de ini ate v seguindo ant de tras para frente,
   no formato 0 -> 2 -> 4. A recursao inverte a ordem. */
void imprimeCaminho(int* ant, int v);

#endif /* GRAFO_H */
