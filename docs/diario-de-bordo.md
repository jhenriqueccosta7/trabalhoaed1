# Diário de bordo
## Missão M01 — 09/11
- **Integrantes e papéis:** José Henrique da Cruz Costa (Implementação e organização do repositório) e André Luís de Souza Justino (Testes e revisão de contratos).
- **Objetivo:** Implementar o TAD `t_musica` (criação e destruição de uma música).
- **O que implementamos:** `musica_criar` e `musica_destruir` em `src/musica.c`.
- **Decisão técnica e justificativa:** Cópia de `titulo` e `artista` com `strncpy` limitado ao tamanho do vetor e terminação `'\0'` forçada, evitando estouro de buffer com textos longos. `musica_destruir` recebe `void *` para poder ser usada como callback de `lse_destruir`.
- **Problema encontrado e solução:** Nenhum problema registrado até esse momento.
- **Evidências de testes:** `./build/test_musica` -> `test_musica: OK`.
- **Próxima ação:** Definir a interface e os contratos da lista (M02).
## Missão M02 — 11/11
- **Integrantes e papéis:** José Henrique (Documentação e validação) e André Luís de Souza Justino (Implementação do tipo opaco).
- **Objetivo:** Definir o tipo opaco `t_lse` e implementar criação, consulta e destruição de lista vazia.
- **O que implementamos:** `lse_criar`, `lse_tamanho`, `lse_primeiro` e `lse_destruir` em `src/lse.c`, mantendo `t_elem` e `struct lse` privados.
- **Decisão técnica e justificativa:** Tipo opaco em `include/lse.h` para impedir que outros módulos dependam da estrutura interna da lista.
- **Problema encontrado e solução:** Nenhum conflito na instalação incremental via `missoes/M02/Makefile.incremental`.
- **Evidências de testes:** `./build/m02_incremental` -> `M02: teste de contrato passou.`
- **Próxima ação:** Implementar encadeamento de nós e percurso por callback (M03).
## Missão M03 — 16/11
- **Integrantes e papéis:** José Henrique da Cruz Costa (Implementação de encadeamento e percurso e relatório) e André Luís de Souza Justino (Escrita dos testes unitários e relatório).
- **Objetivo:** Implementar inserção na cabeça, percurso via callback e destruição de nós com callback opcional para cargas.
- **O que implementamos:** `lse_inserir_inicio`, `lse_percorrer` e a versão completa de `lse_destruir`, além dos casos de teste em `missoes/M03/test_m03.c`.
- **Decisão técnica e justificativa:** Permitir `carga == NULL` na inserção (um nó continua sendo um nó) e delegar a liberação da carga ao callback opcional de `lse_destruir`. Em `lse_percorrer`, inicialmente mantivemos `assert(lista != NULL)` como pré-condição, conforme visto em aula; durante a M04, antes da entrega M01–M04, trocamos por `if (lista == NULL || cb_visitar == NULL) return;`, seguindo o enunciado da M03 (não fazer nada para lista nula).
- **Problema encontrado e solução:** O `test_m03.c` fornecido pelo professor vinha com as funções de teste contendo apenas `assert(1==0)`, para garantir que os testes esperados falhassem até serem implementados (confirmado pelo professor em 20/11). Escrevemos os testes de lista vazia, inserção com ordem LIFO, carga genérica e destruição com callback, até todos passarem.
- **Evidências de testes:** `./build/test_m03_incremental` -> `M03: todos os testes passaram.`
- **Próxima ação:** Implementar inserção no fim, busca e remoção por chave (M04).
## Missão M04 — 18/11
- **Integrantes e papéis:** José Henrique da Cruz Costa (Depuração, testes incrementais e documentação) e André Luís de Souza Justino (Implementação da busca/remoção e documentação).
- **Objetivo:** Implementar `lse_inserir_fim`, `lse_buscar`, `lse_remover` e `lse_remover_inicio` com comparador genérico.
- **O que implementamos:** As quatro operações em `src/lse.c` e os cenários de cabeça, meio, cauda, chave ausente, argumentos inválidos e registro do tipo `musica_t` em `missoes/M04/test_m04.c`.
- **Decisão técnica e justificativa:** Separar a liberação do nó (`free(cam)`) da propriedade da carga: a carga removida é devolvida ao chamador, que decide se deve liberá-la.
- **Problema encontrado e solução:** O teste `teste_argumentos_invalidos` falhava com `Assertion 'lista != NULL' failed` em `lse_inserir_fim`. O teste espera retorno `0`/`NULL` para `lista == NULL`, conforme o contrato do enunciado da M04, mas a função abortava no `assert`. Substituímos os `assert` das quatro funções da M04 por verificações com `if`, e acrescentamos a verificação de `comparar == NULL` em `lse_buscar` e `lse_remover` (sem ela, a chamada com comparador nulo causaria falha de segmentação). Os testes da M02 e M03 continuaram passando.
- **Evidências de testes:** `make test_missoes` -> M02, M03 e M04 aprovados. Execução com AddressSanitizer sem erros nem vazamentos.
- **Controle de versão e itens não marcados nos checklists:** Nas missões M01 a M03, não entendemos que os checklists pediam commits (ou cópias de segurança) antes de começar e ao concluir cada missão. Focamos diretamente na implementação do código e na execução dos testes, sem salvar checkpoints intermediários. O repositório Git foi criado apenas nesta entrega, com um commit contendo o estado completo das missões M01 a M04. Por isso, deixamos desmarcados os itens de commit/checkpoint dos checklists da M02, M03 e M04, já que não foram realizados no momento previsto. A partir da M06 e as demais entregas iremos nos atentar melhor e faremos um commit antes de começar e outro ao concluir cada missão.
- **Próxima ação:** Inserção ordenada e ampliação dos testes (M05).
## Missão M05 — 23/11
- **Integrantes e papéis:** José Henrique da Cruz Costa (Implementação de `lse_inserir_ordenado` e escrita do `test_m05.c`) e André Luís de Souza Justino (Revisão, documentação e checklist).
- **Objetivo:** Implementar a inserção ordenada genérica e estável, mantendo `t_elem` privado e `tamanho` correto.
- **O que implementamos:** `lse_inserir_ordenado` em `src/lse.c` e os testes de `missoes/M05/test_m05.c` (lista vazia, início, meio, fim, empates estáveis com registros `musica_t`, argumentos inválidos e remoção seguida de reinserção).
- **Decisão técnica e justificativa:** O laço avança enquanto `comparar(atual, nova) <= 0`; o uso de `<=` (e não `<`) garante a estabilidade, pois elementos de mesma chave ficam na ordem de chegada. Argumentos inválidos são tratados de forma defensiva (retorno `0`), seguindo o padrão da M04.
- **Problema encontrado e solução:** (1) O `test_m05.c` do kit veio com `assert(1==0)` em todos os testes (falha inicial proposital). (2) Escritos os testes, a versão da função feita em aula falhou no teste de empates: a condição `(nao_encontrou_posicao) < 0` é sempre falsa (o compilador avisou com `-Wbool-compare`), então o laço nunca executava e todo elemento ia para o início; além disso, `novo->prox = cam->prox` perderia o nó `cam` e causaria falha de segmentação ao inserir no fim. Corrigimos para `&& nao_encontrou_posicao` e `novo->prox = cam`. (3) Na correção, os argumentos ficaram como `comparar(nova, atual) <= 0`, o que ordenava ao contrário; ajustamos para `comparar(atual, nova) <= 0`, conforme o contrato. Após isso, todos os cenários do `test_m05` passaram.
- **Reflexões da missão:**
  - *Por que inserir no início é O(1) e a ordenada é O(n)?* No início só mudam `novo->prox` e `inicio`; na ordenada é preciso percorrer até achar a posição, que no pior caso é o fim.
  - *Risco de critérios diferentes na mesma lista:* a pré-condição de lista ordenada deixa de valer e as inserções seguintes ficam em posições sem sentido.
  - *Comparador:* permite ordenar por título, duração ou `id` apenas trocando o callback, sem mudar `lse.c`.
  - *Chaves iguais:* mantêm a ordem relativa de chegada (estabilidade).
- **Evidências de testes:** `make test_m05` -> `M05: todos os testes passaram.`; regressão `make test_m03` e `make test_m04` aprovada.
- **Controle de versão:** checkpoint antes de iniciar (commit "Checkpoint inicial antes de implementar M05") e commit de conclusão da M05 com esta documentação.
- **Próxima ação:** Implementar a pilha como especialização da LSE (M06 — 25/11).
## Missão M06 — 25/11 (concluída em 29/11)
- **Integrantes e papéis:** José Henrique da Cruz Costa (Implementação de `pilha.c` e teste de intercalação) e André Luís de Souza Justino (Revisão, documentação e checklist).
- **Objetivo:** Implementar uma pilha genérica LIFO por composição com a LSE, preparando o histórico de reprodução.
- **O que implementamos:** `pilha_criar`, `pilha_empilhar`, `pilha_desempilhar`, `pilha_topo` e `pilha_destruir` em `src/pilha.c`, delegando a `lse_criar`, `lse_inserir_inicio`, `lse_remover_inicio`, `lse_primeiro` e `lse_destruir`; teste próprio `intercalacao` em `missoes/M06/test_m06.c`.
- **Decisão técnica e justificativa:** Topo = início da lista, para que empilhar, desempilhar e consultar sejam O(1). Em `pilha_criar`, a falha de `lse_criar` libera a pilha já alocada. Desempilhar devolve a carga sem liberá-la; destruir apenas repassa o callback opcional. Usamos um `typedef t_pilha_destruir_carga` em `pilha.h` (mesma assinatura do protótipo do kit) e um contador `altura` privado para o teste de vazio.
- **Problema encontrado e solução:** A primeira versão tinha a função `pilha_vazia` definida duas vezes, gerando erro de compilação; removemos a duplicata (commit "M06: corrige definição duplicada de pilha_vazia").
- **Reflexões da missão:**
  - *Por que O(1)?* Inserir/remover no início só mexe em `inicio` e um `prox`. Remover no fim de uma LSE é O(n), pois é preciso achar o penúltimo nó.
  - *Por que o topo não pode remover?* Consultar e alterar são operações diferentes: o chamador precisa poder olhar a música mais recente sem perdê-la do histórico, e chamadas repetidas devem dar o mesmo resultado.
  - *Por que não liberar as músicas ao destruir o histórico?* Elas pertencem à biblioteca; liberá-las deixaria ponteiros pendentes e causaria *double free* quando a biblioteca fosse destruída.
  - *Composição × duplicação:* a pilha usa a LSE pela interface pública, reaproveitando código testado; duplicar copiaria o encadeamento e espalharia a manutenção.
- **Evidências de testes:** `make test_m06` -> `M06: todos os testes passaram.`; regressão `make test_missoes` -> M02 a M06 aprovadas; `test_pilha: OK`; AddressSanitizer sem erros nem vazamentos no `test_m06`.
- **Controle de versão:** checkpoint "Checkpoint inicial da instalacao M06" antes de implementar e commit de conclusão da M06 com esta documentação.
- **Próxima ação:** Integrar a pilha ao histórico do MiniPlayer (próxima missão).
## Missão M07 — 27/11 (concluída em 01/12)
- **Integrantes e papéis:** José Henrique da Cruz Costa (Implementação de `player.c`, checkpoint e testes) e André Luís de Souza Justino (Revisão, teste próprio e documentação).
- **Objetivo:** Implementar a navegação anterior/avançar do MiniPlayer com duas instâncias independentes do TAD Pilha da M06.
- **O que implementamos:** `include/player.h` (struct opaca e 6 operações) e `src/player.c`, com `struct player { t_musica *atual; t_pilha *historico; t_pilha *avanco; }` privada; teste próprio `teste_proprio_ciclo_e_heap` em `missoes/M07/test_m07.c`.
- **Decisão técnica e justificativa:** O player usa apenas `pilha_criar`, `pilha_empilhar`, `pilha_desempilhar`, `pilha_topo` e `pilha_destruir`, sem tocar na LSE. Em `anterior`/`avançar`, a ordem é: consultar o topo da origem → empilhar a atual no destino → só então desempilhar a origem e trocar `atual`. Em `reproduzir`, a atual é empilhada no histórico antes de trocar `atual` e de esvaziar o avanço. Assim, se `pilha_empilhar` falhar, retornamos `0` sem nenhuma alteração. As pilhas são destruídas com callback `NULL`, pois as músicas são emprestadas.
- **Problema encontrado e solução:** Como `pilha.h` não expõe `pilha_vazia`, o teste de vazio usa `pilha_topo(...) == NULL`. Isso só é correto porque garantimos o invariante de nunca empilhar `NULL` (a primeira reprodução não empilha a atual nula e `reproduzir` rejeita música `NULL`).
- **Reflexões da missão:**
  - *Por que anterior e avançar custam O(1)?* Cada um faz uma consulta, um empilhamento e um desempilhamento, todos O(1) por operarem no início da LSE.
  - *Por que selecionar outra música pode custar O(k)?* A ramificação descarta o avanço, desempilhando seus k elementos um a um.
  - *Como impedir referências pendentes se a biblioteca excluir uma música?* A biblioteca precisa avisar o player antes de liberar: retirar a música de `atual`, do histórico e do avanço (ou recusar a exclusão enquanto houver referências / usar contagem de referências). Isso fica para missões posteriores; por ora, o chamador não exclui músicas referenciadas.
  - *A mesma música pode aparecer em posições diferentes do histórico?* Sim. Só se evita empilhar a mesma referência consecutivamente (reproduzir a atual é sem efeito); A → B → A deixa A no histórico e como atual. O teste `teste_proprio_ciclo_e_heap` cobre isso (m1 → m2 → m1, com as músicas alocadas no heap).
- **Evidências de testes:** `make test_m07` -> `M07: todos os testes passaram.`; regressão `make test_missoes` -> M02 a M07 aprovadas; AddressSanitizer/UBSan sem erros nem vazamentos no `test_m07`.
- **Controle de versão:** checkpoint "Checkpoint M07: estrutura inicial e implementacao do TAD Player" antes da documentação e commit de conclusão da M07.
- **Próxima ação:** Implementar a fila de reprodução (M08).
## Missão M08 — 30/11 (concluída em 02/12)
- **Integrantes e papéis:** José Henrique da Cruz Costa (Implementação da fila e da otimização da LSE) e André Luís de Souza Justino (Revisão dos invariantes, testes e documentação).
- **Objetivo:** Implementar uma fila FIFO genérica por composição com a LSE e otimizar a inserção no fim para O(1) sem mudar a API.
- **O que implementamos:** `src/fila.c` (`struct fila { t_lse *lista; }` privada, delegando a `lse_criar`, `lse_inserir_fim`, `lse_remover_inicio`, `lse_primeiro` e `lse_destruir`) e o campo privado `t_elem *fim` em `struct lse`, com revisão de todas as operações que alteram a lista.
- **Decisão técnica e justificativa:** Frente = `inicio` e final = `fim`, pois remover no fim seria O(n) mesmo com o ponteiro extra. Fizemos a Etapa A com a LSE original e rodamos os testes antes de otimizar, para separar erros da fila de erros do ponteiro `fim`. Na Etapa B, cada operação foi revisada contra os invariantes (vazia: `inicio == fim == NULL`; um nó: `inicio == fim`; `fim->prox == NULL`).
- **Problema encontrado e solução:** Os casos de risco foram remover o último nó por chave (`fim` passa a ser `ant`), remover o único nó (`fim = NULL` em `lse_remover_inicio`) e inserir ordenado no final em empate (`cam == NULL` → `fim = novo`). Todos foram cobertos pelo teste `lista_mista`. Também corrigimos um `#include <stddef.h>` duplicado em `fila.c`.
- **Reflexões da missão:**
  - *Antes × depois:* enfileirar era O(n) (percurso até o último nó) e passou a O(1); as demais operações mantiveram o custo.
  - *Por que testes não provam complexidade?* Eles só verificam a ordem e os ponteiros; a ausência de laço em `lse_inserir_fim` foi verificada lendo o código.
  - *Custo de manutenção:* o ponteiro `fim` acrescenta um invariante que toda mutação precisa respeitar; por isso a revisão foi feita operação por operação.
- **Evidências de testes:** `make test_m08` -> `M08: testes aprovados` antes e depois da otimização; regressão `make test_missoes` -> M03 a M08 aprovadas; AddressSanitizer/UBSan sem erros nem vazamentos no `test_m08`.
- **Controle de versão:** checkpoint "Checkpoint inicial da instalacao M08"; commits "M08 Etapa A" e "M08 Etapa B"; commit de conclusão com esta documentação.
- **Próxima ação:** Integrar a fila ao controlador do player (M09 — 02/12).

## Missão M09 — 02/12 (concluída em 06/12)
- **Integrantes e papéis:** José Henrique da Cruz Costa (integração da fila em `player.c` e demonstração com a biblioteca) e André Luís de Souza Justino (verificação da missão, checklist e documentação).
- **Objetivo:** Integrar a fila FIFO da M08 ao controlador `player` da M07, mantendo a biblioteca como dona das músicas.
- **O que implementamos:** campo privado `t_fila *fila` em `struct player`; `player_enfileirar`, `player_proxima` e `player_proximo` em `include/player.h`/`src/player.c`; criação com rollback incluindo a fila; destruição da fila com callback `NULL`; `src/demo_m09.c`, que monta uma biblioteca (LSE) e reproduz a simulação do enunciado.
- **Decisão técnica e justificativa:** `player_proximo` reaproveita `player_reproduzir` em vez de duplicar a lógica, herdando o tratamento de "mesma música" e a invalidação do avanço. A ordem consultar → reproduzir → retirar garante atomicidade: a única alocação possível acontece antes de qualquer mudança e a retirada da fila não aloca.
- **Problema encontrado e solução:** Era preciso deixar claro que "avançar" e "próximo" são coisas diferentes. O teste `integracao` confirma isso: após `anterior`, `avancar` volta para `b` pelo avanço e a frente da fila continua sendo `c`. Outro ponto foi o caso de duplicata consecutiva (a, a): a segunda reprodução consome a fila sem empilhar `a` no histórico, por isso `anterior` retorna `0` no teste `limites`.
- **Reflexões da missão:**
  - *Por que reproduzir antes de retirar?* Se retirássemos primeiro e a reprodução falhasse, a música sairia da fila sem tocar e o estado mudaria.
  - *Por que a seleção direta não consome a fila?* A fila é a programação do usuário; escolher uma música manualmente não deve apagar essa programação.
  - *Quem libera as músicas?* Só a biblioteca (`lse_destruir(biblioteca, musica_destruir)`), depois de `player_destruir`. A demonstração mostra a biblioteca com 3 músicas após destruir o player.
- **Verificação (André):** conferidos os itens do `missoes/M09/CHECKLIST.md`, a tabela de simulação (reproduzida pela demo), `make test_m09`, `make test_missoes`, AddressSanitizer/UBSan e Valgrind.
- **Evidências de testes:** `make test_m09` -> `M09: testes aprovados.`; regressão `make test_missoes` -> M02 a M09 aprovadas; ASan/UBSan e Valgrind sem erros nem vazamentos.
- **Controle de versão:** checkpoint antes da instalação da M09; commit "M09: integra fila ao player e adiciona demonstracao com biblioteca" (0814cfb); commit de documentação e checklist.
- **Próxima ação:** Persistência da biblioteca em arquivos (M10).
- **Ajuste no Makefile da M07:** ao colocar a fila dentro do player, a regressão da M07 falhou com `undefined reference to fila_criar`, porque a receita do teste da M07 não ligava `src/fila.c`. Acrescentamos `src/fila.c` e `include/fila.h` em `missoes/M07/Makefile.incremental` (commit 0814cfb). Nenhum assert nem caso de teste foi alterado.
## Missão M10 — 04/12 (concluída em 08/12)
- **Integrantes e papéis:** José Henrique da Cruz Costa (implementação de `persistencia.c`, teste próprio e demonstração em duas execuções) e André Luís de Souza Justino (documentação da missão e verificação de todos os itens do checklist).
- **Objetivo:** Salvar a biblioteca em arquivo textual e reconstruí-la em outra execução, sem gravar ponteiros, nós ou structs binárias e sem alterar as interfaces da LSE e do player.
- **O que implementamos:** `include/persistencia.h` (`biblioteca_salvar` e `biblioteca_carregar`, com `#include "lse.h"`) e `src/persistencia.c`; teste próprio `teste_proprio_bordas` em `missoes/M10/test_m10.c`; `src/demo_m10.c`, com os modos `salvar` e `carregar`; arquivo de exemplo `data/biblioteca.txt`.
- **Decisão técnica e justificativa:** Salvar faz dois percursos com `lse_percorrer`: o primeiro só valida (título e artista com 1 a 79 bytes, sem `;`, CR ou LF; duração não negativa) e o segundo escreve. Assim, um registro inválido é rejeitado **antes** de `fopen(..., "w")`, e o arquivo antigo não é apagado. Como o callback recebe só a carga, usamos um contexto privado (`static FILE *ctx_arquivo` e `static int ctx_erro`), reinicializado a cada chamada; a solução não é reentrante, como o enunciado permite. Carregar lê caractere a caractere com `fgetc`, para detectar linha longa e NUL embutido, e insere com `lse_inserir_fim` (O(1) desde a M08) para preservar a ordem.
- **Problema encontrado e solução:** `strtol` sozinho aceita espaços iniciais (`" 3"`) e para no primeiro caractere inválido (`"1x"`). Por isso, `ler_int` confere antes que o texto tem só sinal opcional e dígitos e, depois, verifica `errno == ERANGE`, consumo integral e o intervalo de `int`. Outro cuidado foi a limpeza em falha: se `lse_inserir_fim` falhar, a música ainda não inserida é destruída; em qualquer erro, o arquivo é fechado e a lista parcial é destruída com `musica_destruir`.
- **Reflexões da missão:**
  - *Por que não gravar a struct com `fwrite`?* O arquivo dependeria de alinhamento, tamanho de `int` e ordem de bytes da máquina, e ponteiros perdem o sentido em outra execução. O formato textual é portável e legível.
  - *Por que fila, histórico e música atual não são salvos?* São estado da sessão e guardam só referências emprestadas; a biblioteca é a única dona das músicas.
  - *Como trocar a biblioteca com segurança?* Carregar a nova primeiro e preparar o novo player; se algo falhar, a sessão antiga fica intacta. Em sucesso, destruir o player antigo antes da biblioteca antiga, pois ele referencia as músicas dela.
  - *Limites do formato:* títulos e artistas não podem conter `;`, CR, LF ou NUL nem passar de 79 bytes; não há cabeçalho nem escape; IDs repetidos são aceitos.
- **Verificação (André):** conferidos todos os itens do `missoes/M10/CHECKLIST.md`, os contratos de `persistencia.h`, os casos inválidos do enunciado, o teste próprio, a demonstração em duas execuções e a regressão `make test_missoes`.
- **Evidências de testes:** `make test_m10` -> `M10: testes passaram`; regressão `make test_missoes` -> M02 a M10 aprovadas; ASan/UBSan (`-fsanitize=address,undefined`, `ASAN_OPTIONS=detect_leaks=1`) em `test_m10`: `M10: testes passaram`, sem erros nem vazamentos; `./build/demo_m10 salvar` seguido de `./build/demo_m10 carregar` recupera as 3 músicas na mesma ordem.
- **Controle de versão:** checkpoint "Checkpoint inicial da instalacao M10" (2d9adcb) antes de instalar o kit; commits "M10: Implementação do arquivo persistencia.h." (8d315fb), "M10: Implementação do arquivo persistencia.c." (26ea20d), "M10: adiciona kit da missao (esquecido no checkpoint)" (34f54ec), "M10: teste proprio e demonstracao de duas execucoes" (7cc26e6), "M10: Checklist atualizados." (3396cae) e commit de documentação.
- **Próxima ação:** Integração e testes finais (M11 — 07/12).

## Missão M11 — 07/12 (concluída em 08/12)
- **Integrantes e papéis:** José Henrique da Cruz Costa (aplicação com menu em `miniplayer.c`, alvo da aplicação no `Makefile`, teste próprio) e André Luís de Souza Justino (verificação do checklist, testes manuais e documentação).
- **Objetivo:** Entregar a versão candidata à apresentação M12: uma aplicação executável que integra biblioteca, player e persistência, sem criar TADs e sem alterar interfaces M01–M10.
- **O que implementamos:** `miniplayer_executar` com menu de 12 opções (cadastrar, listar, localizar por id, reproduzir, enfileirar, estado, próximo, anterior, avançar, salvar, carregar, sair); struct privada `t_sessao` com biblioteca e player; recuperação automática de `data/biblioteca.txt` ao iniciar e salvamento ao sair; troca segura de biblioteca; leitura de entrada com validação; alvo `build/miniplayer` ligando todos os módulos; teste próprio `teste_proprio_sessao_preservada`.
- **Decisão técnica e justificativa:**
  - **Posição em vez de id:** como IDs podem se repetir (o formato M10 preserva duplicatas), escolher a música pelo id seria ambíguo. A posição na lista é única. "Localizar por id" mostra todas as ocorrências e orienta a usar a posição.
  - **Troca de biblioteca em duas fases:** primeiro preparar tudo o que é novo (biblioteca e player); só depois destruir o antigo, player antes da biblioteca. Uma falha no meio libera só o novo e deixa a sessão como estava.
  - **Sem exclusão:** a exclusão é opcional; sem ela, nenhuma referência do player pode ficar pendente.
  - **Arquivo inválido ao iniciar:** a aplicação começa vazia e desliga o salvamento automático, para não sobrescrever um arquivo que o usuário ainda pode corrigir.
- **Problema encontrado e solução:** O alvo antigo da aplicação compilava só `main.c` e `miniplayer.c`; foi trocado por `APP_SRC` com todos os módulos e dependência dos cabeçalhos. A leitura com `fgets` precisava descartar o restante de uma linha longa para não "vazar" para o próximo comando; `ler_linha` consome até o `\n` e trata a entrada como inválida.
- **Reflexões da missão:**
  - *Por que o player novo ao carregar?* O player antigo referencia músicas da biblioteca antiga, que serão liberadas. Manter a fila ou o histórico seria deixar ponteiros pendentes.
  - *Por que fila e histórico não vão para o arquivo?* São estado da sessão, com referências emprestadas; o arquivo guarda só a biblioteca.
  - *Por que destruir o player antes da biblioteca?* Assim nenhuma estrutura viva aponta para músicas já liberadas, mesmo que o player não as acesse ao ser destruído.
- **Verificação (André):** itens do `missoes/M11/CHECKLIST.md`, `make test`, `make test_missoes`, `make test_m11`, `make test_m11_san`, as duas execuções e o teste manual com arquivo inválido, registrados em `docs/evidencias-m11.md`.
- **Evidências de testes:** `make test` -> 4 testes OK; `make test_missoes` -> M02 a M11 aprovadas; `make test_m11` -> `M11: integracao aprovada`; `make test_m11_san` -> sem diagnósticos; duas execuções -> 2ª execução recuperou as 4 músicas na mesma ordem; arquivo inválido -> `Sessao atual preservada`. Detalhes em `docs/evidencias-m11.md` e saída completa em `docs/evidencias/saida-testes-m11.txt`.
- **Controle de versão:** checkpoint "Checkpoint: instalação kit M11" (db54d9b); commits "M11: aplicacao com menu integrando biblioteca, player e persistencia" (41390d5), "M11: teste proprio de sessao preservada e ids duplicados" (a807e24) e commit de documentação.
- **Pendências:** o teste próprio está dentro de `missoes/M11/test_m11.c` (arquivo do kit); avaliar movê-lo para um arquivo separado e restaurar o original. A verificação de memória da M10 foi concluída (ASan/UBSan sem diagnósticos).
- **Próxima ação:** Apresentação M12 (09/12).
