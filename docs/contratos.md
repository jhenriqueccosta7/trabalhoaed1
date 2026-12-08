# Contratos dos TADs
Para **cada função**, preencher:
- Nome e assinatura:
- Pré-condições:
- Pós-condições:
- Valor de retorno em sucesso/falha:
- Quem aloca/libera a memória:
- Invariantes preservadas:
- Testes associados:
## Invariantes da LSE
- `tamanho >= 0`.
- `tamanho == 0` se e somente se `inicio == NULL`.
- Há exatamente `tamanho` nós alcançáveis a partir de `inicio`.
- O último nó aponta para `NULL` e não há ciclos.
- **(M08)** Vazia: `inicio == NULL`, `fim == NULL`, `tamanho == 0`.
- **(M08)** Não vazia: `inicio` e `fim` não nulos, `fim` alcançável a partir de `inicio` e `fim->prox == NULL`.
- **(M08)** Com um único nó: `inicio == fim`.
## Convenção sobre argumentos inválidos
Usamos dois estilos, conforme o contrato de cada missão:
- **Pré-condição verificada por `assert`:** a chamada com argumento inválido é considerada erro de programação e o programa aborta (ex.: `lse_tamanho`).
- **Tratamento defensivo:** a função aceita o argumento inválido e retorna um valor de erro (`0` ou `NULL`) sem acessar memória indevida (ex.: `lse_inserir_inicio` e todas as funções da M04).
Nas funções defensivas, a seção "Pré-condições" indica "Nenhuma", e o comportamento para entradas inválidas aparece em "Valor de retorno".
 
---
 
## Contratos — Missão M01
### `t_musica *musica_criar(int id, const char *titulo, const char *artista, int duracao)`
- **Pré-condições:** `titulo != NULL` e `artista != NULL` (strings terminadas em `'\0'`).
- **Pós-condições:** Aloca um `t_musica` com os campos preenchidos. `titulo` e `artista` são copiados com `strncpy` e truncados em 79 caracteres, sempre terminando em `'\0'`.
- **Valor de retorno:** Ponteiro válido em sucesso, ou `NULL` em falha de alocação.
- **Memória:** Aloca um `t_musica`; o chamador libera com `musica_destruir`.
- **Testes:** `tests/test_musica.c` (`test_musica`).
### `void musica_destruir(void *carga)`
- **Pré-condições:** `carga` foi criada por `musica_criar` (ou é `NULL`).
- **Pós-condições:** A memória da música é liberada.
- **Valor de retorno:** `void`.
- **Memória:** Libera o `t_musica`. A assinatura com `void *` permite usá-la diretamente como callback de `lse_destruir`.
- **Testes:** `test_musica`.
---
 
## Contratos — Missão M02
### `t_lse *lse_criar(void)`
- **Pré-condições:** Nenhuma.
- **Pós-condições:** Aloca um descritor `t_lse` vazio com `inicio == NULL` e `tamanho == 0`.
- **Valor de retorno:** Ponteiro válido para `t_lse` em sucesso, ou `NULL` em falha de alocação.
- **Memória:** Aloca `struct lse`; liberada por `lse_destruir`.
- **Invariantes:** `tamanho == 0` e `inicio == NULL`.
- **Testes:** `test_m02`.
### `int lse_tamanho(const t_lse *lista)`
- **Pré-condições:** `lista != NULL` (verificada por `assert`; contrato adotado pela dupla, conforme permitido no enunciado da M03).
- **Pós-condições:** Lista inalterada.
- **Valor de retorno:** Número atual de nós (`>= 0`).
- **Memória:** Não aloca nem libera memória.
- **Invariantes:** Todas preservadas.
- **Testes:** `test_m02`, `test_m03`, `test_m04`.
### `void *lse_primeiro(const t_lse *lista)`
- **Pré-condições:** Nenhuma (aceita `lista == NULL` ou lista vazia).
- **Pós-condições:** Lista inalterada.
- **Valor de retorno:** Carga do primeiro nó, ou `NULL` se `lista == NULL` ou vazia.
- **Memória:** Não aloca nem libera memória.
- **Invariantes:** Todas preservadas.
- **Testes:** `test_m02`, `test_m03`.
### `void lse_destruir(t_lse *lista, t_lse_destruir_carga destruir_carga)`
- **Pré-condições:** Nenhuma (se `lista == NULL`, não faz nada).
- **Pós-condições:** Todos os nós e o descritor são liberados. Se `destruir_carga != NULL`, o callback é chamado uma vez para cada carga antes de liberar o nó correspondente.
- **Valor de retorno:** `void`.
- **Memória:** Libera todos os `t_elem` e `struct lse`; as cargas só são liberadas se `destruir_carga != NULL`. A função não presume que as cargas foram alocadas dinamicamente.
- **Invariantes:** Estrutura completamente desalocada; o ponteiro `lista` não deve mais ser usado.
- **Testes:** `test_m02`, `test_m03` (`teste_destruicao_com_callback`).
---
 
## Contratos — Missão M03
### `int lse_inserir_inicio(t_lse *lista, void *carga)`
- **Pré-condições:** Nenhuma. `carga == NULL` é aceita (decisão da dupla: um nó com carga nula continua sendo um nó da estrutura).
- **Pós-condições:** Em sucesso, um novo nó passa a ser o `inicio`, apontando para o antigo primeiro nó, e `tamanho` aumenta em 1. Em falha, a lista não é alterada.
- **Valor de retorno:** `1` em sucesso; `0` se `lista == NULL` ou se a alocação falhar.
- **Memória:** Aloca um `t_elem`.
- **Invariantes:** Preservadas; após sucesso, `inicio != NULL` e `tamanho > 0`.
- **Testes:** `test_m03` (`teste_encadeamento_e_percurso`, `teste_carga_generica`, chamada com `NULL` em `main`).
### `void lse_percorrer(const t_lse *lista, t_visitar cb_visitar)`
- **Pré-condições:** Nenhuma. Se `lista == NULL` ou `cb_visitar == NULL`, retorna sem fazer nada, conforme o enunciado da M03.
- **Pós-condições:** Chama `cb_visitar(carga)` uma vez para cada nó, do primeiro ao último, sem modificar a lista. Em lista vazia, o callback não é chamado.
- **Valor de retorno:** `void`.
- **Memória:** Não aloca nem libera memória.
- **Invariantes:** Todas preservadas.
- **Testes:** `test_m03` (`teste_lista_vazia`, `teste_encadeamento_e_percurso`); também usada como verificador em todos os cenários do `test_m04`.
- **Observação:** inicialmente usamos `assert(lista != NULL)`, como visto em aula; depois trocamos pelo tratamento defensivo, conforme o enunciado da M03. Nenhum teste chama a função com `NULL`.
---
 
## Contratos — Missão M04
### `int lse_inserir_fim(t_lse *lista, void *carga)`
- **Pré-condições:** Nenhuma (tratamento defensivo).
- **Pós-condições:** Em sucesso, o novo nó é ligado após o último nó (ou vira o `inicio`, se a lista estava vazia) e `tamanho` aumenta em 1. A ordem dos demais nós é preservada.
- **Valor de retorno:** `1` em sucesso; `0` se `lista == NULL` ou se a alocação falhar.
- **Memória:** Aloca um `t_elem`.
- **Complexidade:** O(n) até a M07 (percurso até o último nó); **O(1) a partir da M08**, pois o novo nó é ligado diretamente em `fim->prox` (ver seção M08).
- **Invariantes:** O último nó aponta para `NULL`; `tamanho` igual ao número de nós.
- **Testes:** `test_m04` (`teste_inserir_fim_e_buscar`, `teste_argumentos_invalidos`).
### `void *lse_buscar(const t_lse *lista, const void *chave, t_lse_comparador comparar)`
- **Pré-condições:** Nenhuma (tratamento defensivo). O comparador não deve alterar a carga nem a chave.
- **Pós-condições:** Lista inalterada.
- **Valor de retorno:** A **primeira** carga para a qual `comparar(carga, chave) == 0`; `NULL` se não encontrar, se a lista estiver vazia, ou se `lista == NULL` ou `comparar == NULL`.
- **Memória:** Não aloca nem libera memória.
- **Invariantes:** Todas preservadas.
- **Testes:** `test_m04` (`teste_inserir_fim_e_buscar`, `teste_generico_musicas`, `teste_argumentos_invalidos`).
### `void *lse_remover(t_lse *lista, const void *chave, t_lse_comparador comparar)`
- **Pré-condições:** Nenhuma (tratamento defensivo). O comparador não deve alterar a carga nem a chave.
- **Pós-condições:** Remove apenas o **primeiro** nó correspondente, religando `inicio` (se for a cabeça) ou `ant->prox` (nos demais casos), e diminui `tamanho` em 1. Se não encontrar, a lista não é alterada.
- **Valor de retorno:** Carga do nó removido; `NULL` se não encontrar, ou se `lista == NULL` ou `comparar == NULL`.
- **Memória:** Libera **apenas o nó**; a responsabilidade pela carga volta ao chamador.
- **Invariantes:** Encadeamento contínuo, sem nós perdidos; se `tamanho == 0`, `inicio == NULL`.
- **Testes:** `test_m04` (`teste_remover_cabeca_meio_cauda`, `teste_remover_inicio`, `teste_generico_musicas`, `teste_argumentos_invalidos`).
### `void *lse_remover_inicio(t_lse *lista)`
- **Pré-condições:** Nenhuma (tratamento defensivo).
- **Pós-condições:** Se a lista não estiver vazia, remove o primeiro nó, faz `inicio = antigo_inicio->prox` e diminui `tamanho` em 1.
- **Valor de retorno:** Carga do antigo primeiro nó; `NULL` se a lista estiver vazia ou se `lista == NULL`.
- **Memória:** Libera **apenas o nó**.
- **Invariantes:** Se `tamanho == 0`, `inicio == NULL`.
- **Testes:** `test_m04` (`teste_remover_inicio`, `teste_argumentos_invalidos`).

---

## Contratos — Missão M05
### `int lse_inserir_ordenado(t_lse *lista, void *nova_carga, t_lse_comparador comparar)`
- **Pré-condições:** A lista já está ordenada pelo **mesmo** critério de `comparar`. Corrigir uma lista desordenada não é responsabilidade da operação. `lista == NULL` e `comparar == NULL` são tratados de forma defensiva (ver retorno).
- **Pós-condições:** Em sucesso, o novo nó é inserido antes do primeiro nó cuja carga é **maior** que `nova_carga`, ou no fim se não houver; a lista continua ordenada e `tamanho` aumenta exatamente 1. Em empates, o novo elemento fica **depois** dos já existentes (inserção estável). Em falha, a lista não é alterada.
- **Comparação:** chamada como `comparar(carga_existente, nova_carga)`. Aqui os dois argumentos são **cargas** (na busca da M04, o segundo argumento era uma chave). O retorno é negativo, zero ou positivo.
- **Valor de retorno:** `1` em sucesso; `0` se `lista == NULL`, `comparar == NULL` ou se a alocação do nó falhar.
- **Memória:** Aloca um `t_elem`; **não** copia a carga nem assume sua propriedade.
- **Complexidade:** O(n) de tempo e O(1) de espaço extra.
- **Invariantes:** `inicio` aponta para o menor elemento (ou `NULL` se vazia); nenhum nó fica inacessível; não há ciclos; o último nó aponta para `NULL`.
- **Testes:** `test_m05` (`teste_vazia_inicio_meio_fim`, `teste_duplicados_estaveis`, `teste_invalido_e_reinsercao`).

---

## Contratos — Missão M06 (`include/pilha.h`)
Invariantes gerais: `pilha->lista != NULL` para toda pilha válida; o topo é o primeiro elemento da lista; `altura == lse_tamanho(pilha->lista)`. Cargas devem ser não nulas (`NULL` é ambíguo com "pilha vazia"); a pilha não as copia.
### `t_pilha *pilha_criar(void)`
- **Pós-condições:** Pilha vazia, com lista vazia própria.
- **Valor de retorno:** Ponteiro para a nova pilha; `NULL` em falha.
- **Memória:** Aloca `t_pilha` e, via `lse_criar`, o descritor da lista. Se `lse_criar` falhar, o `t_pilha` já alocado é liberado (sem vazamento em falha parcial).
- **Complexidade:** O(1).
- **Testes:** `test_m06` (todos os cenários).
### `int pilha_empilhar(t_pilha *pilha, void *carga)`
- **Pré-condições:** `carga != NULL` (convenção da missão, não validada). `pilha == NULL` é tratado defensivamente.
- **Pós-condições:** Em sucesso, `carga` passa a ser o topo e a altura aumenta 1. Em falha, a pilha não muda.
- **Valor de retorno:** `1` em sucesso; `0` se `pilha == NULL` ou se `lse_inserir_inicio` falhar.
- **Memória:** Aloca um nó (na LSE); não copia a carga.
- **Complexidade:** O(1).
- **Testes:** `lifo`, `independentes`, `propriedade`, `invalidos`, `intercalacao`.
### `void *pilha_desempilhar(t_pilha *pilha)`
- **Pós-condições:** Se não vazia, remove o topo e a altura diminui 1.
- **Valor de retorno:** Carga do topo; `NULL` se vazia ou `pilha == NULL`.
- **Memória:** Libera só o nó; a carga **não** é liberada e volta ao chamador.
- **Complexidade:** O(1).
- **Testes:** `lifo`, `propriedade`, `invalidos`, `intercalacao`.
### `void *pilha_topo(const t_pilha *pilha)`
- **Pós-condições:** Pilha inalterada (consulta não destrutiva; chamadas repetidas retornam a mesma carga).
- **Valor de retorno:** Carga do topo; `NULL` se vazia ou `pilha == NULL`.
- **Memória:** Não aloca nem libera.
- **Complexidade:** O(1).
- **Testes:** `lifo`, `independentes`, `intercalacao`, `invalidos`.
### `void pilha_destruir(t_pilha *pilha, void (*destruir_carga)(void *))`
- **Pré-condições:** Se `destruir_carga != NULL`, cada carga restante deve ter propriedade exclusiva da pilha.
- **Pós-condições:** Lista e descritor liberados; o ponteiro fica inválido. `pilha == NULL` não tem efeito.
- **Memória:** Repassa o callback a `lse_destruir` (chamado uma vez por carga restante; nunca para cargas já desempilhadas) e libera o `t_pilha`. Com callback `NULL`, só nós e descritor são liberados (referências emprestadas, como o futuro histórico).
- **Complexidade:** O(n), sem contar o custo do callback.
- **Testes:** `propriedade` (callback chamado 2 vezes; 0 vezes em pilha vazia), `invalidos`.
## Missão M07 — Player
### `t_player *player_criar(void)`
- **Pós-condições:** Sem música atual; histórico e avanço vazios.
- **Valor de retorno:** Novo player ou `NULL` em falha.
- **Memória:** Aloca descritor e duas pilhas; se a 2ª pilha falhar, libera a 1ª e o descritor.
- **Complexidade:** O(1).
### `int player_reproduzir(t_player *p, t_musica *m)`
- **Pré-condições:** `m` deve continuar válida enquanto referenciada.
- **Pós-condições:** Se `m == atual`, nada muda (avanço preservado). Senão, a atual (se existir) vai para o topo do histórico, `atual = m` e o avanço fica vazio. Em falha, nada muda.
- **Valor de retorno:** `1` em sucesso; `0` se `p` ou `m` for `NULL` ou se empilhar falhar.
- **Memória:** Pode alocar um nó; não copia nem libera músicas.
- **Complexidade:** O(1) ou O(k), k = tamanho do avanço.
### `int player_anterior(t_player *p)` / `int player_avancar(t_player *p)`
- **Pós-condições:** Se a origem (histórico / avanço) não estiver vazia, a atual vai para o destino (avanço / histórico) e o topo da origem vira a atual. Caso contrário, ou em falha de empilhamento, nada muda.
- **Valor de retorno:** `1` se navegou; `0` se `p == NULL`, origem vazia ou falha.
- **Complexidade:** O(1).
### `t_musica *player_atual(const t_player *p)`
- **Valor de retorno:** Referência atual; `NULL` sem música ou com `p == NULL`. Não altera o player.
- **Complexidade:** O(1).
### `void player_destruir(t_player *p)`
- **Pós-condições:** Pilhas e descritor liberados; músicas intactas. `p == NULL` não tem efeito.
- **Complexidade:** O(h + k).
- **Testes (todas):** `navegacao`, `independentes`, `invalidos`, `teste_proprio_ciclo_e_heap`.
---

## Contratos — Missão M08 (`include/fila.h`)
Todas as funções da fila delegam à LSE pela interface pública; `struct fila { t_lse *lista; }` é privada em `src/fila.c`. Tratamento defensivo: fila `NULL` gera `0`/`NULL` ou nenhum efeito.

### `t_fila *fila_criar(void)`
- **Pré-condições:** Nenhuma.
- **Pós-condições:** Fila vazia, com a LSE interna criada por `lse_criar`.
- **Valor de retorno:** Ponteiro para a fila; `NULL` em falha. Se `lse_criar` falhar, o descritor já alocado é liberado (sem vazamento parcial).
- **Memória:** Aloca o descritor `t_fila` e (via LSE) o `t_lse`; liberados por `fila_destruir`.
- **Complexidade:** O(1).
- **Testes:** `test_m08` (`fifo`, `propriedade`).

### `int fila_enfileirar(t_fila *fila, void *carga)`
- **Pré-condições:** Nenhuma (defensiva). Cargas devem ser não nulas por convenção (ver observação).
- **Pós-condições:** Em sucesso, a carga passa a ser a última da fila (`lse_inserir_fim`). Em falha, a fila não é alterada.
- **Valor de retorno:** `1` em sucesso; `0` se `fila == NULL` ou a alocação do nó falhar.
- **Memória:** Aloca um nó; a carga **não** é copiada (a fila guarda a referência).
- **Complexidade:** O(n) antes da otimização; **O(1)** depois (ponteiro `fim`).
- **Testes:** `test_m08` (`fifo`).

### `void *fila_desenfileirar(t_fila *fila)`
- **Pré-condições:** Nenhuma (defensiva).
- **Pós-condições:** Remove o primeiro elemento (`lse_remover_inicio`); se era o único, a fila fica vazia (`inicio == fim == NULL`).
- **Valor de retorno:** A carga mais antiga; `NULL` se a fila estiver vazia ou for `NULL`.
- **Memória:** Libera apenas o nó; a carga volta a ser responsabilidade do chamador.
- **Complexidade:** O(1).
- **Testes:** `test_m08` (`fifo`, `propriedade`).

### `void *fila_frente(const t_fila *fila)`
- **Pré-condições:** Nenhuma (defensiva).
- **Pós-condições:** Fila inalterada (chamadas repetidas devolvem a mesma carga).
- **Valor de retorno:** A carga da frente (`lse_primeiro`); `NULL` se vazia ou `NULL`.
- **Complexidade:** O(1).
- **Testes:** `test_m08` (`fifo`).

### `void fila_destruir(t_fila *fila, void (*destruir_carga)(void *))`
- **Pré-condições:** Nenhuma; `fila == NULL` não faz nada.
- **Pós-condições:** Libera nós, a LSE e o descritor (`lse_destruir` + `free`). O callback opcional é chamado uma vez para cada carga **ainda presente**; cargas já desenfileiradas não são tocadas.
- **Memória:** Com `NULL`, libera só a estrutura (cargas emprestadas, ex.: músicas da biblioteca).
- **Complexidade:** O(n), desconsiderando o custo do callback.
- **Testes:** `test_m08` (`propriedade`: `liberadas == 1`).

**Observação sobre cargas `NULL`:** a fila mantém a política da LSE e aceita a inserção, mas `fila_frente`/`fila_desenfileirar` devolvendo `NULL` ficariam ambíguos com fila vazia. Por convenção, não enfileiramos `NULL`.

### Revisão dos contratos da LSE com o ponteiro `fim`
A API e os contratos anteriores não mudaram; apenas a representação privada ganhou `t_elem *fim`. Efeito em cada operação que altera a estrutura:
| Operação | Atualização de `fim` | Custo |
|---|---|---|
| `lse_criar` | `fim = NULL` | O(1) |
| `lse_inserir_inicio` | se a lista estava vazia, `fim = novo` | O(1) |
| `lse_inserir_fim` | vazia: `inicio = fim = novo`; senão `fim->prox = novo; fim = novo` | **O(1)** |
| `lse_inserir_ordenado` | vazia: `fim = novo`; se inserido após o último (`cam == NULL`, inclusive em empate), `fim = novo` | O(n) |
| `lse_remover_inicio` | se a lista ficou vazia, `fim = NULL` | O(1) |
| `lse_remover` | se o removido era `fim`, `fim = ant` (`NULL` se era o único) | O(n) |
| `lse_destruir` | descritor liberado | O(n) |

Em todas as falhas (argumento inválido ou `malloc` falhando), o retorno acontece antes de qualquer ponteiro ser alterado.


---

## Contratos — Missão M09 (`include/player.h`, fila de reprodução)
As operações da M07 foram preservadas sem mudança de assinatura. A representação privada ganhou `t_fila *fila`. Invariante: atual, histórico, avanço e fila nunca guardam `NULL` (exceto `atual` antes da primeira reprodução).

### `t_player *player_criar(void)` (revisado)
- **Pré-condições:** Nenhuma.
- **Pós-condições:** Player sem música atual, com histórico, avanço e fila vazios.
- **Valor de retorno:** Ponteiro válido; `NULL` em falha. Em falha parcial, os recursos já alocados são liberados em ordem inversa (fila → avanço → histórico → descritor).
- **Memória:** Aloca descritor, duas pilhas e uma fila; todos liberados por `player_destruir`.
- **Complexidade:** O(1).
- **Testes:** `integracao`, `limites`.

### `int player_enfileirar(t_player *p, t_musica *m)`
- **Pré-condições:** `m` é uma referência válida obtida na biblioteca (defensiva para `NULL`).
- **Pós-condições:** Em sucesso, `m` vai para o final da fila. Música atual, histórico e avanço não mudam. Duplicatas são permitidas.
- **Valor de retorno:** `1` em sucesso; `0` se `p == NULL`, `m == NULL` ou falha de alocação (fila inalterada).
- **Memória:** Aloca um nó da fila; a música não é copiada.
- **Complexidade:** O(1).
- **Testes:** `integracao`, `limites`.

### `t_musica *player_proxima(const t_player *p)`
- **Pré-condições:** Nenhuma (defensiva).
- **Pós-condições:** Nada muda; chamadas repetidas devolvem a mesma referência.
- **Valor de retorno:** Frente da fila; `NULL` se a fila estiver vazia ou `p == NULL`.
- **Memória:** Não aloca nem libera.
- **Complexidade:** O(1).
- **Testes:** `integracao`, `limites`.

### `int player_proximo(t_player *p)`
- **Pré-condições:** Nenhuma (defensiva). As referências na fila devem continuar válidas.
- **Pós-condições:** Reproduz a frente da fila com o contrato de `player_reproduzir` e retira exatamente uma entrada.
  - Se a frente já é a atual: só consome a entrada; histórico e avanço não mudam.
  - Se é diferente: a atual (se houver) vai para o histórico e o avanço é esvaziado. A primeira reprodução não empilha `NULL`.
- **Valor de retorno:** `1` em sucesso; `0` se `p == NULL`, a fila estiver vazia ou a reprodução falhar. Em todos esses casos, nada é alterado.
- **Memória:** Pode alocar um nó no histórico; libera apenas o nó retirado da fila, nunca a música.
- **Ordem:** consultar → reproduzir → retirar. Retirar não aloca, então não pode falhar depois da reprodução.
- **Complexidade:** O(k + 1), k = tamanho do avanço quando a música muda.
- **Testes:** `integracao`, `limites`.

### Operações da M07 na presença da fila
- `player_reproduzir`: seleção direta **não** consome a fila (ex.: `limites`, `b` continua na frente após `player_reproduzir(p, &b)`).
- `player_anterior` / `player_avancar`: navegam só pelas pilhas; a fila fica intacta.
- `player_destruir`: libera histórico, avanço, fila e descritor com callback `NULL`; nenhuma música é liberada. Complexidade O(h + a + q).


---

## Contratos — Missão M10 (`include/persistencia.h`)
Formato: uma música por linha, `id;titulo;artista;duracao`, na ordem da lista. Título e artista: 1 a 79 bytes, sem `;`, CR, LF ou NUL. `id` e `duracao` são `int` decimais (sinal opcional, sem espaços); `duracao >= 0`. Arquivo de 0 bytes = biblioteca vazia.

### `int biblioteca_salvar(const t_lse *biblioteca, const char *caminho)`
- **Pré-condições:** `biblioteca` contém apenas referências válidas a `t_musica` (sem cargas `NULL`). Defensiva para `biblioteca`/`caminho` `NULL` e caminho vazio.
- **Pós-condições:** Em sucesso, o arquivo contém uma linha por música, na ordem da lista. A lista e as músicas não são modificadas. Se algum registro for inválido, o arquivo não é aberto (conteúdo anterior preservado).
- **Valor de retorno:** `1` se todas as escritas e o `fclose` tiverem sucesso; `0` para argumento inválido, registro inválido, falha ao abrir ou erro de E/S (o arquivo pode ficar parcial nesse último caso).
- **Memória:** Não aloca nem libera músicas.
- **Invariantes preservadas:** todas as da LSE (a lista é só percorrida).
- **Complexidade:** O(n); memória auxiliar O(1).
- **Testes:** `test_m10` (`main`: T40, T41, T46) e `teste_proprio_bordas` (T47).

### `t_lse *biblioteca_carregar(const char *caminho)`
- **Pré-condições:** Nenhuma (defensiva).
- **Pós-condições:** Em sucesso, devolve uma lista nova com as músicas na ordem do arquivo, inclusive duplicatas, sem truncar campos. Nenhuma biblioteca existente é alterada.
- **Valor de retorno:** Nova lista (vazia para arquivo de 0 bytes); `NULL` para caminho `NULL` ou vazio, arquivo inexistente, qualquer linha inválida, linha longa, NUL embutido, erro de leitura/fechamento ou falha de alocação.
- **Memória:** A lista devolvida é **dona** das músicas: o chamador libera com `lse_destruir(lista, musica_destruir)`. Em falha, tudo o que foi alocado é liberado antes de retornar.
- **Invariantes preservadas:** a lista devolvida respeita todas as invariantes da LSE, inclusive as do ponteiro `fim`.
- **Complexidade:** O(n); memória auxiliar O(1) além da lista.
- **Testes:** `test_m10` (`main`: T40, T42 a T46) e `teste_proprio_bordas` (T47); `demo_m10` (T48).


---

## Contratos — Missão M11 (aplicação, `include/miniplayer.h`)
Nenhuma assinatura das missões M01–M10 mudou. A M11 acrescenta só a função pública da aplicação; as demais funções de `src/miniplayer.c` são `static` (privadas). Invariante da sessão: `biblioteca != NULL` e `player != NULL` durante todo o laço do menu; toda música referenciada pelo player pertence à biblioteca atual.

### `int miniplayer_executar(void)`
- **Pré-condições:** Nenhuma. Lê comandos de `stdin` (interativo ou roteiro redirecionado).
- **Pós-condições:** Ao retornar, toda a memória da sessão foi liberada (player antes da biblioteca). Se o salvamento automático estiver ativo, a biblioteca foi gravada em `data/biblioteca.txt` (erro de gravação é informado, não aborta).
- **Valor de retorno:** `0` em encerramento normal (opção 0 ou EOF); `1` se não for possível criar a sessão inicial.
- **Memória:** Cria e destrói a biblioteca (dona das músicas) e o player (só referências).
- **Testes:** cenário manual pelo menu (T57), duas execuções (T53) e arquivo inválido (T54).

### `void miniplayer_exibir_apresentacao(void)`
- **Pós-condições:** Imprime a apresentação do programa. Não aloca memória.

### Comportamento das operações do menu (contrato da aplicação)
- **Cadastrar (1):** id e duração inteiros (`duracao >= 0`); título e artista com 1 a 79 bytes, sem `;`. Entrada inválida cancela o cadastro sem alterar a biblioteca. Em sucesso, a música vai para o **fim** da biblioteca (ordem preservada no arquivo). Falha de memória: a música não inserida é destruída.
- **Listar (2):** mostra posição, id, título, artista e duração na ordem da lista; biblioteca vazia é informada.
- **Localizar por id (3):** mostra **todas** as músicas com o id, com a posição. Nenhuma → mensagem; mais de uma → orienta a escolher pela posição. Não altera nada.
- **Reproduzir (4) / Enfileirar (5):** a música é escolhida pela posição (1 a n). Biblioteca vazia ou posição inválida → mensagem, sem alterar o player. Seguem os contratos de `player_reproduzir` e `player_enfileirar`.
- **Estado (6):** mostra `player_atual` e `player_proxima`, ou "(nenhuma)".
- **Próximo (7) / Anterior (8) / Avançar (9):** chamam `player_proximo`, `player_anterior` e `player_avancar`. Em falha (fila, histórico ou avanço vazios), mostram mensagem e o estado continua o mesmo.
- **Salvar (10):** `biblioteca_salvar(biblioteca, "data/biblioteca.txt")`; informa sucesso ou erro. Reativa o salvamento automático ao sair.
- **Carregar (11):** caminho digitado (Enter = arquivo padrão).
  - **Sucesso:** biblioteca e player substituídos por novos; fila, histórico, avanço e atual ficam vazios.
  - **Falha** (arquivo inexistente, linha inválida, falha de memória): mensagem "Sessao atual preservada"; biblioteca, atual, fila, histórico e avanço não mudam e não há vazamento.
  - **Ordem:** carregar nova → criar player novo → destruir player antigo → destruir biblioteca antiga.
- **Sair (0) / EOF:** salva (se permitido), destrói o player e depois a biblioteca.
- **Opção inválida:** mensagem e volta ao menu; o programa não encerra.

### Distinção de IDs duplicados
O id **não** é chave única: a biblioteca e o arquivo M10 aceitam e preservam duplicatas, na ordem. A identificação sem ambiguidade é a **posição** na biblioteca (1 a n), usada por reproduzir e enfileirar. Internamente, o player guarda o **endereço** da música, então duas músicas com o mesmo id são objetos diferentes.

### Teste de integração (`missoes/M11/test_m11.c`)
- **Cenário do kit (T50):** A, B, C; reproduzir A; enfileirar B e C; próximo → B; anterior → A; próxima continua C; avançar → B; anterior → A; próximo → C; avançar falha; fila vazia; salvar; destruir player e biblioteca; carregar; conferir campos e ordem; player novo vazio.
- **Teste próprio (T51, `teste_proprio_sessao_preservada`):** carregar arquivo com linha inválida devolve `NULL` e não altera biblioteca nem player; duas músicas com o mesmo id (7) sobrevivem a salvar/carregar, na mesma ordem.
