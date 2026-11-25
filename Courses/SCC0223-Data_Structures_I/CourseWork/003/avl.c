#include "avl.h"
#include <stdlib.h>
#include <limits.h>

/* Altura de um nó (0 se NULL). */
static int altura_no(const NoAVL* n) {
    return n ? n->altura : 0;
}

/* Tamanho da subárvore de um nó (0 se NULL). */
static int tamanho_no(const NoAVL* n) {
    return n ? n->subtree_size : 0;
}

static int max_int(int a, int b) {
    return (a > b) ? a : b;
}

/* Recalcula altura e tamanho da subárvore após mudança nos filhos. */
static void atualizar_no(NoAVL* n) {
    if (!n) return;
    n->altura = 1 + max_int(altura_no(n->esq), altura_no(n->dir));
    n->subtree_size = 1 + tamanho_no(n->esq) + tamanho_no(n->dir);
}

/* Compara (total, id): maior total primeiro; empate, menor id primeiro. */
static int comparar_chaves(int total_a, int id_a, int total_b, int id_b) {
    if (total_a != total_b) {
        return (total_a > total_b) ? -1 : 1;
    }
    if (id_a != id_b) {
        return (id_a < id_b) ? -1 : 1;
    }
    return 0;
}

static int comparar_nos(const NoAVL* a, const NoAVL* b) {
    return comparar_chaves(a->total, a->musica_id, b->total, b->musica_id);
}

/* Aloca um nó folha com os campos básicos preenchidos. */
static NoAVL* criar_no(int musica_id, int total_relativo) {
    NoAVL* n = malloc(sizeof(NoAVL));
    if (!n) return NULL;
    n->musica_id = musica_id;
    n->total = total_relativo;
    n->altura = 1;
    n->subtree_size = 1;
    n->esq = NULL;
    n->dir = NULL;
    return n;
}

/* Rotação à direita em torno de y; retorna a nova raiz da subárvore. */
static NoAVL* rotacao_dir(NoAVL* y) {
    NoAVL* x = y->esq;
    NoAVL* T2 = x->dir;

    x->dir = y;
    y->esq = T2;

    atualizar_no(y);
    atualizar_no(x);

    return x;
}

/* Rotação à esquerda em torno de x; retorna a nova raiz da subárvore. */
static NoAVL* rotacao_esq(NoAVL* x) {
    NoAVL* y = x->dir;
    NoAVL* T2 = y->esq;

    y->esq = x;
    x->dir = T2;

    atualizar_no(x);
    atualizar_no(y);

    return y;
}

/* Fator de balanceamento: altura(esq) - altura(dir). */
static int fator_balanceamento(const NoAVL* n) {
    return n ? (altura_no(n->esq) - altura_no(n->dir)) : 0;
}

/* Reequilibra o nó e retorna a nova raiz da subárvore. */
static NoAVL* balancear(NoAVL* no) {
    if (!no) return NULL;

    atualizar_no(no);
    int fb = fator_balanceamento(no);

    if (fb > 1 && fator_balanceamento(no->esq) >= 0) {
        return rotacao_dir(no);
    }

    if (fb > 1 && fator_balanceamento(no->esq) < 0) {
        no->esq = rotacao_esq(no->esq);
        return rotacao_dir(no);
    }

    if (fb < -1 && fator_balanceamento(no->dir) <= 0) {
        return rotacao_esq(no);
    }

    if (fb < -1 && fator_balanceamento(no->dir) > 0) {
        no->dir = rotacao_dir(no->dir);
        return rotacao_esq(no);
    }

    return no;
}

/* Insere `novo` na subárvore e atualiza o vetor de ponteiros no ponto de inserção. */
static NoAVL* inserir_no(NoAVL* raiz, NoAVL* novo, NoAVL** vetor_ptr, bool* inseriu) {
    if (!raiz) {
        vetor_ptr[novo->musica_id] = novo;
        *inseriu = true;
        return novo;
    }

    if (comparar_nos(novo, raiz) < 0) {
        raiz->esq = inserir_no(raiz->esq, novo, vetor_ptr, inseriu);
    } else {
        raiz->dir = inserir_no(raiz->dir, novo, vetor_ptr, inseriu);
    }

    return balancear(raiz);
}

/* Menor nó (mais à esquerda) de uma subárvore. */
static NoAVL* menor_no(NoAVL* no) {
    NoAVL* atual = no;
    while (atual && atual->esq != NULL) {
        atual = atual->esq;
    }
    return atual;
}

/* Remove o nó identificado por (total, id) e ajusta o vetor de ponteiros. */
static NoAVL* remover_no_por_chave(NoAVL* raiz, int total, int musica_id, NoAVL** vetor_ptr, bool* removeu) {
    if (!raiz) return NULL;

    int cmp = comparar_chaves(total, musica_id, raiz->total, raiz->musica_id);

    if (cmp < 0) {
        raiz->esq = remover_no_por_chave(raiz->esq, total, musica_id, vetor_ptr, removeu);
    } else if (cmp > 0) {
        raiz->dir = remover_no_por_chave(raiz->dir, total, musica_id, vetor_ptr, removeu);
    } else {
        *removeu = true;
        if (!raiz->esq || !raiz->dir) {
            NoAVL* temp = raiz->esq ? raiz->esq : raiz->dir;
            free(raiz);
            return temp;
        }
        NoAVL* sucessor = menor_no(raiz->dir);
        raiz->musica_id = sucessor->musica_id;
        raiz->total = sucessor->total;
        if (vetor_ptr) {
            vetor_ptr[raiz->musica_id] = raiz;
        }
        raiz->dir = remover_no_por_chave(raiz->dir, sucessor->total, sucessor->musica_id, vetor_ptr, removeu);
    }

    return balancear(raiz);
}

/* Libera recursivamente todos os nós de uma subárvore. */
static void liberar_nos(NoAVL* no) {
    if (!no) return;
    liberar_nos(no->esq);
    liberar_nos(no->dir);
    free(no);
}

/* Cria o ranking com vetor de ponteiros e estado zerado. */
RankingAVL* criar_ranking(int max_musicas) {
    if (max_musicas <= 0) return NULL;

    RankingAVL* r = malloc(sizeof(RankingAVL));
    if (!r) return NULL;

    r->vetor_ponteiros = calloc((size_t)(max_musicas + 1), sizeof(NoAVL*));
    if (!r->vetor_ponteiros) {
        free(r);
        return NULL;
    }

    r->raiz = NULL;
    r->max_musicas = max_musicas;
    r->total_musicas_ativas = 0;
    r->impulso_acumulado = 0;
    return r;
}

/* Libera os nós da árvore, o vetor de ponteiros e o ranking. */
void liberar_ranking(RankingAVL* r) {
    if (!r) return;
    liberar_nos(r->raiz);
    free(r->vetor_ponteiros);
    free(r);
}

/* Define o total real de uma música; remove-a se o total for <= 0.
   Aloca o novo nó antes de remover o antigo para não perder a música em caso de falha. */
bool definir_total_musica(RankingAVL* r, int musica_id, int novo_total_real) {
    if (!r || musica_id <= 0 || musica_id > r->max_musicas) {
        return false;
    }

    if (novo_total_real <= 0) {
        return remover_musica_ranking(r, musica_id);
    }

    long long tmp = (long long)novo_total_real - (long long)r->impulso_acumulado;
    if (tmp < INT_MIN || tmp > INT_MAX) return false;
    int novo_total_relativo = (int)tmp;

    /* Aloca o novo nó */
    NoAVL* novo = criar_no(musica_id, novo_total_relativo);
    if (!novo) {
        return false;
    }

    /* Remove o nó antigo, se existir; aborta se a remoção falhar */
    NoAVL* atual = r->vetor_ponteiros[musica_id];
    if (atual != NULL) {
        bool removeu = false;
        r->raiz = remover_no_por_chave(
            r->raiz,
            atual->total,
            atual->musica_id,
            r->vetor_ponteiros,
            &removeu
        );
        if (!removeu) {
            free(novo);
            return false;
        }
        r->vetor_ponteiros[musica_id] = NULL;
        r->total_musicas_ativas -= 1;
    }

    /* Insere o novo nó; libera em caso de falha */
    bool inseriu = false;
    r->raiz = inserir_no(r->raiz, novo, r->vetor_ponteiros, &inseriu);
    if (!inseriu) {
        free(novo);
        return false;
    }

    r->total_musicas_ativas += 1;
    return true;
}

/* Remove uma música do ranking; retorna true se o estado ficou coerente. */
bool remover_musica_ranking(RankingAVL* r, int musica_id) {
    if (!r || musica_id <= 0 || musica_id > r->max_musicas) {
        return false;
    }

    NoAVL* atual = r->vetor_ponteiros[musica_id];
    if (!atual) {
        return true;  /* nada a fazer: música fora do ranking, estado coerente */
    }

    bool removeu = false;
    r->raiz = remover_no_por_chave(
        r->raiz, atual->total, atual->musica_id,
        r->vetor_ponteiros, &removeu
    );
    r->vetor_ponteiros[musica_id] = NULL;

    if (!removeu) {
        /* Invariante quebrada: o vetor apontava para um nó que não está na árvore. */
        return false;
    }

    r->total_musicas_ativas -= 1;
    return true;
}

/* Soma x a todas as músicas do ranking em O(1) via impulso acumulado. */
void aplicar_impulso(RankingAVL* r, int x) {
    if (!r || r->raiz == NULL || x <= 0) return;
    r->impulso_acumulado += x;
}

/* Acesso O(1) ao nó de uma música via vetor de ponteiros. */
NoAVL* buscar_no_musica(RankingAVL* r, int musica_id) {
    if (!r || musica_id <= 0 || musica_id > r->max_musicas) return NULL;
    return r->vetor_ponteiros[musica_id];
}

/* Posição da música no ranking (1-based) ou -1 se ausente. */
int obter_posicao(RankingAVL* r, int musica_id) {
    if (!r || musica_id <= 0 || musica_id > r->max_musicas) return -1;

    NoAVL* alvo = r->vetor_ponteiros[musica_id];
    if (!alvo) return -1;

    int pos = 1;
    NoAVL* atual = r->raiz;

    while (atual != NULL) {
        int cmp = comparar_nos(alvo, atual);
        if (cmp < 0) {
            atual = atual->esq;
        } else if (cmp > 0) {
            pos += tamanho_no(atual->esq) + 1;
            atual = atual->dir;
        } else {
            pos += tamanho_no(atual->esq);
            return pos;
        }
    }

    return -1;
}

/* ID da música na k-ésima posição, ou -1 se k inválido. */
int obter_kesima(RankingAVL* r, int k) {
    if (!r || k <= 0 || k > tamanho_no(r->raiz)) return -1;

    NoAVL* atual = r->raiz;
    int restante = k;

    while (atual != NULL) {
        int tam_esq = tamanho_no(atual->esq);
        if (restante <= tam_esq) {
            atual = atual->esq;
        } else if (restante == tam_esq + 1) {
            return atual->musica_id;
        } else {
            restante -= (tam_esq + 1);
            atual = atual->dir;
        }
    }

    return -1;
}

/* Conta nós com total real >= limite, podando subárvores inteiras. */
static int contar_com_total_minimo(const NoAVL* no, int impulso, long long limite_minimo) {
    if (!no) return 0;

    long long total_real = (long long)no->total + (long long)impulso;
    if (total_real >= limite_minimo) {
        /* Árvore ordena do MAIOR (esquerda) para o MENOR (direita):
           este nó e toda a subárvore esquerda satisfazem o limite. */
        return 1 + tamanho_no(no->esq) + contar_com_total_minimo(no->dir, impulso, limite_minimo);
    } else {
        /* Este nó e toda a subárvore direita são menores: só a esquerda pode conter. */
        return contar_com_total_minimo(no->esq, impulso, limite_minimo);
    }
}

/* Conta músicas com total real no intervalo fechado [a, b]. */
int contar_faixa(RankingAVL* r, int a, int b) {
    if (!r || !r->raiz || a > b) return 0;

    int com_total_ge_a = contar_com_total_minimo(r->raiz, r->impulso_acumulado, (long long)a);
    int com_total_gt_b = contar_com_total_minimo(r->raiz, r->impulso_acumulado, (long long)b + 1LL);

    int qtd = com_total_ge_a - com_total_gt_b;
    return (qtd > 0) ? qtd : 0;
}