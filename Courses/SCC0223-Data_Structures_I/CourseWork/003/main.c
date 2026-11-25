#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "avl.h"
#include "usuario.h"
#include <limits.h>

#define MAX_USUARIOS 100000
#define MAX_MUSICAS 100000

/* Ranking acessível ao callback de ESQUECE. */
static RankingAVL* g_ranking = NULL;

/* Sinaliza falha do ranking durante o callback de ESQUECE. */
static bool g_falha_ranking = false;

/* Desconta do ranking as execuções de uma música de um usuário esquecido. */
static void callback_descontar_musica(int m, int qtd) {
    if (g_falha_ranking) return; 

    if (!g_ranking || qtd <= 0 || m <= 0 || m > g_ranking->max_musicas) {
        return;
    }

    NoAVL* no = buscar_no_musica(g_ranking, m);
    if (!no) {
        return;
    }
    
    long long total_real_atual = (long long)no->total + (long long)g_ranking->impulso_acumulado;
    long long novo_total_ll = total_real_atual - (long long)qtd;

    if (novo_total_ll <= 0) {
        if (!remover_musica_ranking(g_ranking, m)) {
            g_falha_ranking = true;
        }
        return;
    }

    int novo_total_real = (novo_total_ll > (long long)INT_MAX) ? INT_MAX : (int)novo_total_ll;
    if (!definir_total_musica(g_ranking, m, novo_total_real)) {
        g_falha_ranking = true;
    }
}

/* Libera as duas estruturas e zera a referência global. */
static void limpar_tudo(GerenciadorUsuarios* usuarios, RankingAVL* ranking) {
    if (usuarios) {
        liberar_gerenciador_usuarios(usuarios);
    }
    if (ranking) {
        liberar_ranking(ranking);
    }
    g_ranking = NULL;
}

int main(void) {
    int status = EXIT_SUCCESS;

    GerenciadorUsuarios* usuarios = criar_gerenciador_usuarios(MAX_USUARIOS);
    RankingAVL* ranking = criar_ranking(MAX_MUSICAS);

    if (!usuarios || !ranking) {
        fprintf(stderr, "Erro: falha na alocacao inicial de memoria (malloc/calloc).\n");
        limpar_tudo(usuarios, ranking);
        return EXIT_FAILURE;
    }

    g_ranking = ranking;
    char comando[32];

    /* Loop principal: lê um comando e despacha. */
    while (scanf("%31s", comando) == 1) {
        if (strcmp(comando, "FIM") == 0) {
            break;

        } else if (strcmp(comando, "OUVE") == 0) {
            int u = 0, m = 0;
            if (scanf("%d %d", &u, &m) != 2) {
                fprintf(stderr, "Erro: argumentos invalidos para OUVE.\n");
                status = EXIT_FAILURE;
                break;
            }

            if (u <= 0 || u > MAX_USUARIOS || m <= 0 || m > MAX_MUSICAS) {
                fprintf(stderr, "Aviso: identificador fora dos limites em OUVE (%d, %d).\n", u, m);
                continue;
            }

            if (!usuario_ouve_musica(usuarios, u, m)) {
                fprintf(stderr, "Erro: falha ao registrar execucao em OUVE(u=%d, m=%d).\n", u, m);
                status = EXIT_FAILURE;
                break;
            }

            int qtd_usuario = quantas_vezes(usuarios, u, m);
            if (qtd_usuario <= 0) {
                fprintf(stderr, "Erro: falha ao registrar execucao no historico do usuario %d.\n", u);
                status = EXIT_FAILURE;
                break;
            }

            /* Calcula o novo total real da música (relativo + impulso + 1). */
            NoAVL* no = buscar_no_musica(ranking, m);
            long long total_real_ll = (no != NULL)
                ? ((long long)no->total + (long long)ranking->impulso_acumulado + 1LL)
                : 1LL;

            if (total_real_ll <= 0 || total_real_ll > 2147483647LL) {
                fprintf(stderr, "Erro: total fora do intervalo valido em OUVE.\n");
                status = EXIT_FAILURE;
                break;
            }

            if (!definir_total_musica(ranking, m, (int)total_real_ll)) {
                fprintf(stderr, "Erro: falha ao atualizar ranking para musica %d.\n", m);
                status = EXIT_FAILURE;
                break;
            }

        } else if (strcmp(comando, "QUANTAS") == 0) {
            int u = 0, m = 0;
            if (scanf("%d %d", &u, &m) != 2) {
                fprintf(stderr, "Erro: argumentos invalidos para QUANTAS.\n");
                status = EXIT_FAILURE;
                break;
            }

            printf("%d\n", quantas_vezes(usuarios, u, m));

        } else if (strcmp(comando, "POSICAO") == 0) {
            int m = 0;
            if (scanf("%d", &m) != 1) {
                fprintf(stderr, "Erro: argumento invalido para POSICAO.\n");
                status = EXIT_FAILURE;
                break;
            }

            int pos = obter_posicao(ranking, m);
            if (pos < 0) {
                printf("-\n");
            } else {
                printf("%d\n", pos);
            }

        } else if (strcmp(comando, "KESIMA") == 0) {
            int k = 0;
            if (scanf("%d", &k) != 1) {
                fprintf(stderr, "Erro: argumento invalido para KESIMA.\n");
                status = EXIT_FAILURE;
                break;
            }

            int musica = obter_kesima(ranking, k);
            if (musica < 0) {
                printf("-\n");
            } else {
                printf("%d\n", musica);
            }

        } else if (strcmp(comando, "FAVORITA") == 0) {
            int u = 0;
            if (scanf("%d", &u) != 1) {
                fprintf(stderr, "Erro: argumento invalido para FAVORITA.\n");
                status = EXIT_FAILURE;
                break;
            }

            int fav = musica_favorita_usuario(usuarios, u);
            if (fav < 0) {
                printf("-\n");
            } else {
                printf("%d\n", fav);
            }

        } else if (strcmp(comando, "ESQUECE") == 0) {
            int u = 0;
            if (scanf("%d", &u) != 1) {
                fprintf(stderr, "Erro: argumento invalido para ESQUECE.\n");
                status = EXIT_FAILURE;
                break;
            }

            /* Zera a flag antes do callback; o main checa após o retorno. */
            g_falha_ranking = false;
            esquecer_usuario(usuarios, u, callback_descontar_musica);
            if (g_falha_ranking) {
                fprintf(stderr, "Erro: falha ao atualizar ranking durante ESQUECE.\n");
                status = EXIT_FAILURE;
                break;
            }

        } else if (strcmp(comando, "IMPULSO") == 0) {
            int x = 0;
            if (scanf("%d", &x) != 1) {
                fprintf(stderr, "Erro: argumento invalido para IMPULSO.\n");
                status = EXIT_FAILURE;
                break;
            }

            aplicar_impulso(ranking, x);

        } else if (strcmp(comando, "RETIRA") == 0) {
            int m = 0;
            if (scanf("%d", &m) != 1) {
                fprintf(stderr, "Erro: argumento invalido para RETIRA.\n");
                status = EXIT_FAILURE;
                break;
            }

            /* Histórico primeiro, ranking depois: se o ranking falhar,
               o aborto é seguro porque nenhuma consulta subsequente rodará. */
            if (!usuario_retirar_musica(usuarios, m)) {
                fprintf(stderr, "Erro: falha ao remover musica %d do historico.\n", m);
                status = EXIT_FAILURE;
                break;
            }

            if (!remover_musica_ranking(ranking, m)) {
                fprintf(stderr, "Erro: inconsistencia ao remover musica %d do ranking.\n", m);
                status = EXIT_FAILURE;
                break;
            }

        } else if (strcmp(comando, "FAIXA") == 0) {
            int a = 0, b = 0;
            if (scanf("%d %d", &a, &b) != 2) {
                fprintf(stderr, "Erro: argumentos invalidos para FAIXA.\n");
                status = EXIT_FAILURE;
                break;
            }

            printf("%d\n", contar_faixa(ranking, a, b));

        } else {
            fprintf(stderr, "Aviso: comando desconhecido '%s'\n", comando);
        }
    }

    limpar_tudo(usuarios, ranking);
    return status;
}