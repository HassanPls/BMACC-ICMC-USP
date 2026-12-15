#include <stdio.h>
#include <stdlib.h>
#include "heap.h"

static ITEM *criar_item(int elem, int chave) {
    ITEM *it = (ITEM *) malloc(sizeof(ITEM));
    if (it != NULL) {
        it->elem = elem;
        it->chave = chave;
    }
    return it;
}

int main(void) {
    FILA_PRIOR *fp = fp_criar();

    // Exemplo simulando requisições (elem = NUSP, chave = prioridade/média * 100)
    fp_inserir(fp, criar_item(45645, 820));
    fp_inserir(fp, criar_item(68577, 950));
    fp_inserir(fp, criar_item(99093, 780));
    fp_inserir(fp, criar_item(45544, 910));

    ITEM *prox = fp_proximo(fp);
    if (prox != NULL) {
        printf("Maior prioridade no topo: elem=%d | chave=%d\n", prox->elem, prox->chave);
    }

    while (!fp_vazia(fp)) {
        ITEM *atendido = fp_remover(fp);
        printf("Removido: elem=%d | chave=%d\n", atendido->elem, atendido->chave);
        free(atendido);
    }

    fp_apagar(&fp);
    return 0;
}