#ifndef USUARIO_H
#define USUARIO_H

#include <stdbool.h>

/**
 * Nó da lista encadeada do histórico individual de um usuário.
 * Armazena apenas músicas efetivamente ouvidas (representação esparsa).
 */
typedef struct NoHistorico NoHistorico;

struct NoHistorico {
    int musica_id;          /* Identificador da música (>= 1) */
    int quantidade;         /* Quantidade de vezes que o usuário ouviu a música */
    NoHistorico* prox;      /* Próximo item na lista de músicas do usuário */
};

/**
 * Gerencia o histórico esparso de todos os usuários por meio de um vetor
 * de ponteiros para listas encadeadas (índice 1..capacidade).
 */
typedef struct {
    NoHistorico** vetor_usuarios;
    int capacidade;
} GerenciadorUsuarios;

/* Cria a estrutura de históricos para até `capacidade` usuários. Retorna NULL em falha. */
GerenciadorUsuarios* criar_gerenciador_usuarios(int capacidade);

/* Registra +1 execução da música `m` para o usuário `u` (cria nó se ainda não existir). */
bool usuario_ouve_musica(GerenciadorUsuarios* g, int u, int m);

/* Retorna quantas vezes `u` ouviu `m` (0 se não houver registro). */
int quantas_vezes(GerenciadorUsuarios* g, int u, int m);

/* Retorna o ID da música mais ouvida por `u` (desempate pelo menor ID) ou -1 se vazio. */
int musica_favorita_usuario(GerenciadorUsuarios* g, int u);

/* Remove todas as ocorrências da música `m` das listas de todos os usuários. */
bool usuario_retirar_musica(GerenciadorUsuarios* g, int m);

/* Apaga o histórico de `u` e invoca `callback_desconta(m, qtd)` para cada música removida. */
void esquecer_usuario(GerenciadorUsuarios* g, int u, void (*callback_desconta)(int m, int qtd));

/* Libera toda a memória alocada pelo gerenciador de usuários. */
void liberar_gerenciador_usuarios(GerenciadorUsuarios* g);

#endif