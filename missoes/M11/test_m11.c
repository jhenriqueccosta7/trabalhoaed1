#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "musica.h"
#include "lse.h"
#include "player.h"
#include "persistencia.h"
#ifdef NDEBUG
#error Testes exigem asserts ativos
#endif
static const t_musica dados[]={{1,"A","Artista A",10},{2,"B","Artista B",20},{3,"C","Artista C",30}};
static int pos;
static void conferir(void *v){
    const t_musica *m=v; assert(m && pos<3);
    assert(m->id==dados[pos].id && m->duracao==dados[pos].duracao);
    assert(strcmp(m->titulo,dados[pos].titulo)==0);
    assert(strcmp(m->artista,dados[pos].artista)==0); ++pos;
}

static void teste_proprio_sessao_preservada(void) {
    const char *arq = "build/m11_proprio.txt";
    t_lse *bib = lse_criar(); assert(bib);
    t_musica *a = musica_criar(7, "Dup 1", "X", 1);
    t_musica *b = musica_criar(7, "Dup 2", "Y", 2);       /* mesmo id: duplicata */
    assert(a && b && lse_inserir_fim(bib, a) && lse_inserir_fim(bib, b));

    t_player *p = player_criar(); assert(p);
    assert(player_reproduzir(p, a) && player_enfileirar(p, b));

    /* Arquivo invalido: a carga falha e nada da sessao atual muda. */
    FILE *f = fopen(arq, "w"); assert(f);
    assert(fputs("1;A;B;1\nlinha invalida\n", f) >= 0); assert(fclose(f) == 0);
    t_lse *nova = biblioteca_carregar(arq);
    assert(nova == NULL);
    assert(lse_tamanho(bib) == 2 && lse_primeiro(bib) == a);
    assert(player_atual(p) == a && player_proxima(p) == b);

    /* Duplicatas: salvar e carregar mantem as duas, na mesma ordem. */
    assert(biblioteca_salvar(bib, arq));
    nova = biblioteca_carregar(arq); assert(nova && lse_tamanho(nova) == 2);
    t_musica *r1 = lse_remover_inicio(nova);
    t_musica *r2 = lse_remover_inicio(nova);
    assert(r1->id == 7 && strcmp(r1->titulo, "Dup 1") == 0);
    assert(r2->id == 7 && strcmp(r2->titulo, "Dup 2") == 0);
    musica_destruir(r1); musica_destruir(r2);
    lse_destruir(nova, musica_destruir);

    player_destruir(p);                                   /* player antes da biblioteca */
    lse_destruir(bib, musica_destruir);
    assert(remove(arq) == 0);
}

int main(void){
    const char *arq="build/m11_integracao.txt";
    t_lse *l=lse_criar(); assert(l);
    t_musica *m[3];
    for(int i=0;i<3;i++){
        m[i]=musica_criar(dados[i].id,dados[i].titulo,dados[i].artista,dados[i].duracao);
        assert(m[i] && lse_inserir_fim(l,m[i]));
    }
    t_player *p=player_criar(); assert(p && !player_atual(p));
    assert(player_reproduzir(p,m[0]));
    assert(player_enfileirar(p,m[1]) && player_enfileirar(p,m[2]));
    assert(player_proxima(p)==m[1]);
    assert(player_proximo(p) && player_atual(p)==m[1]);
    assert(player_anterior(p) && player_atual(p)==m[0]);
    assert(player_proxima(p)==m[2]);
    assert(player_avancar(p) && player_atual(p)==m[1]);
    assert(player_anterior(p) && player_atual(p)==m[0]);
    assert(player_proximo(p) && player_atual(p)==m[2]);
    assert(!player_avancar(p) && !player_proximo(p));
    assert(!player_proxima(p) && player_atual(p)==m[2]);
    assert(biblioteca_salvar(l,arq));
    player_destruir(p); pos=0; lse_percorrer(l,conferir); assert(pos==3);
    lse_destruir(l,musica_destruir);
    l=biblioteca_carregar(arq); assert(l && lse_tamanho(l)==3);
    pos=0; lse_percorrer(l,conferir); assert(pos==3);
    p=player_criar(); assert(p && !player_atual(p) && !player_proxima(p));
    assert(!player_anterior(p) && !player_avancar(p));
    assert(player_reproduzir(p,lse_primeiro(l)));
    player_destruir(p); lse_destruir(l,musica_destruir);
    assert(remove(arq)==0); 
    teste_proprio_sessao_preservada();
    puts("M11: integracao aprovada"); return 0;
}
