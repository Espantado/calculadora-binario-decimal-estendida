# Calculadora Binário / Decimal (versão estendida)

Projeto escrito em **linguagem C** (exercício da disciplina AP2-PC).

## O que o programa faz
Versão estendida da calculadora binário/decimal: além das conversões binário → decimal
e decimal → binário, inclui uma calculadora infixa para avaliar expressões. Tem mais
tratamento de entrada e comentários detalhados que a versão curta.

## Menu principal
1. Converter Binário para Decimal
2. Converter Decimal para Binário
4. Sair

## Como compilar e rodar
```bash
gcc -o binario_estendido calculadora_binario_decimal_v4_estendida.c -lm -llocale
./binario_estendido
```

## Observações
⚠️ Este arquivo **não compila no estado atual**: o laço que procura o ponto decimal
na função `converteBinarioParaDouble` perdeu o cabeçalho do `for` (linha ~101), o que
gera o erro `break statement not within loop or switch` e desalinha as chaves
posteriores. Corrigindo o cabeçalho do laço, o restante do código funciona.
