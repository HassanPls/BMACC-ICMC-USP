#include <stdio.h>
#include <stdlib.h>
#include "heap.h"

struct fila_prior {
    ITEM *vetor[TAM];
    int fim; // índice do último nó (-1 quando vazia)
};

// --- Funções Auxiliares Internas ---

static void swap(FILA_PRIOR *fp, int i, int j) {
    ITEM *tmp = fp->vetor[i];
    fp->vetor[i] = fp->vetor[j];
    fp->vetor[j] = tmp;
}

// Sobe o elemento inserido até restaurar a propriedade de Heap Máximo: O(log n)
static void fix_up(FILA_PRIOR *fp) {
    int pos = fp->fim;
    int pai = (pos - 1) / 2;

    while (pos > 0 && fp->vetor[pos]->chave > fp->vetor[pai]->chave) {
        swap(fp, pos, pai);
        pos = pai;
        pai = (pos - 1) / 2;
    }
}

// Desce a nova raiz até restaurar a propriedade de Heap Máximo: O(log n)
static void fix_down(FILA_PRIOR *fp) {
    int pos = 0;
    int fesq, fdir, maior;

    while (2 * pos + 1 <= fp->fim) { // enquanto houver pelo menos filho esquerdo
        fesq = 2 * pos + 1;
        fdir = 2 * pos + 2;
        maior = fesq;

        if (fdir <= fp->fim && fp->vetor[fdir]->chave > fp->vetor[fesq]->chave) {
            maior = fdir;
        }

        if (fp->vetor[pos]->chave >= fp->vetor[maior]->chave) {
            break;
        }

        swap(fp, pos, maior);
        pos = maior;
    }
}

// --- Funções Públicas do TAD ---

FILA_PRIOR *fp_criar(void) {
    FILA_PRIOR *fp = (FILA_PRIOR *) malloc(sizeof(FILA_PRIOR));
    if (fp != NULL) {
        fp->fim = -1;
        for (int i = 0; i < TAM; i++) {
            fp->vetor[i] = NULL;
        }
    }
    return fp;
}

void fp_apagar(FILA_PRIOR **fp) {
    if (fp != NULL && *fp != NULL) {
        for (int i = 0; i <= (*fp)->fim; i++) {
            free((*fp)->vetor[i]);
            (*fp)->vetor[i] = NULL;
        }
        free(*fp);
        *fp = NULL;
    }
}

bool fp_vazia(FILA_PRIOR *fp) {
    return (fp == NULL || fp->fim == -1);
}

bool fp_cheia(FILA_PRIOR *fp) {
    return (fp != NULL && fp->fim == TAM - 1);
}

int fp_tamanho(FILA_PRIOR *fp) {
    if (fp == NULL) return 0;
    return fp->fim + 1;
}

bool fp_inserir(FILA_PRIOR *fp, ITEM *item) {
    if (fp == NULL || item == NULL || fp_cheia(fp)) {
        return false;
    }

    fp->fim++;
    fp->vetor[fp->fim] = item;
    fix_up(fp);
    return true;
}

ITEM *fp_remover(FILA_PRIOR *fp) {
    if (fp_vazia(fp)) {
        return NULL;
    }

    ITEM *removido = fp->vetor[0];
    fp->vetor[0] = fp->vetor[fp->fim];
    fp->vetor[fp->fim] = NULL;
    fp->fim--;

    if (!fp_vazia(fp)) {
        fix_down(fp);
    }

    return removido;
}

ITEM *fp_proximo(FILA_PRIOR *fp) {
    if (fp_vazia(fp)) {
        return NULL;
    }
    return fp->vetor[0];
}