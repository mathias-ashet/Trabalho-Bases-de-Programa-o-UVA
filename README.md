# Sistema de Pedidos de uma Lanchonete

Programa em C que simula, pelo terminal, o atendimento de uma lanchonete: mostra o cardápio, registra pedidos, calcula o total e gera um relatório de vendas.

## Contexto

- **Disciplina:** Bases de Programação
- **Curso:** Engenharia de Software
- **Instituição:** Universidade Veiga de Almeida (UVA)

## Problema que o sistema resolve

Anotar pedidos e somar valores manualmente pode gerar erros no atendimento. O sistema organiza os itens de cada pedido, calcula os valores automaticamente e acompanha o que foi vendido.

## Funcionalidades

| Opção | Funcionalidade | O que faz |
|---|---|---|
| 1 | Mostrar cardápio | Lista o código, o nome e o preço dos produtos. |
| 2 | Realizar pedido | Adiciona itens e quantidades a um novo pedido. |
| 3 | Calcular total | Mostra o valor total do pedido atual. |
| 4 | Consultar pedido | Mostra os itens, os subtotais e o total. |
| 5 | Relatório de vendas | Mostra as unidades vendidas, o total vendido e o produto mais vendido. |
| 0 | Sair | Encerra o programa. |

## Cardápio

| Código | Produto | Preço |
|---|---|---|
| 1 | Hambúrguer | R$ 18,00 |
| 2 | X-Burger | R$ 22,00 |
| 3 | Batata frita | R$ 12,00 |
| 4 | Refrigerante | R$ 7,00 |
| 5 | Suco | R$ 8,00 |

## Regras do sistema

- Cada pedido aceita até 99 unidades de cada produto.
- Entradas inválidas (letras, números decimais ou valores fora do intervalo permitido) são recusadas, e o programa solicita uma nova entrada.
- Ao iniciar um novo pedido, o pedido anterior é substituído, mas continua sendo contabilizado no relatório de vendas.
- Em caso de empate no produto mais vendido, aparece aquele que vem primeiro no cardápio.
- Antes do primeiro pedido, as opções 3, 4 e 5 mostram um aviso de que ainda não há pedido ou venda registrada.
- Os dados não são salvos: ao fechar o programa, as informações sobre os pedidos e as vendas são apagadas.

## Conceitos de programação utilizados

- Tipos de dados (`int`, `float` e `char`).
- Constantes com `#define`.
- Operadores aritméticos, relacionais e lógicos.
- Estruturas condicionais (`if`, `else if`, `else` e `switch-case`).
- Estruturas de repetição (`for`, `while` e `do-while`).
- Vetores.
- Funções com protótipos, parâmetros e retorno.
- Validação de entrada de dados.

No código, os comentários identificados com `REQ:` indicam onde os requisitos do trabalho foram utilizados.

## Como executar

O programa pode ser executado em compiladores online, como o OneCompiler e o Programiz, sem necessidade de instalar um compilador.

### Execução no OneCompiler

1. Acesse o [OneCompiler para C](https://onecompiler.com/c).
2. Apague o código de exemplo.
3. Abra o arquivo `lanchonete_2.0.c` deste repositório e copie seu conteúdo.
4. Cole o código no editor.
5. No campo `STDIN`, insira as respostas que seriam digitadas durante a execução, colocando um valor por linha.
6. Clique em **Run** para executar o programa.

Como as respostas são enviadas de uma vez, elas não aparecem na tela junto às perguntas.

### Exemplo de entrada

Para realizar um pedido de 2 X-Burgers e 1 refrigerante, consultar o pedido e encerrar o programa:

```text
2
2
2
S
4
1
N
4
0
```

## Exemplo de uso

Pedido de 2 X-Burgers e 1 refrigerante:

```text
===== LANCHONETE =====
1 - Mostrar cardapio
2 - Realizar pedido
3 - Calcular total
4 - Consultar pedido
5 - Relatorio de vendas
0 - Sair

Escolha uma opcao: 2

===== CARDAPIO =====
1 - Hamburguer - R$ 18,00
2 - X-Burger - R$ 22,00
3 - Batata frita - R$ 12,00
4 - Refrigerante - R$ 7,00
5 - Suco - R$ 8,00

Codigo do produto (1 a 5): 2
Quantidade (1 a 99): 2
Item adicionado ao pedido.

Deseja adicionar outro item? (S/N): S

Codigo do produto (1 a 5): 4
Quantidade (1 a 99): 1
Item adicionado ao pedido.

Deseja adicionar outro item? (S/N): N

Pedido registrado!

===== LANCHONETE =====
Escolha uma opcao: 4

RESUMO DO PEDIDO

X-Burger: 2 unidades - R$ 44,00
Refrigerante: 1 unidade - R$ 7,00

TOTAL: R$ 51,00
```

## Autores

- Emerson Silas Leite de Azevedo - [@emersonsilas01-prog](https://github.com/emersonsilas01-prog)
- Daniel de Sales Alves - [@sales0-engprod](https://github.com/sales0-engprod)
- Lucy Zhao - [@itslucyz](https://github.com/itslucyz)
- Matheus Araújo Machado - [@mathias-ashet](https://github.com/mathias-ashet)
- Miguel Simões Leal - [@imsimoes7](https://github.com/imsimoes7)
