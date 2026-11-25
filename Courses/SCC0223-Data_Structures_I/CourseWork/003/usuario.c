#include "usuario.h"
#include <stdlib.h>
#include <limits.h>

/* Aloca o gerenciador e o vetor de cabeças de lista (índice 1..capacidade). */
GerenciadorUsuarios* criar_gerenciador_usuarios(int capacidade) {
    if (capacidade <= 0) return NULL;

    GerenciadorUsuarios* g = malloc(sizeof(GerenciadorUsuarios));
    if (!g) return NULL;

    g->capacidade = capacidade;
    g->vetor_usuarios = calloc((size_t)(capacidade + 1), sizeof(NoHistorico*));
    if (!g->vetor_usuarios) {
        free(g);
        return NULL;
    }
    return g;
}

/* Registra uma execução de m por u; insere no início se ainda não existir. */
bool usuario_ouve_musica(GerenciadorUsuarios* g, int u, int m) {
    if (!g || u <= 0 || u > g->capacidade) return false;

    NoHistorico* atual = g->vetor_usuarios[u];
    while (atual != NULL) {
        if (atual->musica_id == m) {
            if (atual->quantidade == INT_MAX) return false;  /* defensivo */
            atual->quantidade += 1;
            return true;
        }
        atual = atual->prox;
    }

    NoHistorico* novo = malloc(sizeof(NoHistorico));
    if (!novo) return false;
    novo->musica_id = m;
    novo->quantidade = 1;
    novo->prox = g->vetor_usuarios[u];
    g->vetor_usuarios[u] = novo;
    return true;
}

/* Retorna a contagem de m no histórico de u, ou 0 se ausente. */
int quantas_vezes(GerenciadorUsuarios* g, int u, int m) {
    if (!g || u <= 0 || u > g->capacidade) return 0;

    NoHistorico* atual = g->vetor_usuarios[u];
    while (atual != NULL) {
        if (atual->musica_id == m) {
            return atual->quantidade;
        }
        atual = atual->prox;
    }
    return 0;
}

/* Retorna a música mais ouvida por u; empate desempata pelo menor id. */
int musica_favorita_usuario(GerenciadorUsuarios* g, int u) {
    if (!g || u <= 0 || u > g->capacidade) return -1;

    NoHistorico* atual = g->vetor_usuarios[u];
    int melhor_id = -1;
    int maior_qtd = 0;

    while (atual != NULL) {
        if (atual->quantidade > maior_qtd ||
            (atual->quantidade == maior_qtd && atual->musica_id < melhor_id)) {
            maior_qtd = atual->quantidade;
            melhor_id = atual->musica_id;
        }
        atual = atual->prox;
    }

    return melhor_id; 
}

/* Remove m do histórico de todos os usuários. */
bool usuario_retirar_musica(GerenciadorUsuarios* g, int m) {
    if (!g) return false;
    if (m <= 0) return true;   /* nada a fazer */

    for (int u = 1; u <= g->capacidade; u++) {
        NoHistorico* ant = NULL;
        NoHistorico* atual = g->vetor_usuarios[u];

        while (atual != NULL) {
            if (atual->musica_id == m) {
                NoHistorico* prox = atual->prox;
                if (ant == NULL) {
                    g->vetor_usuarios[u] = prox;
                } else {
                    ant->prox = prox;
                }
                free(atual);
                atual = prox;
            } else {
                ant = atual;
                atual = atual->prox;
            }
        }
    }
    return true;
}

/* Apaga o histórico de u, chamando o callback antes de liberar cada nó. */
void esquecer_usuario(GerenciadorUsuarios* g, int u, void (*callback_desconta)(int m, int qtd)) {
    if (!g || u <= 0 || u > g->capacidade) return;

    NoHistorico* atual = g->vetor_usuarios[u];
    while (atual != NULL) {
        NoHistorico* prox = atual->prox;
        if (callback_desconta) {
            callback_desconta(atual->musica_id, atual->quantidade);
        }
        free(atual);
        atual = prox;
    }
    g->vetor_usuarios[u] = NULL;
}

/* Libera todas as listas, o vetor de cabeças e o gerenciador. */
void liberar_gerenciador_usuarios(GerenciadorUsuarios* g) {
    if (!g) return;

    for (int u = 1; u <= g->capacidade; u++) {
        NoHistorico* atual = g->vetor_usuarios[u];
        while (atual != NULL) {
            NoHistorico* prox = atual->prox;
            free(atual);
            atual = prox;
        }
    }
    free(g->vetor_usuarios);
    free(g);
}