
#include "miniplayer.h"
#include "lse.h"
#include "musica.h"
#include "player.h"
#include "persistencia.h"
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ARQUIVO_PADRAO "data/biblioteca.txt"
#define TAM_ENTRADA 128

void miniplayer_exibir_apresentacao(void) {
    puts("MiniPlayer — projeto progressivo ICC002");
    puts("M01: implemente musica_criar e musica_destruir.");
}


typedef struct {
    t_lse *biblioteca;
    t_player *player;
} t_sessao;


static int ler_linha(const char *rotulo, char *buf, size_t tam) {
    printf("%s", rotulo);
    fflush(stdout);
    if (fgets(buf, (int)tam, stdin) == NULL) return -1;

    size_t n = strlen(buf);
    if (n > 0 && buf[n - 1] == '\n') {
        buf[--n] = '\0';
    } else if (!feof(stdin)) {
        int c;                                   
        while ((c = getchar()) != '\n' && c != EOF) {}
        return 0;
    }
    if (n > 0 && buf[n - 1] == '\r') buf[--n] = '\0';
    return 1;
}

static int ler_int(const char *rotulo, int *saida) {
    char buf[TAM_ENTRADA];
    int r = ler_linha(rotulo, buf, sizeof buf);
    if (r != 1) return r;

    const char *p = buf;
    if (*p == '+' || *p == '-') p++;
    if (*p == '\0') return 0;
    for (; *p; p++) if (*p < '0' || *p > '9') return 0;

    errno = 0;
    char *fim;
    long v = strtol(buf, &fim, 10);
    if (errno == ERANGE || *fim != '\0' || v < INT_MIN || v > INT_MAX) return 0;
    *saida = (int)v;
    return 1;
}

/* Texto valido para o formato M10: 1 a 79 bytes, sem ';'. */
static int ler_texto(const char *rotulo, char *buf, size_t tam) {
    int r = ler_linha(rotulo, buf, tam);
    if (r != 1) return r;
    size_t n = strlen(buf);
    if (n < 1 || n > 79 || strchr(buf, ';') != NULL) return 0;
    return 1;
}


static int ctx_pos;
static int ctx_alvo;
static int ctx_id;
static int ctx_achados;
static t_musica *ctx_musica;

static void imprimir(const t_musica *m, int pos) {
    printf("  %2d) [id %d] %s - %s (%ds)\n", pos, m->id, m->titulo, m->artista, m->duracao);
}

static void cb_listar(void *carga) {
    imprimir(carga, ++ctx_pos);
}

static void cb_por_posicao(void *carga) {
    if (++ctx_pos == ctx_alvo) ctx_musica = carga;
}

static void cb_por_id(void *carga) {
    const t_musica *m = carga;
    ++ctx_pos;
    if (m->id == ctx_id) {
        imprimir(m, ctx_pos);
        ctx_achados++;
    }
}

static void listar(const t_sessao *s) {
    if (lse_tamanho(s->biblioteca) == 0) {
        puts("Biblioteca vazia.");
        return;
    }
    printf("Biblioteca (%d musicas):\n", lse_tamanho(s->biblioteca));
    ctx_pos = 0;
    lse_percorrer(s->biblioteca, cb_listar);
}

static t_musica *musica_na_posicao(const t_sessao *s, int pos) {
    ctx_pos = 0;
    ctx_alvo = pos;
    ctx_musica = NULL;
    lse_percorrer(s->biblioteca, cb_por_posicao);
    return ctx_musica;
}

static t_musica *escolher_musica(const t_sessao *s, int *fim_entrada) {
    if (lse_tamanho(s->biblioteca) == 0) {
        puts("Biblioteca vazia: cadastre ou carregue musicas antes.");
        return NULL;
    }
    listar(s);
    int pos;
    int r = ler_int("Posicao na biblioteca: ", &pos);
    if (r == -1) { *fim_entrada = 1; return NULL; }
    t_musica *m = (r == 1) ? musica_na_posicao(s, pos) : NULL;
    if (m == NULL) puts("Posicao invalida.");
    return m;
}

static const char *titulo(const t_musica *m) {
    return m ? m->titulo : "(nenhuma)";
}

static void mostrar_estado(const t_sessao *s) {
    printf("Atual: %s | Proxima na fila: %s\n",
           titulo(player_atual(s->player)), titulo(player_proxima(s->player)));
}

/* ===================================================================
 * Operacoes do menu
 * ================================================================= */
static void cadastrar(t_sessao *s, int *fim_entrada) {
    int id, duracao, r;
    char tit[TAM_ENTRADA], art[TAM_ENTRADA];

    if ((r = ler_int("Id: ", &id)) != 1) goto invalido;
    if ((r = ler_texto("Titulo (1 a 79 caracteres, sem ';'): ", tit, sizeof tit)) != 1) goto invalido;
    if ((r = ler_texto("Artista (1 a 79 caracteres, sem ';'): ", art, sizeof art)) != 1) goto invalido;
    if ((r = ler_int("Duracao em segundos: ", &duracao)) != 1 || duracao < 0) {
        if (r == 1) r = 0;
        goto invalido;
    }

    t_musica *m = musica_criar(id, tit, art, duracao);
    if (m == NULL || !lse_inserir_fim(s->biblioteca, m)) {
        musica_destruir(m);
        puts("Falha de memoria: musica nao cadastrada.");
        return;
    }
    printf("Cadastrada na posicao %d.\n", lse_tamanho(s->biblioteca));
    return;

invalido:
    if (r == -1) *fim_entrada = 1;
    else puts("Entrada invalida: cadastro cancelado.");
}

static void localizar(const t_sessao *s, int *fim_entrada) {
    int r = ler_int("Id procurado: ", &ctx_id);
    if (r == -1) { *fim_entrada = 1; return; }
    if (r == 0) { puts("Id invalido."); return; }
    ctx_pos = 0;
    ctx_achados = 0;
    lse_percorrer(s->biblioteca, cb_por_id);
    if (ctx_achados == 0) puts("Nenhuma musica com esse id.");
    else if (ctx_achados > 1) puts("Id duplicado: use a POSICAO para escolher a musica.");
}

static void reproduzir(t_sessao *s, int *fim_entrada) {
    t_musica *m = escolher_musica(s, fim_entrada);
    if (m == NULL) return;
    puts(player_reproduzir(s->player, m) ? "Reproduzindo." : "Falha ao reproduzir.");
    mostrar_estado(s);
}

static void enfileirar(t_sessao *s, int *fim_entrada) {
    t_musica *m = escolher_musica(s, fim_entrada);
    if (m == NULL) return;
    puts(player_enfileirar(s->player, m) ? "Enfileirada." : "Falha ao enfileirar.");
    mostrar_estado(s);
}

static void navegar(t_sessao *s, int (*acao)(t_player *), const char *falha) {
    if (!acao(s->player)) puts(falha);
    mostrar_estado(s);
}

static void salvar(const t_sessao *s) {
    if (biblioteca_salvar(s->biblioteca, ARQUIVO_PADRAO))
        printf("Biblioteca salva em %s.\n", ARQUIVO_PADRAO);
    else
        printf("ERRO: nao foi possivel salvar em %s.\n", ARQUIVO_PADRAO);
}

static void carregar(t_sessao *s, int *fim_entrada) {
    char caminho[TAM_ENTRADA];
    int r = ler_linha("Arquivo (Enter = " ARQUIVO_PADRAO "): ", caminho, sizeof caminho);
    if (r == -1) { *fim_entrada = 1; return; }
    if (r == 0) { puts("Caminho invalido."); return; }
    if (caminho[0] == '\0') strcpy(caminho, ARQUIVO_PADRAO);

    t_lse *nova = biblioteca_carregar(caminho);
    t_player *novo = (nova != NULL) ? player_criar() : NULL;
    if (nova == NULL || novo == NULL) {
        lse_destruir(nova, musica_destruir);
        printf("ERRO: nao foi possivel carregar %s. Sessao atual preservada.\n", caminho);
        return;
    }

    player_destruir(s->player);                  /* player antes da biblioteca */
    lse_destruir(s->biblioteca, musica_destruir);
    s->biblioteca = nova;
    s->player = novo;
    printf("Carregadas %d musicas de %s. Player reiniciado (fila e historico vazios).\n",
           lse_tamanho(s->biblioteca), caminho);
}

static void exibir_menu(void) {
    puts("\n===== MiniPlayer =====");
    puts(" 1) Cadastrar musica      2) Listar biblioteca     3) Localizar por id");
    puts(" 4) Reproduzir            5) Enfileirar            6) Estado (atual/proxima)");
    puts(" 7) Proximo (fila)        8) Anterior              9) Avancar");
    puts("10) Salvar biblioteca    11) Carregar biblioteca   0) Sair (salva antes)");
}


int miniplayer_executar(void) {
    t_sessao s;
    s.biblioteca = lse_criar();
    s.player = player_criar();
    if (s.biblioteca == NULL || s.player == NULL) {
        player_destruir(s.player);
        lse_destruir(s.biblioteca, musica_destruir);
        puts("Falha de memoria ao iniciar.");
        return 1;
    }

    
    int salvar_ao_sair = 1;
    FILE *teste = fopen(ARQUIVO_PADRAO, "r");
    if (teste != NULL) {
        fclose(teste);
        t_lse *anterior = biblioteca_carregar(ARQUIVO_PADRAO);
        if (anterior != NULL) {
            lse_destruir(s.biblioteca, musica_destruir);
            s.biblioteca = anterior;
            printf("Biblioteca recuperada de %s (%d musicas).\n",
                   ARQUIVO_PADRAO, lse_tamanho(s.biblioteca));
        } else {
            printf("AVISO: %s invalido; iniciando com biblioteca vazia.\n"
                   "O arquivo so sera sobrescrito se voce salvar (opcao 10).\n",
                   ARQUIVO_PADRAO);
            salvar_ao_sair = 0;
        }
    }

    int fim = 0;
    while (!fim) {
        exibir_menu();
        int op;
        int r = ler_int("Opcao: ", &op);
        if (r == -1) break;                       /* fim da entrada: sai salvando */
        if (r == 0) { puts("Opcao invalida."); continue; }

        switch (op) {
            case 1:  cadastrar(&s, &fim); break;
            case 2:  listar(&s); break;
            case 3:  localizar(&s, &fim); break;
            case 4:  reproduzir(&s, &fim); break;
            case 5:  enfileirar(&s, &fim); break;
            case 6:  mostrar_estado(&s); break;
            case 7:  navegar(&s, player_proximo, "Fila vazia: nada para tocar."); break;
            case 8:  navegar(&s, player_anterior, "Historico vazio."); break;
            case 9:  navegar(&s, player_avancar, "Nada para avancar."); break;
            case 10: salvar(&s); salvar_ao_sair = 1; break;
            case 11: carregar(&s, &fim); break;
            case 0:  fim = 1; break;
            default: puts("Opcao invalida.");
        }
    }

    if (salvar_ao_sair) salvar(&s);               /* ao sair, salva e trata erro */
    player_destruir(s.player);                    /* player antes da biblioteca */
    lse_destruir(s.biblioteca, musica_destruir);
    puts("Ate logo!");
    return 0;
}