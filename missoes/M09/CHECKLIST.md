# Checklist M09

- [X] Checkpoint Git
- [X] Fila privada no player
- [X] Criação e destruição completas
- [X] FIFO e navegação independentes
- [X] Duplicatas e fila vazia
- [X] Falha de reprodução preserva fila
- [X] Testes M09 e regressão
- [X] Demonstração com biblioteca
- [X] Documentação e commit

Verificação: André Luís de Souza Justino — 06/12/2026.
- `make test_m09` → `M09: testes aprovados.`; `make test_missoes` → M02–M09 aprovadas.
- ASan/UBSan limpo em `test_m09`; Valgrind sem vazamentos em `demo_m09`.
- Falha de reprodução: verificada por inspeção (ordem consultar → reproduzir → retirar), pois o kit não simula falha de alocação.
