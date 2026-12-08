# MiniPlayer — ICC002 (2026/2)
Projeto integrador progressivo, em duplas, em C. Gerenciador de biblioteca musical com reprodução **simulada** (não toca áudio).

Dupla: José Henrique da Cruz Costa e André Luís de Souza Justino.

## Estado atual (M11 — versão candidata à M12)
A aplicação integra biblioteca (LSE), player (pilha de histórico, pilha de avanço e fila) e persistência em arquivo texto, com menu textual. Não há TADs novos desde a M10; as interfaces M01–M10 foram preservadas.

## Compilação e execução
```bash
make                    # gera build/miniplayer
./build/miniplayer      # menu interativo
./build/miniplayer < roteiro.txt   # roteiro de comandos (uma entrada por linha)
```
Requisitos: GCC, Make e terminal Linux (C11).

## Menu
| Opção | Ação |
|---|---|
| 1 | Cadastrar música (id, título, artista, duração) no fim da biblioteca |
| 2 | Listar biblioteca com a **posição** de cada música |
| 3 | Localizar por id (mostra todas as ocorrências) |
| 4 | Reproduzir (escolha por posição) |
| 5 | Enfileirar (escolha por posição) |
| 6 | Estado: música atual e próxima da fila |
| 7 | Próximo: consome a fila |
| 8 | Anterior: volta pelo histórico |
| 9 | Avançar: refaz o que foi desfeito com "anterior" |
| 10 | Salvar biblioteca em `data/biblioteca.txt` |
| 11 | Carregar biblioteca de um arquivo (Enter = `data/biblioteca.txt`) |
| 0 | Sair (salva antes e libera a memória) |

- **IDs duplicados:** são permitidos. A busca por id lista todas as ocorrências com a posição; para reproduzir ou enfileirar, a música é escolhida pela **posição** na biblioteca, que é única.
- **Persistência:** ao iniciar, se `data/biblioteca.txt` existir e for válido, a biblioteca é recuperada; ao sair, é salva. Se o arquivo estiver inválido na inicialização, a aplicação começa vazia e **não** o sobrescreve ao sair (só se o usuário usar a opção 10).
- **Carregar:** a nova biblioteca e um player novo são preparados antes de substituir os antigos. Se o arquivo for inválido, a sessão atual é preservada. Fila e histórico não são persistidos.
- **Exclusão de músicas:** não é oferecida (opcional no enunciado), o que garante que nenhuma referência do player fique pendente.
- **Atenção:** `data/biblioteca.txt` é versionado. Executar a aplicação e sair grava nesse arquivo; para restaurar o exemplo, use `git checkout -- data/biblioteca.txt`.

## Testes
```bash
make test            # testes unitários (musica, lse, pilha, fila)
make test_missoes    # regressão de todas as missões instaladas (M02–M11)
make test_m11        # integração M11 (cenário A, B, C + teste próprio)
make test_m11_san    # integração M11 com AddressSanitizer e UBSan
```
Não executar `test_m11` e `test_m11_san` ao mesmo tempo: os dois usam o mesmo arquivo temporário em `build/`. Os testes exigem asserts ativos (não compilar com `NDEBUG`).

## Contratos de memória
- `void *carga` é genérico; a lista não conhece `t_musica`.
- A lista possui os nós, **não** as cargas, salvo quando `lse_destruir` recebe callback destruidor.
- Remover devolve a carga e libera apenas o nó.
- Pilha e fila reutilizam `lse_*`, sem manipular `t_elem`.
- A biblioteca possui as músicas; atual, histórico, avanço e fila só as referenciam (empréstimo).
- O player é destruído **antes** da biblioteca.

## Documentação
- `docs/arquitetura.md`: módulos, dependências e decisões por missão.
- `docs/contratos.md`: contratos de cada função e da aplicação.
- `docs/diario-de-bordo.md`: registro de cada missão.
- `docs/relatorio-testes.md`: casos de teste, casos-limite e memória.
- `docs/evidencias-m11.md`: evidências da M11 e roteiro de demonstração da M12.

Ver também `GUIA_ESTUDANTE.md`.
