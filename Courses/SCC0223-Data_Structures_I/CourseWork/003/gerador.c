#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <stdbool.h>

/* Rajadas suportadas pelo gerador (seção 7 do enunciado). */
typedef enum {
    BURST_POSICAO,
    BURST_KESIMA,
    BURST_FAVORITA,
    BURST_IMPULSO,
    BURST_RETIRA,
    BURST_INVALIDO
} Burst;

/* Converte o nome da rajada em um código; retorna BURST_INVALIDO se desconhecida. */
static Burst parse_burst(const char* s) {
    if (strcmp(s, "POSICAO")  == 0) return BURST_POSICAO;
    if (strcmp(s, "KESIMA")   == 0) return BURST_KESIMA;
    if (strcmp(s, "FAVORITA") == 0) return BURST_FAVORITA;
    if (strcmp(s, "IMPULSO")  == 0) return BURST_IMPULSO;
    if (strcmp(s, "RETIRA")   == 0) return BURST_RETIRA;
    return BURST_INVALIDO;
}

/* Converte a string em inteiro no intervalo [1, 100000] com validação completa. */
static bool parse_n(const char* s, int* out) {
    errno = 0;
    char* end = NULL;
    long v = strtol(s, &end, 10);

    if (errno == ERANGE)        return false;  /* overflow */
    if (end == s)               return false;  /* nada convertido */
    if (*end != '\0')           return false;  /* lixo após o número */
    if (v < 1 || v > 100000)    return false;  /* fora do domínio */

    *out = (int)v;
    return true;
}

/* Sorteia um inteiro uniforme em [min, max]. */
static int sortear(int min, int max) {
    long range = (long)max - (long)min + 1;          /* tamanho do intervalo */
    long limite = RAND_MAX - (RAND_MAX % range);      /* maior múltiplo de range <= RAND_MAX+1 */
    long r;
    do {
        r = rand();
    } while (r >= limite);
    return (int)(min + r % range);
}

int main(int argc, char* argv[]) {
    if (argc != 3) {
        fprintf(stderr,
                "Uso: %s <POSICAO|KESIMA|FAVORITA|IMPULSO|RETIRA> <n>\n",
                argv[0]);
        return EXIT_FAILURE;
    }

    /* Valida a rajada antes de produzir qualquer saída. */
    Burst rajada = parse_burst(argv[1]);
    if (rajada == BURST_INVALIDO) {
        fprintf(stderr, "Erro: rajada desconhecida '%s'.\n", argv[1]);
        return EXIT_FAILURE;
    }

    /* Valida n antes de produzir qualquer saída. */
    int n = 0;
    if (!parse_n(argv[2], &n)) {
        fprintf(stderr, "Erro: n deve ser um inteiro entre 1 e 100000.\n");
        return EXIT_FAILURE;
    }

    /* Semente fixa: entradas reproduzíveis entre execuções. */
    srand(42);

    /* Fase 1: n comandos OUVE, iguais para todas as rajadas. */
    for (int i = 0; i < n; i++) {
        int u = sortear(1, n);
        int m = sortear(1, n);
        printf("OUVE %d %d\n", u, m);
    }

    /* Fase 2: n comandos da rajada escolhida. */
    switch (rajada) {
        case BURST_POSICAO:
            for (int i = 0; i < n; i++) printf("POSICAO %d\n", sortear(1, n));
            break;

        case BURST_KESIMA:
            for (int i = 0; i < n; i++) printf("KESIMA %d\n", sortear(1, n));
            break;

        case BURST_FAVORITA:
            for (int i = 0; i < n; i++) printf("FAVORITA %d\n", sortear(1, n));
            break;

        case BURST_IMPULSO:
            /* Alterna IMPULSO (x em [1,1000]) e KESIMA, começando por IMPULSO. */
            for (int i = 0; i < n; i++) {
                if (i % 2 == 0) printf("IMPULSO %d\n", sortear(1, 1000));
                else            printf("KESIMA %d\n", sortear(1, n));
            }
            break;

        case BURST_RETIRA:
            /* Alterna RETIRA e FAVORITA, começando por RETIRA. */
            for (int i = 0; i < n; i++) {
                if (i % 2 == 0) printf("RETIRA %d\n", sortear(1, n));
                else            printf("FAVORITA %d\n", sortear(1, n));
            }
            break;

        case BURST_INVALIDO:
            /* Inalcançável: tratado antes da fase 1. */
            break;
    }

    printf("FIM\n");
    return EXIT_SUCCESS;
}