# MiniPlayer — M11: Integração e testes finais

ICC002 | 07/12/2026 | Duplas | 100 minutos

## Desafio
Entregar uma versão candidata à apresentação M12 (09/12). Não criar novos TADs. Integrar biblioteca, player e persistência em uma aplicação executável, com menu textual ou roteiro de comandos. A reprodução é simulada. Preservar interfaces e contratos M01–M10.

## Funcionalidades mínimas
- Cadastrar e listar músicas; localizar música por chave (documentar como distinguir IDs duplicados).
- Selecionar música, consultar atual, enfileirar, consultar próxima, consumir fila, anterior e avançar.
- Salvar e carregar biblioteca no formato M10; demonstrar recuperação em outra execução.
- Tratar entradas inválidas, estruturas vazias e falhas sem encerrar abruptamente.
- Não excluir músicas referenciadas. Exclusão na aplicação é opcional; se oferecida, garantir segurança das referências.

## Integração e memória
Biblioteca possui músicas; player apenas empresta referências. Pilha e fila compõem LSE; nós são privados. Ao carregar, preparar nova biblioteca e novo player vazio antes de substituir os antigos. Em falha, preservar a sessão. Destruir player antes da biblioteca. A fila e o histórico não são persistidos. Manter a ordem e duplicatas no arquivo M10. Não alterar testes anteriores para obter aprovação.

## Oficina (100 minutos)
| Tempo | Atividade |
|---|---|
| 10 | Checkpoint e diagnóstico: compilar e executar testes existentes |
| 25 | Integrar aplicação e revisar propriedade de memória |
| 25 | Executar teste M11 e corrigir falhas; escrever teste próprio |
| 20 | Testar sistema em duas execuções e verificar memória |
| 15 | Consolidar documentação e ensaiar demonstração |
| 5 | Commit e registro de pendências |

## Cenário de integração obrigatório
Usar músicas A, B, C. Reproduzir A; enfileirar B, C; próximo → B; anterior → A; próxima continua C; avançar → B; anterior → A; próximo → C; avançar falha; fila vazia. Salvar biblioteca; destruir player e biblioteca; carregar novamente; conferir campos e ordem; criar player vazio. O teste fornecido verifica esse fluxo pelas APIs, não pelo menu. Execute também um cenário manual com arquivo inválido e confirme que a sessão permanece intacta.

## Execução
```bash
make
make test
make test_m11
make test_missoes
make test_m11_san
```
O último alvo compila o teste de integração com AddressSanitizer e UndefinedBehaviorSanitizer. Não prova ausência de todos os defeitos. Para os demais testes, recompilar com instrumentação quando possível. Não desabilitar asserts. Se o Makefile principal não incluir os incrementos, usar `make -f missoes/M11/Makefile.incremental test_m11` e executar as missões anteriores separadamente. Atualizar o alvo da aplicação para ligar todos os módulos necessários.

## Evidências e entrega
Atualizar README, docs/arquitetura.md, docs/contratos.md, docs/diario-de-bordo.md e docs/relatorio-testes.md. Registrar comandos, esperado, obtido, status, falhas e correções; incluir pelo menos um teste próprio e evidência de duas execuções. Registrar limitações reais, sem inventar resultados. Entregar commit identificável com código, testes e documentação; não incluir binários ou arquivos temporários.


