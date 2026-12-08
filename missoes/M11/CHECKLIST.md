# Checklist M11
- [X] Aplicação executável com biblioteca, navegação e fila
- [ ] Regressão M01–M10 e integração M11
- [X] Teste próprio com caso limite
- [ ] Persistência em duas execuções
- [ ] Arquivo inválido preserva sessão
- [ ] Sanitizadores executados; resultados registrados
- [X] Player destruído antes da biblioteca
- [X] README e quatro documentos atualizados
- [ ] Commit e ensaio M12

Observações:
- Aplicação: `make` gera `build/miniplayer`, com menu de 12 opções (cadastrar, listar, localizar por id, reproduzir, enfileirar, estado, próximo, anterior, avançar, salvar, carregar e sair). O alvo liga `main`, `miniplayer`, `player`, `pilha`, `fila`, `lse`, `musica` e `persistencia`.
- IDs duplicados: localizar por id mostra todas as ocorrências; reproduzir e enfileirar escolhem a música pela posição na biblioteca.
- Teste próprio `teste_proprio_sessao_preservada`: arquivo com linha inválida não altera biblioteca nem player; duas músicas com o mesmo id são preservadas na ordem ao salvar e carregar.
- Carregar: nova biblioteca e novo player são preparados antes de destruir os antigos; em falha, a sessão é preservada.
- Memória: o player é destruído antes da biblioteca ao sair e ao trocar de biblioteca; o player nunca libera músicas.
- Documentação: README, `docs/arquitetura.md`, `docs/contratos.md`, `docs/diario-de-bordo.md`, `docs/relatorio-testes.md` e `docs/evidencias-m11.md`.
