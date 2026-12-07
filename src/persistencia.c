
#include "persistencia.h"
#include "musica.h"
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TAM_LINHA 256   /* comporta qualquer registro valido (enunciado) */
static FILE *ctx_arquivo;
static int ctx_erro;

/* Titulo/artista validos: 1 a 79 bytes, sem ';', CR ou LF. */
static int texto_valido(const char *s) {
    size_t n = strlen(s);
    if (n < 1 || n > 79) return 0;
    for (size_t i = 0; i < n; i++) {
        if (s[i] == ';' || s[i] == '\r' || s[i] == '\n') return 0;
    }
    return 1;
}

/* Callback do 1o percurso: so verifica, nao escreve nada. */
static void validar(void *carga) {
    const t_musica *m = carga;
    if (m == NULL || m->duracao < 0 ||
        !texto_valido(m->titulo) || !texto_valido(m->artista)) {
        ctx_erro = 1;
    }
}

/* Callback do 2o percurso: escreve uma linha por musica. */
static void escrever(void *carga) {
    const t_musica *m = carga;
    if (ctx_erro) return;   /* ja houve erro: nao tenta mais escrever */
    if (fprintf(ctx_arquivo, "%d;%s;%s;%d\n",
                m->id, m->titulo, m->artista, m->duracao) < 0) {
        ctx_erro = 1;
    }
}


int biblioteca_salvar(const t_lse *biblioteca, const char *caminho) {
    if (biblioteca == NULL || caminho == NULL || caminho[0] == '\0') return 0;

    ctx_erro = 0;
    lse_percorrer(biblioteca, validar);
    if (ctx_erro) return 0;

    /* 2. Abrir e escrever cada musica, na ordem da lista. */
    ctx_arquivo = fopen(caminho, "w");
    if (ctx_arquivo == NULL) return 0;
    ctx_erro = 0;
    lse_percorrer(biblioteca, escrever);

    /* 3. Conferir erro de escrita e de fechamento (fclose grava o buffer). */
    if (ferror(ctx_arquivo)) ctx_erro = 1;
    if (fclose(ctx_arquivo) != 0) ctx_erro = 1;
    ctx_arquivo = NULL;

    return !ctx_erro;
}

static int ler_int(const char *s, int *saida) {
    const char *p = s;
    if (*p == '+' || *p == '-') p++;
    if (*p == '\0') return 0;                       /* vazio ou so o sinal */
    for (; *p != '\0'; p++) {
        if (*p < '0' || *p > '9') return 0;         /* "1x", " 1", "x" */
    }

    errno = 0;
    char *fim;
    long v = strtol(s, &fim, 10);
    if (errno == ERANGE || *fim != '\0' || v < INT_MIN || v > INT_MAX) return 0;

    *saida = (int)v;
    return 1;
}

static int ler_linha(FILE *f, char *buf) {
    size_t n = 0;
    int c;

    while ((c = fgetc(f)) != EOF && c != '\n') {
        if (c == '\0') return -1;                   /* NUL embutido */
        if (n >= TAM_LINHA - 1) return -1;          /* linha longa demais */
        buf[n++] = (char)c;
    }

    if (c == EOF) {
        if (ferror(f)) return -1;                   /* erro de leitura */
        if (n == 0) return 0;                       /* fim normal do arquivo */
        /* senao: ultima linha sem '\n', aceita normalmente */
    }

    if (n > 0 && buf[n - 1] == '\r') n--;           /* aceita CRLF */
    buf[n] = '\0';
    return 1;
}

static t_musica *interpretar(char *linha) {
    char *campo[4];
    int k = 0;

    campo[k++] = linha;
    for (char *p = linha; *p != '\0'; p++) {
        if (*p == ';') {
            if (k == 4) return NULL;                /* campo extra */
            *p = '\0';                              /* termina o campo atual */
            campo[k++] = p + 1;                     /* proximo campo comeca aqui */
        }
    }
    if (k != 4) return NULL;                        /* campo ausente / linha vazia */

    int id, duracao;
    if (!ler_int(campo[0], &id)) return NULL;
    if (!ler_int(campo[3], &duracao) || duracao < 0) return NULL;
    if (!texto_valido(campo[1]) || !texto_valido(campo[2])) return NULL;

    return musica_criar(id, campo[1], campo[2], duracao);
}

t_lse *biblioteca_carregar(const char *caminho) {
    if (caminho == NULL || caminho[0] == '\0') return NULL;

    FILE *f = fopen(caminho, "r");
    if (f == NULL) return NULL;                     /* arquivo inexistente */

    t_lse *lista = lse_criar();
    if (lista == NULL) {
        fclose(f);
        return NULL;
    }

    char linha[TAM_LINHA];
    int r;
    while ((r = ler_linha(f, linha)) == 1) {
        t_musica *m = interpretar(linha);
        if (m == NULL) break;                       /* registro invalido (r continua 1) */
        if (!lse_inserir_fim(lista, m)) {           /* inserir no fim preserva a ordem */
            musica_destruir(m);                     /* musica nao inserida: liberar */
            r = -1;
            break;
        }
    }

    /* So e sucesso se a leitura chegou ao fim normalmente (r == 0). */
    int ok = (r == 0) && !ferror(f);
    if (fclose(f) != 0) ok = 0;

    if (!ok) {
        lse_destruir(lista, musica_destruir);       /* descarta a lista parcial */
        return NULL;
    }
    return lista;
}