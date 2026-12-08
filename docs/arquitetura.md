# Arquitetura
## Componentes
| Módulo | Responsabilidade | Dependências |
|---|---|---|
| musica | Dados da música | biblioteca padrão |
| lse | Nós genéricos e encadeamento | biblioteca padrão |
| pilha | Política LIFO | lse |
| fila | Política FIFO | lse |
| player | Música atual, histórico, avanço e fila de reprodução (M07/M09) | pilha, fila, musica |
| persistencia | Salvar e carregar a biblioteca em arquivo texto (M10) | lse, musica, biblioteca padrão |
| miniplayer | Aplicação com menu: sessão (biblioteca + player), entrada do usuário e troca segura de biblioteca (M11) | lse, musica, player, persistencia |
 
## Diagrama de dependências
MiniPlayer → (LSE, Pilha, Fila) → LSE → t_elem interno.
Player → (Pilha, Fila) → LSE; Persistência → (LSE, Música) → arquivo texto (M10).
 
## Decisões técnicas
- **Por que `void *`?** Permite que a LSE armazene qualquer tipo de dado (`t_musica`, `int`, etc.) sem duplicar o código de encadeamento e sem que `lse.c` precise incluir `musica.h`. A lista não conhece o tipo da carga; quem conhece é o chamador, que fornece os callbacks de comparação, visita e destruição.
- **Quem é dono das cargas?** A LSE é dona apenas dos seus nós (`t_elem`) e do descritor (`t_lse`). A carga pertence ao módulo que a criou (ex.: a biblioteca do MiniPlayer). Em `lse_destruir`, a lista aceita um callback opcional (`t_lse_destruir_carga`); se for `NULL`, libera apenas os nós.
- **Como tratar referências compartilhadas?** Uma mesma música pode estar ao mesmo tempo na biblioteca, na fila de reprodução e no histórico. Apenas a estrutura dona da carga passa um callback destrutor em `lse_destruir`; as demais passam `NULL`, liberando só os próprios nós. Isso evita *double free*.
- **Quando adicionar ponteiro `fim`?** Conforme o escopo da M04, `lse_inserir_fim` percorre a cadeia em O(n). Um ponteiro `fim` exigiria atualizá-lo em todas as remoções (inclusive da cauda), o que aumenta o risco de erro neste momento. Ele ficou reservado para a M08, onde foi implementado (ver seção M08).
---
 
## Missão M02 — Encapsulamento e tipos opacos
- **Ocultamento de representação (`t_lse` e `t_elem`):** `include/lse.h` declara apenas `typedef struct lse t_lse;`. As definições de `struct lse` e de `t_elem` ficam privadas em `src/lse.c`. Assim, nenhum módulo externo consegue manipular `prox` ou `tamanho` diretamente e quebrar os invariantes da lista.
## Missão M03 — Construção, encadeamento e percurso
- **Desenho de encadeamento (inserção no início — LIFO na cabeça):**
  1. Lista vazia: `inicio -> NULL` (`tamanho == 0`).
  2. `lse_inserir_inicio(l, &A)`: `novo->prox = NULL`, `inicio -> [A|NULL]` (`tamanho == 1`).
  3. `lse_inserir_inicio(l, &B)`: `novo->prox = inicio` (`[A]`), `inicio -> [B|*] -> [A|NULL]` (`tamanho == 2`).
- **Percurso sem expor nós (`lse_percorrer`):** a lista itera internamente com `t_elem *cam` e chama `cb_visitar(cam->carga)`, entregando ao chamador apenas a carga genérica, nunca o nó.
## Missão M04 — Operações por chave e remoção
- **Inserção no fim (`lse_inserir_fim`):** sem ponteiro `fim`, percorre até o nó com `prox == NULL` e liga o novo nó ali. Em lista vazia, o novo nó passa a ser o `inicio`.
- **Desenho de remoção (`lse_remover`):** a busca usa dois ponteiros, `ant` (anterior) e `cam` (atual).
  - *Lista vazia:* `cam` começa em `NULL`, o laço não executa e a função retorna `NULL` sem alterar nada.
  - *Elemento único (`inicio -> [A|NULL]`):* `lista->inicio = cam->prox` (`NULL`), libera o nó de `[A]`, `tamanho = 0`.
  - *Cabeça em lista de 3 nós (`[A] -> [B] -> [C]`):* `lista->inicio = cam->prox` (`[B]`), libera o nó de `[A]`, `tamanho = 2`.
  - *Meio (`[B]`):* `ant->prox = cam->prox` (`[A] -> [C]`), libera o nó de `[B]`, `tamanho = 2`.
  - *Cauda (`[C]`):* `ant->prox = cam->prox` (`NULL`), libera o nó de `[C]`, `tamanho = 2`.
  - Em todos os casos, apenas o **nó** é liberado; a carga é devolvida ao chamador.
- **Ambiguidade do retorno `NULL`:** a M03 permite inserir carga `NULL`, e a M04 usa `NULL` para sinalizar "não encontrado", "lista vazia" ou "argumento inválido". Assim, não é possível distinguir uma falha de um nó encontrado cuja carga era `NULL`. Por isso, os testes de busca e remoção não usam cargas `NULL`. Uma API futura poderia retornar um código de status (`int`: `1` sucesso, `0` falha) e devolver a carga por um parâmetro de saída (`void **carga_saida`).
## Missão M05 — Inserção ordenada
- **Algoritmo (`lse_inserir_ordenado`):** usa três ponteiros: `novo` (nó alocado), `ant` (anterior) e `cam` (atual). O laço avança enquanto `comparar(cam->carga, nova_carga) <= 0`; ao parar, o novo nó é ligado entre `ant` e `cam`.
- **Desenho dos quatro casos:**
  - *Lista vazia:* `ant == NULL`, `cam == NULL` → `novo->prox = NULL`, `inicio -> [novo]`.
  - *Início (`[20] -> [30]`, inserindo 10):* o laço para no primeiro nó, `ant == NULL` → `novo->prox = inicio`, `inicio = novo`.
  - *Meio (`[10] -> [30]`, inserindo 20):* para em `cam = [30]`, `ant = [10]` → `novo->prox = cam`, `ant->prox = novo`.
  - *Fim (`[10] -> [20]`, inserindo 30):* `cam` chega a `NULL`, `ant = [20]` → `novo->prox = NULL`, `ant->prox = novo`.
- **Estabilidade:** como o laço usa `<= 0`, ele passa por todos os elementos com chave igual e o novo elemento entra **depois** deles, preservando a ordem de chegada.
- **Comparador genérico:** `t_lse_comparador` decide a ordem; `lse.c` não conhece `t_musica`. Para ordenar por título, duração ou `id` basta trocar o callback, sem alterar a lista.
- **Complexidade:** tempo O(n) no pior caso (inserção no fim ou percurso até a posição); O(1) no melhor caso (lista vazia ou inserção no início). Espaço O(1) extra além do nó alocado.
## Missão M06 — TAD Pilha por composição
- **Relação de composição:** `t_pilha` *tem uma* `t_lse` (`struct pilha { t_lse *lista; ... }`, privada em `src/pilha.c`). A pilha não reimplementa encadeamento: cada operação delega à interface pública de `lse.h` e nunca acessa `t_elem` nem os campos de `t_lse`, nem inclui `lse.c`. O topo da pilha é o `inicio` da lista.
- **Mapeamento das operações:**
  | Pilha | Delegação | Complexidade |
  |---|---|---|
  | `pilha_criar` | `lse_criar` | O(1) |
  | `pilha_empilhar` | `lse_inserir_inicio` | O(1) |
  | `pilha_desempilhar` | `lse_remover_inicio` | O(1) |
  | `pilha_topo` | `lse_primeiro` | O(1) |
  | `pilha_destruir` | `lse_destruir` | O(n), sem contar o custo do callback |
- **Desenho da Atividade 1** (topo à esquerda):
  1. vazia: `topo -> NULL`
  2. empilhar A, B, C: `topo -> [C] -> [B] -> [A] -> NULL`
  3. `pilha_topo` retorna C; pilha inalterada: `[C] -> [B] -> [A]`
  4. `pilha_desempilhar` retorna C: `topo -> [B] -> [A]`
  5. empilhar D: `topo -> [D] -> [B] -> [A]`
  - **Ordem de saída restante:** D, B, A.
- **Por que operar no início?** Inserir e remover na cabeça de uma LSE só altera `inicio` e um `prox`, sem percurso: O(1). Remover no fim exigiria percorrer até o penúltimo nó para atualizar seu `prox`, O(n) mesmo com ponteiro `fim`, pois a lista é simplesmente encadeada.
- **Propriedade das cargas:** a pilha não copia cargas; é dona apenas do descritor `t_pilha` e (via LSE) dos nós. No futuro histórico, as músicas pertencem à biblioteca, então o histórico será destruído com `pilha_destruir(h, NULL)`, liberando só nós e descritor. Um callback só deve ser passado quando a pilha tiver propriedade exclusiva das cargas; caso contrário haveria *double free* na biblioteca.
- **Composição × duplicação:** compor reaproveita código já testado (M02–M05), mantém um único ponto de correção do encadeamento e preserva o encapsulamento. Duplicar copiaria a lógica de nós para `pilha.c`, multiplicando bugs e manutenção.
- **Contador `altura`:** a struct guarda também `altura`, atualizada apenas após sucesso de `lse_inserir_inicio`/`lse_remover_inicio`. Ele não acessa a representação da LSE e serve apenas para o teste de vazio em O(1) (`pilha_vazia`, função estática). Observamos que a informação equivale a `lse_tamanho`; a simplificação para `struct pilha { t_lse *lista; }` fica registrada como possível ajuste.
## Missão M07 — Player com histórico e avanço
- **Composição em dois níveis:** `t_player` *tem duas* `t_pilha` (`historico` e `avanco`), e cada `t_pilha` *tem uma* `t_lse`. A struct `player` é privada em `src/player.c`; `player.h` expõe só `typedef struct player t_player`. O player usa apenas a interface pública de `pilha.h`.
- **Referências compartilhadas:** `atual` e as cargas das pilhas são ponteiros para músicas que pertencem à biblioteca (ou ao chamador). O player é dono apenas do descritor e das duas pilhas; `player_destruir` chama `pilha_destruir(..., NULL)`.
- **Invariantes:**
  1. Nenhuma pilha contém `NULL`.
  2. Se `atual == NULL`, as duas pilhas estão vazias (estado inicial).
  3. A sequência histórico (base→topo), atual, avanço (topo→base) é a ordem de navegação.
  4. Após `reproduzir` de uma música diferente, o avanço está vazio.
  5. Uma operação que falha não altera o estado.
- **Ordem segura na transferência (anterior):** `ant = topo(historico)` → `empilhar(avanco, atual)` → se falhar, retorna 0 → `desempilhar(historico)`; `atual = ant`. Avançar é simétrico.
- **Complexidade:**
  | Operação | Custo |
  |---|---|
  | `player_criar` | O(1) |
  | `player_reproduzir` | O(1) mesma música; O(k) com k = tamanho do avanço |
  | `player_anterior` / `player_avancar` | O(1) |
  | `player_atual` | O(1) |
  | `player_destruir` | O(h + k), tamanhos das pilhas |

## Missão M08 — TAD Fila e ponteiro `fim` na LSE
- **Composição:** `t_fila` *tem uma* `t_lse` (`struct fila { t_lse *lista; }`, privada em `src/fila.c`). `fila.h` expõe apenas `typedef struct fila t_fila` e as 5 operações; nós e campos da lista não aparecem.
- **Mapeamento FIFO → LSE:** frente = `inicio`, final = `fim`.
  | Fila | LSE |
  |---|---|
  | `fila_criar` | `lse_criar` |
  | `fila_enfileirar` | `lse_inserir_fim` |
  | `fila_desenfileirar` | `lse_remover_inicio` |
  | `fila_frente` | `lse_primeiro` |
  | `fila_destruir` | `lse_destruir` |
- **Simulação (atividade 1):**
  1. enfileirar A, B, C: `inicio -> [A] -> [B] -> [C] -> NULL`, `fim -> [C]`
  2. desenfileirar → A: `inicio -> [B] -> [C]`, `fim -> [C]`
  3. desenfileirar → B: `inicio -> [C]`, `fim -> [C]` (um nó: `inicio == fim`)
  4. enfileirar D: `inicio -> [C] -> [D]`, `fim -> [D]`
  - **Ordem de saída restante:** C, D.
- **Por que inserir no fim e remover no início (e não o contrário)?** Remover no fim de uma lista simplesmente encadeada exige achar o penúltimo nó (O(n)) mesmo com `fim`; já remover no início e inserir no fim são O(1) com o ponteiro `fim`.
- **Otimização (Etapa B):** `struct lse { t_elem *inicio; int tamanho; t_elem *fim; }`. O campo é privado; `lse.h` não mudou.
- **Justificativa por inspeção de código (atividade 5):** em `lse_inserir_fim` não há laço. O corpo executa um número fixo de instruções: alocar o nó, testar se a lista está vazia, fazer `lista->fim->prox = novo; lista->fim = novo;` e incrementar `tamanho`. O antigo laço `while (cam->prox != NULL)` foi removido (mantido apenas comentado para comparação). Logo, o custo não depende de n: O(1), assumindo `malloc` de custo constante. Os testes funcionais confirmam a correção, não a complexidade.
- **Complexidade:**
  | Operação | Antes | Depois |
  |---|---|---|
  | Enfileirar | O(n) | O(1) |
  | Desenfileirar / frente | O(1) | O(1) |
  | Inserir ordenado / remover por chave (pior caso) | O(n) | O(n) |
  | Destruir | O(n) | O(n) |
  Custos sem callbacks; o ponteiro extra ocupa O(1) de espaço por lista.
- **Propriedade das cargas:** como na pilha, a fila não copia cargas. A futura fila de próximas músicas (M09) guardará referências da biblioteca e será destruída com `fila_destruir(f, NULL)`.


## Missão M09 — Fila de reprodução integrada ao player
- **Composição:** `struct player { t_musica *atual; t_pilha *historico; t_pilha *avanco; t_fila *fila; }`, privada em `src/player.c`. O player *tem* duas pilhas e uma fila e usa apenas `pilha.h` e `fila.h`; a LSE fica escondida dentro desses TADs.
- **Propriedade:** a biblioteca (LSE de `t_musica *`) é a dona das músicas. A aplicação busca a referência na biblioteca e a entrega ao player; histórico, avanço e fila guardam apenas referências emprestadas e são destruídos com callback `NULL`.
- **Diagrama:** aplicação → biblioteca (`t_lse`, dona das `t_musica`) e `t_player` → (histórico: `t_pilha`, avanço: `t_pilha`, fila: `t_fila`) → `t_lse`; `atual` e as cargas são referências emprestadas da biblioteca.
- **Dois mecanismos independentes:** `anterior`/`avancar` navegam pelas pilhas (o que já foi tocado); `proximo` consome a fila (o que o usuário programou). Nenhum dos dois altera a estrutura do outro, exceto que `proximo` reproduz uma música e, por isso, segue o contrato de `player_reproduzir` (empilha a atual no histórico e invalida o avanço).
- **Ordem em `player_proximo`:** consultar (`fila_frente`) → reproduzir (`player_reproduzir`) → só então retirar (`fila_desenfileirar`). A única operação que aloca memória é o empilhamento dentro de `reproduzir`; como ele acontece antes de qualquer alteração, uma falha retorna `0` com fila, histórico, atual e avanço intactos. Retirar da fila não aloca e não falha.
- **Criação com rollback:** `player_criar` aloca descritor → histórico → avanço → fila; se uma etapa falhar, libera em ordem inversa o que já foi criado e retorna `NULL`.
- **Simulação do enunciado (histórico/avanço base → topo; fila frente → fim):**
  | Ação | Histórico | Atual | Avanço | Fila |
  |---|---|---|---|---|
  | Reproduzir A | — | A | — | — |
  | Enfileirar B, C | — | A | — | B, C |
  | Próximo | A | B | — | C |
  | Anterior | — | A | B | C |
  | Próximo | A | C | — | — |
  | Avançar | A | C | — | — (falha, sem alteração) |
  Reproduzida por `demo_m09.c` com músicas obtidas da biblioteca.
- **Complexidade:**
  | Operação | Custo |
  |---|---|
  | `player_enfileirar` / `player_proxima` | O(1) (ponteiro `fim` da M08) |
  | `player_proximo` | O(k + 1), k = itens do avanço descartados quando a música muda |
  | `player_anterior` / `player_avancar` | O(1) |
  | `player_criar` | O(1) |
  | `player_destruir` | O(h + a + q), histórico, avanço e fila |
  Custos assumem `malloc`/`free` de custo constante.
- **Limitação conhecida:** a exclusão de músicas da biblioteca não é tratada nesta missão; o chamador não deve excluir músicas referenciadas pelo player (atual, pilhas ou fila).


## Missão M10 — Persistência da biblioteca
- **Novo módulo:** `persistencia` (`include/persistencia.h` e `src/persistencia.c`), que depende de `lse` e `musica`. Ele usa apenas a API pública da LSE (`lse_percorrer`, `lse_criar`, `lse_inserir_fim`, `lse_destruir`) e não vê `t_elem`. `lse.h` e `player.h` não mudaram.
- **Diagrama:** aplicação → persistência → (LSE, música); aplicação → player → (pilha, fila) → LSE. O arquivo guarda só a biblioteca.
- **Formato textual:** uma música por linha, na ordem da lista, `id;titulo;artista;duracao`, sem cabeçalho. Exemplo em `data/biblioteca.txt`. Ponteiros, nós e structs binárias não são gravados.
- **O que não é salvo:** música atual, histórico, avanço e fila. São estado da sessão com referências emprestadas.
- **Salvar em dois percursos:** 1º percurso valida todos os registros sem abrir o arquivo; 2º abre com `"w"` e escreve com `fprintf`. O contexto (`FILE *` e indicador de erro) é privado e reinicializado a cada chamada; a solução é sequencial, não reentrante e não thread-safe. Erros de `fprintf`, `ferror` e `fclose` fazem o retorno ser `0`.
- **Carregar:** leitura por caracteres (`fgetc`) com buffer de 256 bytes, que detecta linha longa e NUL embutido e aceita LF, CRLF e última linha sem quebra. Cada linha é dividida nos 4 campos sem perder campos vazios, validada e só então vira `musica_criar`. A nova lista é dona das músicas.
- **Limpeza em falha:** música criada e não inserida → `musica_destruir`; qualquer erro → `fclose` e `lse_destruir(lista, musica_destruir)` antes de retornar `NULL`.
- **Troca de sessão (`demo_m10.c`):** carregar a nova biblioteca → criar o novo player → só então destruir o player antigo e a biblioteca antiga. Se carregar ou criar falhar, a sessão antiga é preservada. Ao sair, salvar e destruir o player antes da biblioteca.
- **Complexidade:**
  | Operação | Tempo | Memória auxiliar |
  |---|---|---|
  | `biblioteca_salvar` | O(n) (dois percursos) | O(1) |
  | `biblioteca_carregar` | O(n) (inserção no fim O(1) da M08) | O(1) além da lista carregada |
  n = número de músicas, cada uma com tamanho limitado.
- **Limitações conhecidas:** textos não podem conter `;`, CR, LF ou NUL nem passar de 79 bytes (não há escape); IDs repetidos são aceitos; erro de E/S durante a escrita pode deixar arquivo parcial.


## Missão M11 — Integração e testes finais
- **Sem TADs novos:** a M11 só integra os módulos existentes. `musica.h`, `lse.h`, `pilha.h`, `fila.h`, `player.h` e `persistencia.h` não mudaram. Mudaram apenas `include/miniplayer.h` (nova função `miniplayer_executar`), `src/miniplayer.c` (aplicação), `src/main.c` e o alvo da aplicação no `Makefile`, que agora liga todos os módulos (`main`, `miniplayer`, `player`, `pilha`, `fila`, `lse`, `musica`, `persistencia`).
- **Sessão:** `src/miniplayer.c` agrupa o estado da aplicação em uma struct privada:
  `typedef struct { t_lse *biblioteca; t_player *player; } t_sessao;`
  A biblioteca é dona das músicas; o player só recebe referências emprestadas, obtidas na biblioteca.
- **Diagrama:**
  `main` → `miniplayer` (menu) → `t_sessao` → { biblioteca: `t_lse` (dona das `t_musica`), player: `t_player` → (histórico, avanço: `t_pilha`; fila: `t_fila`) → `t_lse` } ; `miniplayer` → `persistencia` → (LSE, música) → `data/biblioteca.txt`.
- **Ciclo de vida da sessão:**
  1. Cria biblioteca vazia e player vazio (falha de memória → libera o que existe e encerra com código 1).
  2. Se `data/biblioteca.txt` existir e for válido, troca a biblioteca vazia pela carregada. Se existir mas for inválido, avisa, começa vazia e desliga o salvamento automático ao sair (para não apagar o arquivo do usuário).
  3. Laço do menu até a opção 0 ou fim da entrada (EOF).
  4. Ao sair: salva (se permitido e informando erro), destrói o **player** e depois a **biblioteca** com `musica_destruir`.
- **Troca de biblioteca (opção 11):** `nova = biblioteca_carregar(caminho)` → `novo = player_criar()` → só se ambos derem certo: `player_destruir(antigo)` → `lse_destruir(antiga, musica_destruir)` → troca dos ponteiros. Se qualquer passo falhar, libera apenas o que é novo (`lse_destruir(nova, musica_destruir)`, que aceita `NULL`) e a sessão antiga fica intacta. O player novo começa sem música atual e com fila, histórico e avanço vazios, pois o antigo referenciava músicas que deixarão de existir.
- **Escolha de música por posição:** o menu lista a biblioteca numerada e pede a posição. A busca percorre a LSE com `lse_percorrer` e um contexto privado (`static`), sem acessar `t_elem`. A posição é única mesmo quando há IDs duplicados; a opção "Localizar por id" mostra todas as ocorrências e orienta a usar a posição.
- **Entrada robusta:** toda leitura passa por `fgets` com buffer limitado; linha longa demais é descartada até o `\n`; números são validados (só sinal e dígitos, `strtol` com `ERANGE`, faixa de `int`); textos seguem as regras do formato M10 (1 a 79 bytes, sem `;`). EOF encerra o programa de forma ordenada (salva e libera memória).
- **Exclusão:** não oferecida. Assim, nenhuma música referenciada pelo player pode ser liberada durante a sessão.
- **Complexidade das operações do menu:**
  | Operação | Custo |
  |---|---|
  | Cadastrar | O(1) (`lse_inserir_fim` com ponteiro `fim`) |
  | Listar / localizar por id / escolher por posição | O(n) |
  | Reproduzir, enfileirar, próximo, anterior, avançar | custos da M09 |
  | Salvar / carregar | O(n) (M10) |
  n = número de músicas da biblioteca.
- **Limitações conhecidas:**
  - Salvar (opção 10 e saída) sempre grava em `data/biblioteca.txt`; carregar outro arquivo e sair sobrescreve o arquivo padrão com o conteúdo carregado.
  - `data/biblioteca.txt` é versionado; executar a aplicação altera esse arquivo no repositório.
  - O contexto de percurso usa variáveis `static`, então as funções do menu não são reentrantes (aplicação de uma única thread).
  - Valem as limitações do formato M10 (sem `;`, CR, LF, até 79 bytes, sem escape).
