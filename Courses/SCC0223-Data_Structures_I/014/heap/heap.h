#ifndef HEAP_H
#define HEAP_H

#include <stdbool.h>

#define TAM 100

typedef struct item {
    int elem;   // informação / identificador (ex.: NUSP)
    int chave;  // prioridade (ex.: média ou peso)
} ITEM;

typedef struct fila_prior FILA_PRIOR;

FILA_PRIOR *fp_criar(void);
void fp_apagar(FILA_PRIOR **fp);
bool fp_vazia(FILA_PRIOR *fp);
bool fp_cheia(FILA_PRIOR *fp);
int fp_tamanho(FILA_PRIOR *fp);
bool fp_inserir(FILA_PRIOR *fp, ITEM *item);
ITEM *fp_remover(FILA_PRIOR *fp);
ITEM *fp_proximo(FILA_PRIOR *fp);

#endif