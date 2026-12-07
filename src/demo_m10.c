#include <stdio.h>
#include <string.h>
#include "lse.h"
#include "musica.h"
#include "player.h"
#include "persistencia.h"

#define ARQUIVO "data/biblioteca.txt"

static void listar(void *carga) {
    const t_musica *m = carga;
    printf("  [%d] %s - %s (%ds)\n", m->id, m->titulo, m->artista, m->duracao);
}

static void mostrar_biblioteca(const char *rotulo, const t_lse *b) {
    printf("%s (%d musicas):\n", rotulo, lse_tamanho(b));
    lse_percorrer(b, listar);
}

/* Ao sair: salva a biblioteca e destroi o player ANTES da biblioteca,
 * porque o player so guarda referencias para musicas da biblioteca. */
static int encerrar(t_player *player, t_lse *biblioteca) {
    int ok = biblioteca_salvar(biblioteca, ARQUIVO);
    printf(ok ? "\nBiblioteca salva em %s.\n" : "\nERRO ao salvar em %s.\n", ARQUIVO);
    player_destruir(player);
    lse_destruir(biblioteca, musica_destruir);
    return ok ? 0 : 1;
}

/* 1a execucao: cria a biblioteca em memoria e salva no arquivo. */
static int executar_salvar(void) {
    t_lse *biblioteca = lse_criar();
    t_player *player = player_criar();
    if (biblioteca == NULL || player == NULL) {
        player_destruir(player);
        lse_destruir(biblioteca, musica_destruir);
        return 1;
    }

    lse_inserir_fim(biblioteca, musica_criar(1, "Aquarela", "Toquinho", 240));
    lse_inserir_fim(biblioteca, musica_criar(2, "Asa Branca", "Luiz Gonzaga", 180));
    lse_inserir_fim(biblioteca, musica_criar(3, "Construcao", "Chico Buarque", 384));

    mostrar_biblioteca("Biblioteca criada nesta execucao", biblioteca);
    player_reproduzir(player, lse_primeiro(biblioteca));
    printf("Tocando: %s (a musica atual NAO e salva)\n",
           player_atual(player)->titulo);

    return encerrar(player, biblioteca);
}

/* 2a execucao: comeca com uma sessao vazia e troca pela biblioteca do arquivo,
 * seguindo a ordem segura de troca do enunciado. */
static int executar_carregar(void) {
    /* Sessao atual (antes da carga): biblioteca vazia e player vazio. */
    t_lse *biblioteca = lse_criar();
    t_player *player = player_criar();
    if (biblioteca == NULL || player == NULL) {
        player_destruir(player);
        lse_destruir(biblioteca, musica_destruir);
        return 1;
    }

    /* 1. Carregar a NOVA biblioteca sem tocar na atual. */
    t_lse *nova = biblioteca_carregar(ARQUIVO);
    /* 2. Preparar o novo player antes de descartar o antigo. */
    t_player *novo_player = (nova != NULL) ? player_criar() : NULL;

    if (nova == NULL || novo_player == NULL) {
        /* Falhou: mantem a sessao anterior intacta. */
        printf("Nao foi possivel carregar %s (rode antes: ./build/demo_m10 salvar).\n", ARQUIVO);
        printf("A sessao anterior foi preservada.\n");
        lse_destruir(nova, musica_destruir);
        player_destruir(player);
        lse_destruir(biblioteca, musica_destruir);
        return 1;
    }

    /* 3. Troca: player antigo antes da biblioteca antiga. */
    player_destruir(player);
    lse_destruir(biblioteca, musica_destruir);
    biblioteca = nova;
    player = novo_player;

    mostrar_biblioteca("Biblioteca recuperada do arquivo", biblioteca);
    printf("Musica atual apos carregar: %s (sessao nova, nada tocando)\n",
           player_atual(player) ? player_atual(player)->titulo : "(nenhuma)");

    player_reproduzir(player, lse_primeiro(biblioteca));
    printf("Tocando: %s\n", player_atual(player)->titulo);

    return encerrar(player, biblioteca);
}

int main(int argc, char *argv[]) {
    if (argc == 2 && strcmp(argv[1], "salvar") == 0) return executar_salvar();
    if (argc == 2 && strcmp(argv[1], "carregar") == 0) return executar_carregar();
    printf("Uso: %s salvar | carregar\n", argv[0]);
    return 1;
}