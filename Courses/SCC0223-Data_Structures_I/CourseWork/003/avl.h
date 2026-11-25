#ifndef AVL_H
#define AVL_H

#include <stdbool.h>

/**
 * Nó de uma árvore AVL aumentada usada para manter o ranking geral.
 * Ordenação: maior total real primeiro; em empate, menor `musica_id` primeiro.
 *
 * Atenção: `total` armazena o valor RELATIVO a `RankingAVL.impulso_acumulado`,
 * de modo que o total real da música é sempre (total + impulso_acumulado).
 */
typedef struct NoAVL NoAVL;

struct NoAVL {
    int musica_id;      /* Identificador da música (>= 1) */
    int total;          /* Total relativo ao impulso acumulado da árvore */
    int altura;         /* Altura do nó para balanceamento AVL */
    int subtree_size;   /* Quantidade de nós na subárvore (inclui o próprio nó) */
    NoAVL* esq;         /* Filho esquerdo */
    NoAVL* dir;         /* Filho direito */
};

/**
 * Estrutura do ranking geral com acesso direto O(1) via `vetor_ponteiros`
 * e suporte a IMPULSO em O(1) via `impulso_acumulado`.
 */
typedef struct {
    NoAVL** vetor_ponteiros;  /* Mapeia musica_id -> NoAVL* (NULL se fora do ranking) */
    NoAVL* raiz;              /* Raiz da árvore AVL */
    int max_musicas;          /* Capacidade máxima de IDs de música */
    int total_musicas_ativas; /* Quantidade de músicas com total real > 0 */
    int impulso_acumulado;    /* Soma acumulada de IMPULSO aplicada às músicas ativas */
} RankingAVL;

/* Cria o ranking para até `max_musicas`. Retorna NULL em falha de alocação. */
RankingAVL* criar_ranking(int max_musicas);

/* Libera todos os nós da árvore, o vetor de ponteiros e a estrutura do ranking. */
void liberar_ranking(RankingAVL* r);

/* Define o `novo_total_real` de `musica_id` no ranking (remove se <= 0). */
bool definir_total_musica(RankingAVL* r, int musica_id, int novo_total_real);

/* Remove `musica_id` do ranking e zera seu ponteiro direto, se estiver presente. */
bool remover_musica_ranking(RankingAVL* r, int musica_id);

/* Soma `x` a todas as músicas já presentes no ranking (sem efeito se vazio). */
void aplicar_impulso(RankingAVL* r, int x);

/* Retorna o ponteiro para o nó de `musica_id` na AVL ou NULL se não estiver no ranking. */
NoAVL* buscar_no_musica(RankingAVL* r, int musica_id);

/* Retorna a posição (a partir de 1) de `musica_id` no ranking ou -1 se ausente. */
int obter_posicao(RankingAVL* r, int musica_id);

/* Retorna o ID da música na posição `k` (a partir de 1) ou -1 se k inválido/maior que o tamanho. */
int obter_kesima(RankingAVL* r, int k);

/* Retorna quantas músicas ativas possuem total real no intervalo fechado [a, b]. */
int contar_faixa(RankingAVL* r, int a, int b);

#endif