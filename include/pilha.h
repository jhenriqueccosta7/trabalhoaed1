#ifndef PILHA_H
#define PILHA_H
typedef struct pilha t_pilha;
typedef void (*t_pilha_destruir_carga)(void *);
t_pilha *pilha_criar(void);
int pilha_empilhar(t_pilha *pilha, void *carga);
void *pilha_desempilhar(t_pilha *pilha);
void *pilha_topo(const t_pilha *pilha);
void pilha_destruir(t_pilha *pilha, t_pilha_destruir_carga destruir_carga);
#endif
