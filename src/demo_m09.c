
#include <stdio.h>
#include "lse.h"
#include "musica.h"
#include "player.h"

/* Comparador para lse_buscar: carga (t_musica *) contra chave (int *). */
static int comparar_id(const void *carga, const void *chave) {
    int a = ((const t_musica *)carga)->id;
    int b = *(const int *)chave;
    return (a > b) - (a < b);
}

/* Busca a musica na biblioteca: o player so recebe a referencia. */
static t_musica *buscar(t_lse *biblioteca, int id) {
    return lse_buscar(biblioteca, &id, comparar_id);
}

static const char *titulo(const t_musica *m) {
    return m ? m->titulo : "(nenhuma)";
}

/* O player nao expoe as pilhas nem a fila (encapsulamento): mostramos
 * apenas o que a interface publica permite consultar. */
static void mostrar(const char *acao, int ok, const t_player *p) {
    printf("%-22s -> %-6s | atual: %-10s | proxima na fila: %s\n",
           acao, ok ? "ok" : "falhou",
           titulo(player_atual(p)), titulo(player_proxima(p)));
}

static void listar(void *carga) {
    const t_musica *m = carga;
    printf("  [%d] %s - %s (%ds)\n", m->id, m->titulo, m->artista, m->duracao);
}

int main(void) {
    /* 1. Biblioteca: LSE dona das musicas. */
    t_lse *biblioteca = lse_criar();
    if (biblioteca == NULL) return 1;
    lse_inserir_fim(biblioteca, musica_criar(1, "Musica A", "Artista 1", 180));
    lse_inserir_fim(biblioteca, musica_criar(2, "Musica B", "Artista 2", 200));
    lse_inserir_fim(biblioteca, musica_criar(3, "Musica C", "Artista 3", 220));

    puts("Biblioteca:");
    lse_percorrer(biblioteca, listar);
    puts("");

    t_musica *a = buscar(biblioteca, 1);
    t_musica *b = buscar(biblioteca, 2);
    t_musica *c = buscar(biblioteca, 3);
    if (a == NULL || b == NULL || c == NULL) {
        lse_destruir(biblioteca, musica_destruir);
        return 1;
    }

    /* 2. Player: recebe apenas referencias da biblioteca. */
    t_player *p = player_criar();
    if (p == NULL) {
        lse_destruir(biblioteca, musica_destruir);
        return 1;
    }

    /* 3. Sequencia da simulacao do enunciado (slide 7). */
    mostrar("Reproduzir A", player_reproduzir(p, a), p);
    int ok = player_enfileirar(p, b) && player_enfileirar(p, c);
    mostrar("Enfileirar B, C", ok, p);
    mostrar("Proximo", player_proximo(p), p);
    mostrar("Anterior", player_anterior(p), p);
    mostrar("Proximo", player_proximo(p), p);
    mostrar("Avancar (deve falhar)", player_avancar(p), p);

    /* 4. Destruicao: o player libera so as suas estruturas;
     *    a biblioteca, dona das musicas, libera as musicas. */
    player_destruir(p);
    printf("\nApos destruir o player, a biblioteca continua com %d musicas.\n",
           lse_tamanho(biblioteca));
    lse_destruir(biblioteca, musica_destruir);
    return 0;
}
