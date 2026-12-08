# Evidências M11
Dupla: José Henrique da Cruz Costa e André Luís de Souza Justino | Commit testado: 9d7badf | Ambiente: Ubuntu 24.04, gcc 13.3.0, GNU Make 4.3

| Caso/comando | Esperado | Obtido | Status | Evidência |
|---|---|---|---|---|
| make test | aprovação (`test_musica`, `test_lse`, `test_pilha`, `test_fila`) | `test_musica: OK`, `test_lse: OK`, `test_pilha: OK`, `test_fila: OK` | passou | [saida-testes-m11.txt](evidencias/saida-testes-m11.txt) |
| make test_missoes | aprovação (M02–M11) | M02 a M11 aprovadas; última linha `M11: integracao aprovada` | passou | [saida-testes-m11.txt](evidencias/saida-testes-m11.txt) |
| make test_m11 | aprovação (`M11: integracao aprovada`) | `M11: integracao aprovada` | passou | [saida-testes-m11.txt](evidencias/saida-testes-m11.txt) |
| make test_m11_san | sem diagnósticos (ASan/UBSan/LeakSanitizer) | `M11: integracao aprovada`, nenhum diagnóstico | passou | [saida-testes-m11.txt](evidencias/saida-testes-m11.txt) |
| duas execuções | biblioteca recuperada | execução 1 cadastrou a 4ª música e salvou; execução 2: `Biblioteca recuperada de data/biblioteca.txt (4 musicas)`, mesma ordem e campos; `Atual: (nenhuma)` | passou | [saida-testes-m11.txt](evidencias/saida-testes-m11.txt) |
| arquivo inválido | sessão preservada | `Sessao atual preservada`; antes e depois: `Atual: Aquarela \| Proxima na fila: Asa Branca`, 3 músicas | passou | [saida-testes-m11.txt](evidencias/saida-testes-m11.txt) |
| teste próprio (`teste_proprio_sessao_preservada`, em `test_m11`) | carga de arquivo com linha inválida devolve `NULL` sem alterar biblioteca nem player; duas músicas com id 7 voltam do arquivo na mesma ordem | executado dentro de `make test_m11` (sem falha de assert) e em `make test_m11_san` (sem diagnósticos) | passou | [saida-testes-m11.txt](evidencias/saida-testes-m11.txt) |
| cenário obrigatório pelo menu | B, A, próxima C, B, A, C, avançar falha, fila vazia | Asa Branca, Aquarela, próxima Construcao, Asa Branca, Aquarela, Construcao, `Nada para avancar.`, `Fila vazia: nada para tocar.` | passou | [saida-testes-m11.txt](evidencias/saida-testes-m11.txt) |

## Comandos executados
Saída completa de todos os comandos abaixo: [`docs/evidencias/saida-testes-m11.txt`](evidencias/saida-testes-m11.txt).

A partir da raiz do projeto, um comando por vez (`test_m11` e `test_m11_san` usam o mesmo arquivo temporário em `build/`).

```bash
make clean && make
make test
make test_missoes
make test_m11
make test_m11_san
```

### Duas execuções (persistência)
```bash
cp data/biblioteca.txt build/biblioteca_backup.txt     # guardar o exemplo
# Execução 1: cadastra a 4ª música e sai (opção 0 salva)
printf '1\n4\nGarota de Ipanema\nTom Jobim\n300\n2\n0\n' | ./build/miniplayer
# Execução 2: novo processo, só lista
printf '2\n6\n0\n' | ./build/miniplayer
cp build/biblioteca_backup.txt data/biblioteca.txt     # restaurar o exemplo
```
Esperado na 2ª execução: "Biblioteca recuperada de data/biblioteca.txt (4 musicas)", as 4 músicas na mesma ordem e "Atual: (nenhuma) | Proxima na fila: (nenhuma)".

### Arquivo inválido (sessão preservada)
```bash
printf '1;A;B;1\nlinha invalida\n' > build/invalido.txt
printf '4\n1\n5\n2\n6\n11\nbuild/invalido.txt\n6\n2\n0\n' | ./build/miniplayer
```
Esperado: antes e depois da opção 11, "Atual: Aquarela | Proxima na fila: Asa Branca", com a mesma lista de 3 músicas. Entre as duas, a mensagem "ERRO: nao foi possivel carregar build/invalido.txt. Sessao atual preservada."

### Cenário obrigatório pelo menu (A = Aquarela, B = Asa Branca, C = Construcao)
```bash
printf '4\n1\n5\n2\n5\n3\n7\n8\n6\n9\n8\n7\n9\n7\n0\n' | ./build/miniplayer
```
| Entrada | Ação | Atual esperada | Próxima esperada |
|---|---|---|---|
| 4, 1 | reproduzir A | Aquarela | (nenhuma) |
| 5, 2 / 5, 3 | enfileirar B, C | Aquarela | Asa Branca |
| 7 | próximo | Asa Branca | Construcao |
| 8 | anterior | Aquarela | Construcao |
| 6 | estado | Aquarela | Construcao |
| 9 | avançar | Asa Branca | Construcao |
| 8 | anterior | Aquarela | Construcao |
| 7 | próximo | Construcao | (nenhuma) |
| 9 | avançar | "Nada para avancar." / Construcao | (nenhuma) |
| 7 | próximo | "Fila vazia: nada para tocar." / Construcao | (nenhuma) |

### Memória da aplicação
```bash
gcc -std=c11 -g -fsanitize=address,undefined -Iinclude src/main.c src/miniplayer.c src/player.c src/pilha.c src/fila.c src/lse.c src/musica.c src/persistencia.c -o build/asan_app
printf '4\n1\n5\n2\n5\n3\n7\n8\n6\n9\n8\n7\n9\n7\n11\nbuild/invalido.txt\n11\n\n0\n' | ASAN_OPTIONS=detect_leaks=1 ./build/asan_app
```
Resultado: cenário, carga inválida (sessão preservada) e carga do arquivo padrão (3 músicas, player reiniciado) sem nenhum diagnóstico do ASan, UBSan ou LeakSanitizer; código de saída 0.

### Entradas inválidas no menu
```bash
printf 'abc\n42\n4\n0\n1\n9\nT;x\n' | ./build/miniplayer
printf '1\n9\nTit\nArt\n-5\n' | ./build/miniplayer
```
Resultado: `Opcao invalida.` (abc e 42), `Posicao invalida.` (posição 0), `Entrada invalida: cadastro cancelado.` (título com `;` e duração negativa); o fim da entrada encerra com `Ate logo!`, sem erro.

## Defeitos e correções
| Defeito | Como apareceu | Correção | Commit |
|---|---|---|---|
| Alvo da aplicação compilava só `main.c` e `miniplayer.c` | não ligava player, pilha, fila, LSE, música e persistência | `APP_SRC` com todos os módulos e dependência de `include/*.h` | 41390d5 |

## Limitações e pendências
- O teste próprio foi acrescentado dentro de `missoes/M11/test_m11.c` (arquivo do kit), sem remover nem enfraquecer nenhum assert original. Pendência: movê-lo para um arquivo separado e restaurar o original do kit.
- Salvar (opção 10 e saída) sempre grava em `data/biblioteca.txt`, mesmo que a biblioteca tenha vindo de outro arquivo.
- `data/biblioteca.txt` é versionado; executar a aplicação altera esse arquivo (restaurar com `git checkout -- data/biblioteca.txt`).
- A mensagem de apresentação ainda mostra o texto da M01.
- `src/demo_m09.c` e `src/demo_m10.c` não têm alvo no `Makefile` (eram compilados manualmente).
- Exclusão de músicas não é oferecida (opcional no enunciado).
- Falhas de alocação não são simuladas pelos testes; o tratamento foi verificado por análise do código.
- Os sanitizadores não provam ausência de todos os defeitos; o LeakSanitizer não funciona em todos os ambientes (por exemplo, macOS).

## Roteiro de demonstração M12
1. **Arquitetura (1 min):** mostrar a tabela de módulos em `docs/arquitetura.md`. Biblioteca (LSE) dona das músicas; player com duas pilhas e uma fila só com referências; persistência só da biblioteca.
2. **Testes (1 min):** `make test_missoes` e `make test_m11_san` ao vivo.
3. **Aplicação (3 min):** `./build/miniplayer`. Mostrar a biblioteca recuperada, listar (2), localizar um id (3) e, se quiser, cadastrar uma música com id repetido para mostrar a escolha por posição.
4. **Cenário obrigatório (2 min):** opções 4, 5, 5, 7, 8, 6, 9, 8, 7, 9, 7 (tabela acima), explicando histórico, avanço e fila.
5. **Arquivo inválido (1 min):** opção 11 com `build/invalido.txt`, depois opção 6 mostrando o mesmo estado.
6. **Duas execuções (1 min):** sair (0), abrir de novo e listar.
7. **Perguntas prováveis:** por que o player é destruído antes da biblioteca; por que fila e histórico não são salvos; por que o player é recriado ao carregar; como os IDs duplicados são distinguidos; por que `proximo` esvazia o avanço.
