# Checklist M10
- [X] Criar módulo persistencia sem expor nós da LSE.
- [X] Validar registros antes de salvar; verificar escrita e fechamento.
- [X] Carregar preservando ordem, campos e duplicatas.
- [X] Rejeitar arquivos inválidos e liberar lista parcial.
- [X] Demonstrar duas execuções e manter propriedade das músicas.
- [X] Executar testes M10 e regressão; acrescentar teste próprio.
- [X] Atualizar documentação e commit.

Verificação: André Luís de Souza Justino — 08/12/2026.
- `make test_m10` → `M10: testes passaram`; `make test_missoes` → M02–M10 aprovadas.
- Teste próprio `teste_proprio_bordas`: id negativo, duração 0, título de 79 bytes, `INT_MAX`, sinal `+` aceito, espaço rejeitado e título vazio sem apagar o arquivo.
- Demonstração: `./build/demo_m10 salvar` e, em outra execução, `./build/demo_m10 carregar` recuperam as 3 músicas na mesma ordem.
- Falhas de alocação e de escrita tardia: verificadas por inspeção (limpeza da lista parcial e retorno 0), pois o kit não as simula.
- Documentação atualizada: README, `docs/arquitetura.md`, `docs/contratos.md`, `docs/diario-de-bordo.md` e `docs/relatorio-testes.md`.
