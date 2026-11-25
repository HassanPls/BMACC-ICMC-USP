#ifndef AVL_H
#define AVL_H

#include <stdbool.h>

typedef int ITEM;
typedef struct avl AVL;

AVL *avl_criar(void);
void avl_apagar(AVL **arvore);
bool avl_vazia(AVL *T);
bool avl_inserir(AVL *T, ITEM item);
bool avl_remover(AVL *T, int chave);
ITEM *avl_buscar(AVL *T, int chave);
int avl_altura(AVL *T);

#endif