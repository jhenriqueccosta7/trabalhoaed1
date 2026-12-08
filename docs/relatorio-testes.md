# Relatório de testes
| ID | Missão | Função/contrato | Entrada/cenário | Resultado esperado | Resultado obtido | Status |
|---|---|---|---|---|---|---|
| T01 | M01 | musica_criar / musica_destruir | id 1, "Teste", "Artista", 180 | ponteiro não nulo e campos corretos | campos conferidos; `test_musica: OK` | passou |
| T02 | M02 | lse_criar / tamanho / primeiro / destruir | lista recém-criada | tamanho 0, primeiro `NULL`, destruição sem erro | tamanho 0, primeiro `NULL` | passou |
| T03 | M03 | lse_percorrer | lista vazia | nenhuma visita | 0 visitas | passou |
| T04 | M03 | lse_inserir_inicio / primeiro / percorrer | inserção de 10, 20, 30 na cabeça | ordem LIFO (30, 20, 10), tamanho 3 | ordem 30, 20, 10 confirmada | passou |
| T05 | M03 | lse_inserir_inicio | carga de outro tipo (struct com id e nome) | tamanho 2, primeiro correto | conforme esperado | passou |
| T06 | M03 | lse_destruir | 2 inteiros no heap, com callback | callback chamado 2 vezes | `liberacoes == 2` | passou |
| T07 | M03 | lse_inserir_inicio | `lista == NULL` | retorno `0`, sem acesso inválido | retorno `0` | passou |
| T08 | M04 | lse_inserir_fim / buscar | inserção de 10, 20, 30; busca do primeiro, meio, último e de 99 | ordem de inserção preservada; ponteiros corretos; `NULL` para 99; lista inalterada | conforme esperado | passou |
| T09 | M04 | lse_remover | lista 10, 20, 30, 40; remoção do meio (20), cauda (40) e cabeça (10) | religamento correto e tamanho decrementado | sobra apenas 30, tamanho 1 | passou |
| T10 | M04 | lse_remover | chave ausente (99) em lista 5, 5, 8 | retorna `NULL`, lista inalterada | conforme esperado | passou |
| T11 | M04 | lse_remover_inicio | lista vazia; depois 5, 5, 8 removidos um a um | `NULL` na vazia; cargas na ordem `&a`, `&b`, `&c`; `NULL` ao esvaziar | conforme esperado | passou |
| T12 | M04 | lse_buscar / remover | registro `musica_t` com comparador por `id` | localiza e remove `id = 22` | `&b` retornado; resta 1 elemento | passou |
| T13 | M04 | todas as funções da M04 | `lista == NULL` e `comparar == NULL` | retorno `0` ou `NULL`, sem falha | retornos defensivos confirmados | passou |
| T14 | M05 | lse_inserir_ordenado | inserir 30, 10, 20, 40 em lista vazia | ordem 10, 20, 30, 40 após cada etapa (vazia, início, meio, fim) | conforme esperado | passou |
| T15 | M05 | lse_inserir_ordenado (estabilidade) | `musica_t` com ids 10, 10, 5, 10 | ordem 5, 10 (primeira), 10 (segunda), 10 (terceira) | conforme esperado | passou |
| T16 | M05 | lse_inserir_ordenado | `lista == NULL` e `comparar == NULL` | retorno `0` e lista inalterada | retorno `0`; tamanho preservado | passou |
| T17 | M05 | lse_remover + lse_inserir_ordenado | remover 20 de 10, 20, 30 e reinserir | 20 volta para o meio; tamanho 3 | conforme esperado | passou |
| T18 | M06 | pilha_criar / topo / desempilhar / empilhar | pilha vazia; empilhar a, b; topo 2x; desempilhar; empilhar c; esvaziar; reutilizar | `NULL` na vazia; topo `&b` duas vezes; saída b, c, a; `NULL` ao esvaziar; reuso com topo `&a` | conforme esperado | passou |
| T19 | M06 | instâncias independentes | duas pilhas com structs diferentes | operar em `p` não altera `q` | `&a` sai de `p`; topo de `q` continua `&b` | passou |
| T20 | M06 | pilha_destruir (propriedade) | 3 inteiros no heap; desempilhar um e liberá-lo; destruir com callback; destruir pilha vazia com callback | callback 2 vezes (não para a carga desempilhada); 0 vezes na vazia | `liberadas == 2` nos dois casos | passou |
| T21 | M06 | todas as operações da pilha | `pilha == NULL` | `0`/`NULL`; destruir sem efeito | retornos defensivos confirmados | passou |
| T22 | M06 | intercalação (teste próprio) | empilhar a, b, c; topo 2x; desempilhar; topo; empilhar d; esvaziar | topo `&c`, `&c`; sai `&c`; topo `&b`; topo `&d`; saída d, b, a; `NULL` no fim | conforme esperado | passou |
| T23 | M07 | navegação e ramificação | reproduzir A, B, C; anterior/avançar até os limites; repetir B; reproduzir D | segue a tabela do enunciado; limites retornam 0; repetir B preserva o avanço; D esvazia o avanço; músicas intactas | conforme esperado | passou |
| T24 | M07 | instâncias independentes | dois players `p` e `q`; destruir `p` | `q` mantém `&b` e histórico vazio | conforme esperado | passou |
| T25 | M07 | entradas inválidas | player `NULL`, música `NULL`, destruir `NULL` | `0`/`NULL`; estado preservado | conforme esperado | passou |
| T26 | M07 | ramificação longa (teste próprio) | 5 músicas; voltar 4 vezes; reproduzir X; reproduzir de novo a 1ª | avanço de 4 descartado; mesma música em duas posições do histórico; músicas intactas | conforme esperado | passou |
| T27 | M08 | fila FIFO (antes da otimização) | `make test_m08` com `lse_inserir_fim` O(n) (commit 4d2d693) | `M08: testes aprovados` | conforme esperado | passou |
| T28 | M08 | fila FIFO e duas filas independentes | enfileirar a, b em `f` e c em `g`; frente 2x; intercalar desenfileirar/enfileirar até esvaziar e reutilizar | saída a, b, c, a; frente não remove; `NULL` na vazia; `g` independente | conforme esperado | passou |
| T29 | M08 | entradas inválidas da fila | fila `NULL` em todas as operações; destruir `NULL` | `0`/`NULL`; sem efeito | conforme esperado | passou |
| T30 | M08 | fila_destruir (propriedade) | 2 cargas no heap; desenfileirar e liberar uma; destruir com callback | callback só para a carga remanescente | `liberadas == 1` | passou |
| T31 | M08 | LSE mista com ponteiro `fim` | remover a cauda por chave e inserir no fim; ordenada no final com empate (4, 4); esvaziar e reinserir | ordem a, c, d, e, b; tamanhos corretos; lista reutilizável após esvaziar | conforme esperado | passou |
| T32 | M08 | regressão após otimização | `make test_missoes` | M03–M08 aprovadas | todas aprovadas | passou |
| T33 | M09 | integração FIFO × navegação | reproduzir a; enfileirar b, c; próximo; anterior; avançar; anterior; próximo; avançar | fila consumida só por `proximo`; anterior/avançar não alteram a frente (`c`); avançar final e próximo com fila vazia retornam 0 | conforme esperado | passou |
| T34 | M09 | fila vazia e player recém-criado | `player_proxima` e `player_proximo` antes de enfileirar | `NULL` e `0`, sem alteração | conforme esperado | passou |
| T35 | M09 | duplicatas e mesma música | enfileirar a duas vezes; próximo duas vezes | 2ª reprodução de a consome a fila sem empilhar; `anterior` retorna 0 (primeira reprodução não empilha `NULL`) | conforme esperado | passou |
| T36 | M09 | seleção direta não consome a fila | enfileirar b; `player_reproduzir(b)`; anterior; enfileirar a; próximo | b continua na frente após reproduzir; próximo toca b e deixa a | conforme esperado | passou |
| T37 | M09 | entradas inválidas e independência | player `NULL`, música `NULL`; dois players; destruir `p` | `0`/`NULL`; `q` mantém `b` na fila e atual `NULL`; músicas intactas | conforme esperado | passou |
| T38 | M09 | demonstração com biblioteca | `demo_m09.c` (biblioteca LSE dona das músicas) | reproduz a tabela do enunciado; avançar final falha; biblioteca segue com 3 músicas | conforme esperado; Valgrind sem vazamentos | passou |
| T39 | M09 | regressão | `make test_missoes` | M02–M09 aprovadas | todas aprovadas | passou |
| T40 | M10 | biblioteca vazia | salvar lista vazia; carregar o arquivo | arquivo de 0 bytes; carregar devolve lista vazia (não `NULL`) | conforme esperado | passou |
| T41 | M10 | biblioteca_salvar | lista com 3 músicas | 1ª linha `1;Aquarela;Toquinho;240`; retorno 1; lista e músicas inalteradas | conforme esperado | passou |
| T42 | M10 | biblioteca_carregar (ida e volta) | arquivo salvo em T41 | 3 músicas na mesma ordem e com os mesmos campos | conforme esperado | passou |
| T43 | M10 | quebras de linha e duplicatas | CRLF, última linha sem `\n`, registro repetido | 3 músicas, duplicata preservada | conforme esperado | passou |
| T44 | M10 | registros inválidos | duração negativa, id não numérico, campo vazio, campo extra, campo ausente, número fora do intervalo, linha vazia, erro na 2ª linha, `1x` | `NULL` e lista parcial liberada | `NULL` nos 9 casos | passou |
| T45 | M10 | linha longa e NUL embutido | campo com 300 bytes; `\0` no meio da linha | `NULL` | conforme esperado | passou |
| T46 | M10 | entradas inválidas em salvar/carregar | título com `;`; lista/caminho `NULL`; arquivo inexistente | retorno 0/`NULL`; arquivo anterior preservado (validação antes do `fopen`) | conteúdo `preservar` intacto | passou |
| T47 | M10 | bordas do formato (teste próprio) | id −5, duração 0, título de 79 bytes, duração `INT_MAX`; `+3` e ` 3`; título vazio | valores preservados na ida e volta; `+3` aceito; ` 3` rejeitado; título vazio faz salvar falhar sem apagar o arquivo | conforme esperado | passou |
| T48 | M10 | demonstração em duas execuções | `./build/demo_m10 salvar`; depois `./build/demo_m10 carregar` | 2ª execução recupera 3 músicas; sessão nova sem música atual | conforme esperado | passou |
| T49 | M10 | regressão | `make test_missoes` | M02–M10 aprovadas | todas aprovadas | passou |
| T50 | M11 | integração (kit) | `make test_m11`: cenário A, B, C pelas APIs; salvar, destruir, carregar, conferir campos e ordem; player novo vazio | `M11: integracao aprovada` | [preencher] | pendente |
| T51 | M11 | sessão preservada e IDs duplicados (teste próprio) | carregar arquivo `1;A;B;1` + `linha invalida`; salvar/carregar duas músicas com id 7 | carga devolve `NULL`; biblioteca, atual e próxima intactas; duplicatas preservadas na ordem | [preencher] | pendente |
| T52 | M11 | memória | `make test_m11_san` (ASan + UBSan, `detect_leaks=1`) | sem diagnósticos | [preencher] | pendente |
| T53 | M11 | duas execuções | execução 1: cadastrar música e sair (salva); execução 2: listar | 2ª execução mostra a biblioteca da 1ª, mesmos campos e ordem; player vazio | [preencher] | pendente |
| T54 | M11 | arquivo inválido (manual) | opção 11 com arquivo contendo linha inválida | "Sessao atual preservada"; lista, atual e próxima iguais às de antes | [preencher] | pendente |
| T55 | M11 | regressão | `make test_missoes` | M02–M11 aprovadas | [preencher] | pendente |
| T56 | M11 | testes unitários | `make test` | `test_musica`, `test_lse`, `test_pilha`, `test_fila` aprovados | [preencher] | pendente |
| T57 | M11 | cenário pelo menu | roteiro de `docs/evidencias-m11.md` (opções 4, 5, 7, 8, 6, 9, 8, 7, 9, 7) | mesma sequência do T50; "Nada para avancar." e "Fila vazia" no final | [preencher] | pendente |
| T58 | M11 | entradas inválidas no menu | opção `abc`, opção 42, posição 0, título com `;`, duração negativa, EOF | mensagem de erro sem encerrar; EOF encerra salvando e liberando memória | [preencher] | pendente |
 
## Casos-limite
- **Estrutura vazia:** `lse_tamanho` retorna `0`; `lse_primeiro`, `lse_remover_inicio`, `lse_buscar` e `lse_remover` retornam `NULL`; `lse_percorrer` não chama o callback.
- **Estrutura com um elemento:** remover pela cabeça ou por chave deixa `inicio == NULL` e `tamanho == 0`.
- **Chave inexistente:** `lse_buscar` e `lse_remover` percorrem até `NULL` e retornam `NULL`, sem alterar a lista nem o `tamanho`.
- **Chave duplicada:** `lse_remover` para no primeiro nó correspondente, então remove apenas a primeira ocorrência.
- **Falha de alocação (discutir estratégia de simulação):** `lse_criar`, `lse_inserir_inicio` e `lse_inserir_fim` verificam o retorno de `malloc` e retornam `NULL`/`0` sem alterar a lista. Uma forma de simular a falha seria um *wrapper* de `malloc` que falha após N chamadas, ou limitar a memória do processo com `ulimit -v`.
- **Pilha (M06):** em pilha vazia, `pilha_topo` e `pilha_desempilhar` retornam `NULL`; destruir pilha vazia com callback não chama o callback. Cargas `NULL` não são usadas, pois seriam indistinguíveis de pilha vazia.
- **Player (M07):** anterior/avançar com pilha de origem vazia retornam `0` sem alteração; reproduzir a mesma referência é sucesso sem efeito; reproduzir após voltar descarta todo o avanço.
- **Fila (M08):** em fila vazia, `fila_frente` e `fila_desenfileirar` retornam `NULL`; remover o único elemento deixa `inicio == fim == NULL`; remover a cauda por chave atualiza `fim` para o penúltimo; inserção ordenada no final (inclusive em empate) atualiza `fim`. Cargas `NULL` não são usadas.
- **Falha de alocação no player (análise, não simulada pelo kit):** se `pilha_criar` falhar em `player_criar`, o que já foi alocado é liberado e retorna `NULL`. Se `pilha_empilhar` falhar em `reproduzir`, `anterior` ou `avancar`, a função retorna `0` antes de qualquer desempilhamento ou troca de `atual`, então histórico, atual e avanço ficam intactos. Simulação possível: *wrapper* de `malloc` que falha na N-ésima chamada.
- **Player com fila (M09):** fila vazia faz `player_proxima` retornar `NULL` e `player_proximo` retornar `0` sem alteração; duplicatas são aceitas; `player_proximo` com a música atual consome a entrada sem alterar histórico nem avanço; `player_reproduzir`, `anterior` e `avancar` não consomem a fila.
- **Falha de alocação no player com fila (análise, não simulada pelo kit):** em `player_criar`, se `fila_criar` falhar, avanço, histórico e descritor são liberados e retorna `NULL`. Em `player_enfileirar`, `lse_inserir_fim` retorna `0` antes de alterar a fila. Em `player_proximo`, a ordem consultar → reproduzir → retirar garante que, se o empilhamento no histórico falhar dentro de `player_reproduzir`, a função retorna `0` antes de trocar `atual`, limpar o avanço ou retirar da fila; e a retirada final não aloca, logo não falha depois que a reprodução já ocorreu.
- **Persistência (M10):** lista vazia gera arquivo de 0 bytes, e arquivo de 0 bytes gera lista vazia. Linha vazia, campo vazio, campo extra ou ausente, número com espaço, sufixo ou fora do intervalo de `int`, duração negativa, linha com mais de 255 bytes e NUL embutido fazem `biblioteca_carregar` retornar `NULL`. Registro inválido na lista faz `biblioteca_salvar` retornar `0` sem abrir o arquivo.
- **Falha de alocação ou de escrita na persistência (análise, não simulada pelo kit):** se `musica_criar` ou `lse_inserir_fim` falharem durante a carga, a música não inserida é destruída, o arquivo é fechado e a lista parcial é destruída com `musica_destruir`. Uma falha de `fprintf`, `ferror` ou `fclose` ao salvar faz o retorno ser `0`; nesse caso o arquivo pode ficar parcial (a substituição atômica é extensão opcional).
- **Aplicação (M11):** biblioteca vazia → listar, reproduzir e enfileirar informam e não alteram nada; fila vazia, histórico vazio e avanço vazio → mensagem e estado inalterado; posição fora de 1..n → "Posicao invalida."; IDs duplicados → localizar mostra todas as ocorrências e a escolha é por posição; linha de entrada maior que o buffer → descartada até o `\n` e tratada como inválida; EOF em qualquer prompt → encerramento ordenado.
- **Troca de biblioteca (M11):** arquivo inexistente ou com linha inválida → `biblioteca_carregar` devolve `NULL`, nada é destruído e a sessão continua; se `player_criar` falhar após carregar, a biblioteca nova é destruída e a sessão continua (análise, não simulada). Arquivo padrão inválido ao iniciar → começa vazia e não sobrescreve o arquivo ao sair.

## Memória
- **Compilação e execução:** `make test_missoes` (gcc com `-std=c11 -Wall -Wextra -Wpedantic -g -Iinclude`).
- **Verificação de memória:** os testes foram compilados com AddressSanitizer, por exemplo:
  `gcc -std=c11 -g -fsanitize=address,undefined -Iinclude missoes/M04/test_m04.c src/lse.c -o build/asan_m04 && ./build/asan_m04`
  Resultado: nenhum acesso inválido e nenhum vazamento em M02, M03, M04 e `test_musica`.
- **Problemas corrigidos:**
  1. O `test_m03.c` vinha com as funções de teste contendo apenas `assert(1==0)` (falha proposital até a implementação dos testes); escrevemos os casos de teste T03 a T07.
  2. Funções da M04 abortavam com `assert(lista != NULL)` quando recebiam lista nula; trocamos por retorno defensivo (`0`/`NULL`), conforme o contrato da missão.
  3. `lse_buscar` e `lse_remover` não verificavam `comparar == NULL`, o que causaria falha de segmentação; incluímos a verificação.
  4. M05: `lse_inserir_ordenado` precisou de correção no religamento dos ponteiros; após o ajuste, T14 a T17 passaram e a regressão M03/M04 continuou aprovada.
  5. M06: definição duplicada de `pilha_vazia` em `pilha.c` impedia a compilação; removida. Após o ajuste, T18 a T22 passaram e a regressão M02–M05 continuou aprovada; AddressSanitizer limpo em `test_m06` (`gcc -std=c11 -g -fsanitize=address,undefined -Iinclude missoes/M06/test_m06.c src/pilha.c src/lse.c`).
  6. M07: sem falhas na implementação; T23 a T26 passaram, regressão M02–M06 aprovada e AddressSanitizer/UBSan limpo em `test_m07` (`gcc -std=c11 -g -fsanitize=address,undefined -Iinclude missoes/M07/test_m07.c src/player.c src/pilha.c src/lse.c`). Nenhuma música é liberada pelo player.
  7. M08: nenhuma falha na fila nem na otimização. Testes executados antes (Etapa A, LSE sem `fim`) e depois (Etapa B); T27 a T32 passaram, regressão M03–M08 aprovada e AddressSanitizer/UBSan limpo em `test_m08` (`gcc -std=c11 -g -fsanitize=address,undefined -Iinclude missoes/M08/test_m08.c src/fila.c src/lse.c`).
  8. M09: nenhuma falha na integração. T33 a T39 passaram, regressão M02–M09 aprovada; AddressSanitizer/UBSan limpo em `test_m09` (`gcc -std=c11 -g -fsanitize=address,undefined -Iinclude missoes/M09/test_m09.c src/player.c src/pilha.c src/fila.c src/lse.c`) e Valgrind sem vazamentos na demonstração (`valgrind --leak-check=full ./build/demo_m09`). Nenhuma música é liberada pelo player.
  9. M10: nenhuma falha nos testes do kit. T40 a T49 passaram e a regressão M02–M10 foi aprovada. Verificação de memória: `gcc -std=c11 -g -fsanitize=address,undefined -Iinclude missoes/M10/test_m10.c src/persistencia.c src/lse.c src/musica.c -o build/asan_m10 && ./build/asan_m10` e `valgrind --leak-check=full ./build/demo_m10 carregar`. Em todos os caminhos de erro de `biblioteca_carregar`, a lista parcial é liberada.
  10. M11: [preencher com as falhas encontradas e corrigidas ao rodar `make test_m11`; se não houver, registrar "nenhuma falha"]. Verificação de memória: `make test_m11_san` → [preencher]. Para a aplicação, sugerido: `gcc -std=c11 -g -fsanitize=address,undefined -Iinclude src/main.c src/miniplayer.c src/player.c src/pilha.c src/fila.c src/lse.c src/musica.c src/persistencia.c -o build/asan_app && ./build/asan_app < roteiro.txt` e/ou `valgrind --leak-check=full ./build/miniplayer < roteiro.txt` → [preencher].
