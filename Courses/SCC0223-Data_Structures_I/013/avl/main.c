#include <stdio.h>
#include "avl.h"

int main(void) {
    AVL *arvore = avl_criar();

    int inserir[] = {11, 8, 21, 16, 18, 26, 31, 6};
    int n_ins = sizeof(inserir) / sizeof(inserir[0]);

    for (int i = 0; i < n_ins; i++) {
        avl_inserir(arvore, inserir[i]);
    }

    printf("Altura apos insercoes: %d\n", avl_altura(arvore));

    ITEM *achou = avl_buscar(arvore, 18);
    if (achou != NULL) {
        printf("Chave %d encontrada!\n", *achou);
    }

    int remover[] = {31, 21, 6, 11, 18};
    int n_rem = sizeof(remover) / sizeof(remover[0]);

    for (int i = 0; i < n_rem; i++) {
        avl_remover(arvore, remover[i]);
    }

    printf("Altura apos remocoes: %d\n", avl_altura(arvore));

    avl_apagar(&arvore);
    return 0;
}