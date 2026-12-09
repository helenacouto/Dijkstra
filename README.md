# Projeto Final de Estrutura de Dados I: Algoritmo de Dijkstra

- **Nome:** Helena Couto dos Santos
- **Matrícula:** 20250019358
- **Algoritmo escolhido:** Dijkstra (algoritmo 9 da lista)
- **Link do vídeo:** [Vídeo explicativo no Youtube](https://www.youtube.com/watch?v=6DYgpPtfzPI)

Prof. Daniel Faustino Lacerda de Souza · Estrutura de Dados I (2026.2) · UFPB

## O que o programa faz

Lê um grafo ponderado e um vértice de origem, executa o algoritmo de Dijkstra e mostra a
menor distância e o caminho da origem até cada vértice. O grafo pode ser não dirigido ou
dirigido, e os pesos precisam ser maiores ou iguais a zero. Com a opção `-v`, o programa
também mostra o passo a passo de cada iteração (o vértice fechado, os relaxamentos e os
vetores `dist` e `ant`), o mesmo da execução à mão feita no vídeo.

## Origem do código

O TAD `Grafo` (lista de adjacência em vetores) vem do repositório `exemplosed1` do professor,
das Aulas 12 e 13 (pastas `lista-adjacencia` e `busca`), baseado em BACKES, A. R. *Algoritmos e
estruturas de dados em linguagem C*, capítulo 10, seção 10.3. Foram reaproveitados
`cria_Grafo`, `libera_Grafo`, `insereAresta`, `removeAresta`, `imprime_Grafo` e `imprimeCaminho`.
As buscas em profundidade e em largura não foram incluídas.

O que é de minha autoria:

- `dijkstra_Grafo` em `Grafo.c` (seção 10.5.3 do livro e seção 4.4 de Sedgewick e Wayne como
  referência), com os vetores `dist`, `ant` e `fechado`;
- `main.c`, que lê o grafo, dimensiona o `grau_max`, chama o algoritmo e mostra o resultado;
- o modo `-v`, com o passo a passo.

## Arquivos

| Arquivo | Conteúdo |
|---|---|
| `Grafo.h` | Interface do TAD (tipo opaco `Grafo`), `DIST_INF` e os protótipos |
| `Grafo.c` | `struct grafo`, o TAD e a função `dijkstra_Grafo` |
| `main.c` | Leitura da entrada, chamada do algoritmo e impressão do resultado |
| `Makefile` | Compilação separada dos módulos |
| `exemplos/` | Entradas de teste e as saídas esperadas do exemplo principal |

## Como compilar

```bash
make
```

Ou, sem o `make`:

```bash
gcc -Wall -Wextra -std=c99 -o dijkstra main.c Grafo.c
```

Compila sem nenhum aviso com `-Wall -Wextra`, e o `valgrind --leak-check=full` não acusa
vazamento nem erro de acesso.

## Como executar

```bash
./dijkstra exemplos/exemplo.txt        # resultado
./dijkstra exemplos/exemplo.txt -v     # resultado com o passo a passo
./dijkstra < exemplos/exemplo.txt      # também lê da entrada padrão
```

## Formato da entrada

```
n m eh_digrafo origem
orig dest peso        (m linhas)
```

| Campo | Significado |
|---|---|
| `n` | número de vértices, numerados de 0 a n-1 |
| `m` | número de arestas |
| `eh_digrafo` | 0 para grafo não dirigido (cada aresta vale nas duas direções), 1 para dirigido |
| `origem` | vértice de onde partem os caminhos |
| `orig dest peso` | uma aresta por linha; o peso pode ser decimal e não pode ser negativo |

O programa informa erro para vértice fora de 0..n-1, aresta incompleta e peso negativo.

## Exemplo de entrada e saída

Este é o grafo do vídeo: o grafo da Aula 13 com pesos, origem no vértice 0.

| Aresta | 0-1 | 0-2 | 1-3 | 1-4 | 2-4 | 3-5 | 4-5 |
|---|---|---|---|---|---|---|---|
| Peso | 4 | 1 | 2 | 1 | 1 | 1 | 6 |

O desenho é o da Aula 13: o 0 à esquerda, o 1 e o 3 em cima, o 2 e o 4 embaixo, o 5 à direita.

`exemplos/exemplo.txt`:

```
6 7 0 0
0 1 4
0 2 1
1 3 2
1 4 1
2 4 1
3 5 1
4 5 6
```

Saída de `./dijkstra exemplos/exemplo.txt`:

```
Lista de adjacencia (nao dirigido):
  0 (grau 2): 1(4) 2(1)
  1 (grau 3): 0(4) 3(2) 4(1)
  2 (grau 2): 0(1) 4(1)
  3 (grau 2): 1(2) 5(1)
  4 (grau 3): 1(1) 2(1) 5(6)
  5 (grau 2): 3(1) 4(6)

Menores caminhos a partir de 0:
v   dist   ant  caminho
0   0      -1   0
1   3      4    0 -> 2 -> 4 -> 1
2   1      0    0 -> 2
3   5      1    0 -> 2 -> 4 -> 1 -> 3
4   2      2    0 -> 2 -> 4
5   6      3    0 -> 2 -> 4 -> 1 -> 3 -> 5
```

A saída completa com `-v` está em `exemplos/exemplo_saida_passos.txt`. Ela coincide com a
execução à mão: os vértices são fechados na ordem 0, 2, 4, 1, 3, 5, e `dist[1]` melhora de 4
para 3 e `dist[5]` de 8 para 6.

## Outros exemplos

| Arquivo | O que mostra |
|---|---|
| `exemplos/desconexo.txt` | vértices 3 e 4 inalcançáveis: `dist = inf` e "sem caminho"; pesos decimais |
| `exemplos/digrafo.txt` | grafo dirigido, em que 0 → 2 → 1 vence a aresta direta 0 → 1 |
| `exemplos/negativo.txt` | peso negativo: o programa recusa a entrada com uma mensagem de erro |

## A estrutura e o algoritmo

`dijkstra_Grafo(gr, ini, dist, ant, passos)` segue os 4 passos do vídeo:

1. **Inicializa:** `dist[ini] = 0`, `dist` dos demais `DIST_INF` (o ∞), `ant = -1`, todos abertos
   (`fechado` zerado).
2. **Escolhe:** entre os abertos alcançáveis, o vértice `u` de menor `dist`.
3. **Fecha e relaxa:** marca `fechado[u] = 1` e, para cada vizinho `w` ainda aberto, testa
   `dist[u] + peso < dist[w]`; se for verdade, atualiza `dist[w]` e `ant[w] = u`.
4. **Repete** até não haver aberto alcançável.

O caminho até `v` é reconstruído por `imprimeCaminho`, que segue `ant` de trás para frente.

## Custo

| Parte | Custo | De onde vem |
|---|---|---|
| Escolher o aberto de menor `dist` | O(\|V\|) por iteração | laço `for` sobre todos os vértices |
| Iterações do laço principal | \|V\| no máximo | cada vértice é fechado uma única vez |
| Relaxamentos | O(\|A\|) no total | a linha de cada vértice é percorrida uma só vez |
| **Total** | **O(\|V\|² + \|A\|)** | \|V\| escolhas de custo \|V\|, mais as arestas |

Em grafo não dirigido, \|A\| conta cada aresta duas vezes, uma em cada linha. Com uma fila de
prioridade (heap) no lugar da busca linear, o custo cairia para O((\|V\| + \|A\|) log \|V\|); aqui
foi mantida a busca linear, que é a forma do livro e a mais simples de explicar.

Memória auxiliar: o vetor `fechado` (O(\|V\|)), além de `dist` e `ant`, alocados por quem chama.

## Convenções

- Nomes no padrão do livro e do professor (`cria_Grafo`, `insereAresta`, `dijkstra_Grafo`).
- `dijkstra_Grafo` devolve a quantidade de vértices fechados, ou `-1` se `gr` for `NULL`, se o
  grafo não for ponderado, se `ini` for inválido ou se houver peso negativo.
- `dist` e `ant` são alocados por quem chama, com `nro_vert` posições.
- Comentários sem acentuação nos arquivos `.c` e `.h`.
