#include "pilha.h"
#include "lse.h"
#include <stddef.h>
#include <stdlib.h>
#include <stdbool.h>

struct pilha { 
    t_lse *lista;
    int altura;
};

static bool pilha_vazia(const t_pilha *p) {
    return (p->altura==0);
}

/* M06: implementar apenas delegando para lse_*. */
t_pilha *pilha_criar(void) { 
    t_pilha *nova = malloc(sizeof(t_pilha));
    if (nova == NULL) return NULL;

    nova->lista = lse_criar();
    if (nova->lista == NULL) {
        free(nova);
        return NULL;
    }

    nova->altura = 0;

    return nova;

}
int pilha_empilhar(t_pilha *p, void *c) {
     if (p == NULL) return 0; 
    if (!lse_inserir_inicio(p->lista, c)) return 0;
    p->altura++;
    return 1;
    }

void *pilha_desempilhar(t_pilha *p) { 
 if (p == NULL || pilha_vazia(p)) return NULL; 
     void *carga = lse_remover_inicio(p->lista);
    p->altura--;
    return carga;

}
void *pilha_topo(const t_pilha *p) { 
   if (p == NULL) return NULL;
   return lse_primeiro(p->lista);
}

static bool pilha_vazia(const t_pilha* p) {
    return (p->altura == 0);
}
void pilha_destruir(t_pilha *p, t_pilha_destruir_carga destruir_carga) { 
    if (p==NULL)
        return;

      lse_destruir(p->lista, destruir_carga);
    free(p);
    }
    

