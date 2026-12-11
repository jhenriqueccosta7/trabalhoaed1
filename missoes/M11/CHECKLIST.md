# Checklist M11
- [X] Aplicação executável com biblioteca, navegação e fila
- [X] Regressão M01–M10 e integração M11
- [X] Teste próprio com caso limite
- [X] Persistência em duas execuções
- [X] Arquivo inválido preserva sessão
- [X] Sanitizadores executados; resultados registrados
- [X] Player destruído antes da biblioteca
- [X] README e quatro documentos atualizados
- [X] Commit e ensaio M12

Observações:
- Aplicação: `make` gera `build/miniplayer`, com menu de 12 opções (cadastrar, listar, localizar por id, reproduzir, enfileirar, estado, próximo, anterior, avançar, salvar, carregar e sair). O alvo liga `main`, `miniplayer`, `player`, `pilha`, `fila`, `lse`, `musica` e `persistencia`.
- IDs duplicados: localizar por id mostra todas as ocorrências; reproduzir e enfileirar escolhem a música pela posição na biblioteca.
- Teste próprio `teste_proprio_sessao_preservada`: arquivo com linha inválida não altera biblioteca nem player; duas músicas com o mesmo id são preservadas na ordem ao salvar e carregar.
- Carregar: nova biblioteca e novo player são preparados antes de destruir os antigos; em falha, a sessão é preservada.
- Memória: o player é destruído antes da biblioteca ao sair e ao trocar de biblioteca; o player nunca libera músicas.
- Documentação: README, `docs/arquitetura.md`, `docs/contratos.md`, `docs/diario-de-bordo.md`, `docs/relatorio-testes.md` e `docs/evidencias-m11.md`.

Resultados (commit testado 9d7badf; Ubuntu 24.04, gcc 13.3.0, GNU Make 4.3):
- `make test` → `test_musica`, `test_lse`, `test_pilha` e `test_fila` OK.
- `make test_missoes` → M02 a M11 aprovadas; `make test_m11` → `M11: integracao aprovada`.
- `make test_m11_san` → aprovado, sem diagnósticos do ASan, UBSan ou LeakSanitizer. A aplicação também foi compilada com sanitizadores e executou o cenário obrigatório e as cargas de arquivo sem diagnósticos.
- Duas execuções: a 1ª cadastrou uma 4ª música e salvou ao sair; a 2ª recuperou as 4 músicas na mesma ordem, com player vazio.
- Arquivo inválido pelo menu: `Sessao atual preservada`; música atual, próxima da fila e biblioteca iguais antes e depois.
- Saída completa: `docs/evidencias/saida-testes-m11.txt`; tabela em `docs/evidencias-m11.md`.
