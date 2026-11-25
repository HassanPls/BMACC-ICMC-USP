#include <stdio.h>
#include <stdlib.h>
#include "avl.h"

#define max(a, b) (((a) > (b)) ? (a) : (b))

typedef struct no NO;

struct no {
    ITEM item;
    NO *fesq;
    NO *fdir;
    int altura;
};

struct avl {
    NO *raiz;
};

// --- Funções Auxiliares Internas ---

static int avl_altura_no(NO *no) {
    if (no == NULL) {
        return -1;
    }
    return no->altura;
}

static int avl_fb_no(NO *no) {
    if (no == NULL) {
        return 0;
    }
    return avl_altura_no(no->fesq) - avl_altura_no(no->fdir);
}

static void avl_atualizar_altura(NO *no) {
    if (no != NULL) {
        no->altura = max(avl_altura_no(no->fesq), avl_altura_no(no->fdir)) + 1;
    }
}

static NO *avl_criar_no(ITEM item) {
    NO *pnovo = (NO *) malloc(sizeof(NO));
    if (pnovo != NULL) {
        pnovo->item = item;
        pnovo->fesq = NULL;
        pnovo->fdir = NULL;
        pnovo->altura = 0;
    }
    return pnovo;
}

static void avl_apagar_nos(NO **raiz) {
    if (*raiz != NULL) {
        avl_apagar_nos(&(*raiz)->fesq);
        avl_apagar_nos(&(*raiz)->fdir);
        free(*raiz);
        *raiz = NULL;
    }
}

// --- Rotações ---

static NO *rodar_direita(NO *a) {
    NO *b = a->fesq;
    a->fesq = b->fdir;
    b->fdir = a;

    avl_atualizar_altura(a);
    avl_atualizar_altura(b);

    return b;
}

static NO *rodar_esquerda(NO *a) {
    NO *b = a->fdir;
    a->fdir = b->fesq;
    b->fesq = a;

    avl_atualizar_altura(a);
    avl_atualizar_altura(b);

    return b;
}

static NO *rodar_esquerda_direita(NO *a) {
    a->fesq = rodar_esquerda(a->fesq);
    return rodar_direita(a);
}

static NO *rodar_direita_esquerda(NO *a) {
    a->fdir = rodar_direita(a->fdir);
    return rodar_esquerda(a);
}

static NO *avl_rebalancear_no(NO *no) {
    if (no == NULL) return NULL;

    avl_atualizar_altura(no);
    int fb = avl_fb_no(no);

    // Desbalanceamento à esquerda (FB == 2)
    if (fb == 2) {
        if (avl_fb_no(no->fesq) >= 0) {
            return rodar_direita(no);
        } else {
            return rodar_esquerda_direita(no);
        }
    }

    // Desbalanceamento à direita (FB == -2)
    if (fb == -2) {
        if (avl_fb_no(no->fdir) <= 0) {
            return rodar_esquerda(no);
        } else {
            return rodar_direita_esquerda(no);
        }
    }

    return no;
}

// --- Inserção, Busca e Remoção Internas ---

static bool avl_inserir_no(NO **raiz, ITEM item, bool *inseriu) {
    if (*raiz == NULL) {
        *raiz = avl_criar_no(item);
        *inseriu = (*raiz != NULL);
        return *inseriu;
    }

    if (item < (*raiz)->item) {
        avl_inserir_no(&(*raiz)->fesq, item, inseriu);
    } else if (item > (*raiz)->item) {
        avl_inserir_no(&(*raiz)->fdir, item, inseriu);
    } else {
        *inseriu = false; // Chave duplicada
        return false;
    }

    if (*inseriu) {
        *raiz = avl_rebalancear_no(*raiz);
    }

    return *inseriu;
}

static NO *avl_buscar_no(NO *raiz, int chave) {
    if (raiz == NULL) return NULL;
    if (chave == raiz->item) return raiz;
    if (chave < raiz->item)
        return avl_buscar_no(raiz->fesq, chave);
    else
        return avl_buscar_no(raiz->fdir, chave);
}

static NO *menor_no(NO *no) {
    NO *atual = no;
    while (atual != NULL && atual->fesq != NULL) {
        atual = atual->fesq;
    }
    return atual;
}

static bool avl_remover_no(NO **raiz, int chave, bool *removeu) {
    if (*raiz == NULL) {
        *removeu = false;
        return false;
    }

    if (chave < (*raiz)->item) {
        avl_remover_no(&(*raiz)->fesq, chave, removeu);
    } else if (chave > (*raiz)->item) {
        avl_remover_no(&(*raiz)->fdir, chave, removeu);
    } else {
        *removeu = true;
        NO *aux = *raiz;

        // Nó com 0 ou 1 filho
        if ((*raiz)->fesq == NULL) {
            *raiz = (*raiz)->fdir;
            free(aux);
        } else if ((*raiz)->fdir == NULL) {
            *raiz = (*raiz)->fesq;
            free(aux);
        } else {
            // Nó com 2 filhos: substitui pelo menor da subárvore direita
            NO *sucessor = menor_no((*raiz)->fdir);
            (*raiz)->item = sucessor->item;
            bool dummy = false;
            avl_remover_no(&(*raiz)->fdir, sucessor->item, &dummy);
        }
    }

    if (*removeu && *raiz != NULL) {
        *raiz = avl_rebalancear_no(*raiz);
    }

    return *removeu;
}

// --- Funções Públicas do TAD ---

AVL *avl_criar(void) {
    AVL *r = (AVL *) malloc(sizeof(AVL));
    if (r != NULL) {
        r->raiz = NULL;
    }
    return r;
}

void avl_apagar(AVL **arvore) {
    if (arvore != NULL && *arvore != NULL) {
        avl_apagar_nos(&(*arvore)->raiz);
        free(*arvore);
        *arvore = NULL;
    }
}

bool avl_vazia(AVL *T) {
    return (T == NULL || T->raiz == NULL);
}

bool avl_inserir(AVL *T, ITEM item) {
    if (T == NULL) return false;
    bool inseriu = false;
    return avl_inserir_no(&(T->raiz), item, &inseriu);
}

bool avl_remover(AVL *T, int chave) {
    if (avl_vazia(T)) return false;
    bool removeu = false;
    return avl_remover_no(&(T->raiz), chave, &removeu);
}

ITEM *avl_buscar(AVL *T, int chave) {
    if (avl_vazia(T)) return NULL;
    NO *no = avl_buscar_no(T->raiz, chave);
    if (no != NULL) return &(no->item);
    return NULL;
}

int avl_altura(AVL *T) {
    if (avl_vazia(T)) return -1;
    return T->raiz->altura;
}