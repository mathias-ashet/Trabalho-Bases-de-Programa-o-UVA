/* Sistema de Gerenciamento de Pedidos de uma Lanchonete - Bases de Programacao
   Simula o atendimento de uma lanchonete no terminal: cardapio, pedidos,
   total, resumo e relatorio de vendas.
   Compilar: gcc lanchonete.c -o lanchonete
   Dica: procure por "REQ:" para ver onde cada requisito foi usado. */

#include <stdio.h>
#include <stdlib.h>   /* exit */

#define TOTAL_PRODUTOS 5   /* REQ: constantes (#define) */
#define QTD_MAXIMA 99      /* maximo de unidades de um produto em um pedido */

void  limparBuffer(void);
int   lerInteiro(void);
int   lerNoIntervalo(int minimo, int maximo);
char  lerSimNao(void);
void  mostrarMenu(void);
void  imprimirNomeProduto(int indice);
void  imprimirValor(float valor);
void  mostrarCardapio(float precos[]);
float calcularTotal(float precos[], int quantidades[]);
void  realizarPedido(float precos[], int pedido[], int vendidas[]);
void  mostrarTotal(float precos[], int pedido[], int pedidoFeito);
void  mostrarResumo(float precos[], int pedido[], int pedidoFeito);
void  mostrarRelatorio(float precos[], int vendidas[], int pedidoFeito);


int main(void) {
    /* REQ: tipos int e float; vetores (a mesma posicao e o mesmo produto) */
    float precos[TOTAL_PRODUTOS] = {18.00, 22.00, 12.00, 7.00, 8.00};
    int pedido[TOTAL_PRODUTOS] = {0};     /* unidades do pedido atual */
    int vendidas[TOTAL_PRODUTOS] = {0};   /* unidades vendidas em todos os pedidos */
    int pedidoFeito = 0;                  /* vira 1 depois do primeiro pedido */
    int opcao;

    /* REQ: menu repetido ate a opcao 0 (do-while) */
    do {
        mostrarMenu();
        opcao = lerInteiro();

        /* REQ: switch-case; a main so chama as funcoes */
        switch (opcao) {
            case 1:
                mostrarCardapio(precos);
                break;
            case 2:
                realizarPedido(precos, pedido, vendidas);
                pedidoFeito = 1;
                break;
            case 3:
                mostrarTotal(precos, pedido, pedidoFeito);
                break;
            case 4:
                mostrarResumo(precos, pedido, pedidoFeito);
                break;
            case 5:
                mostrarRelatorio(precos, vendidas, pedidoFeito);
                break;
            case 0:
                printf("\nEncerrando o programa. Ate logo!\n");
                break;
            default:
                printf("\nOpcao inexistente! Escolha de 0 a 5.\n");
                break;
        }
    } while (opcao != 0);   /* so a opcao 0 encerra o programa */

    return 0;
}


/* Descarta o que sobrou digitado ate o Enter. */
void limparBuffer(void) {
    int c;   /* int porque getchar pode devolver EOF (fim da entrada) */

    c = getchar();
    /* REQ: while, operador relacional (!=) e logico (&&) */
    while (c != '\n' && c != EOF) {
        c = getchar();
    }
}

/* Le um inteiro: so aceita um numero seguido de Enter.
   "abc", "2abc" e "2.5" sao recusados e a leitura se repete. */
int lerInteiro(void) {
    int numero;
    char resto;   /* caractere logo depois do numero: deve ser o Enter */
    int lidos;    /* quantos itens o scanf conseguiu ler */

    /* REQ: scanf e validacao. O 9 limita o numero a 9 caracteres (nao estoura o int) */
    lidos = scanf("%9d%c", &numero, &resto);
    while (lidos != 2 || resto != '\n') {
        if (lidos == EOF) {
            /* teclado fechado (Ctrl+Z/Ctrl+D): encerra para nao repetir sem fim */
            printf("\nEntrada encerrada. Finalizando o programa.\n");
            exit(0);
        }
        printf("Entrada invalida! Digite apenas numeros inteiros: ");
        limparBuffer();
        lidos = scanf("%9d%c", &numero, &resto);
    }
    return numero;
}

/* Pede um inteiro ate ele ficar entre minimo e maximo. */
/* REQ: parametros passados por valor e operador || */
int lerNoIntervalo(int minimo, int maximo) {
    int numero;

    numero = lerInteiro();
    while (numero < minimo || numero > maximo) {
        printf("Valor invalido! Digite um numero de %d a %d: ", minimo, maximo);
        numero = lerInteiro();
    }
    return numero;
}

/* Le S ou N (maiuscula ou minuscula) e devolve sempre 'S' ou 'N'. */
char lerSimNao(void) {
    char letra;
    char resposta = 'N';
    int valido = 0;

    /* REQ: tipo char, operador ! e if / else if / else */
    while (!valido) {
        if (scanf(" %c", &letra) == EOF) {
            printf("\nEntrada encerrada. Finalizando o programa.\n");
            exit(0);
        }
        limparBuffer();

        if (letra == 'S' || letra == 's') {
            resposta = 'S';
            valido = 1;
        } else if (letra == 'N' || letra == 'n') {
            resposta = 'N';
            valido = 1;
        } else {
            printf("Digite S ou N: ");
        }
    }
    return resposta;
}

void mostrarMenu(void) {
    printf("\n===== LANCHONETE =====\n");
    printf("1 - Mostrar cardapio\n");
    printf("2 - Realizar pedido\n");
    printf("3 - Calcular total\n");
    printf("4 - Consultar pedido\n");
    printf("5 - Relatorio de vendas\n");
    printf("0 - Sair\n");
    printf("Escolha uma opcao: ");
}

/* Imprime o nome do produto da posicao "indice".
   Os nomes ficam aqui, e nao em um vetor de textos. */
void imprimirNomeProduto(int indice) {
    /* REQ: switch-case */
    switch (indice) {
        case 0: printf("Hamburguer"); break;
        case 1: printf("X-Burger"); break;
        case 2: printf("Batata frita"); break;
        case 3: printf("Refrigerante"); break;
        case 4: printf("Suco"); break;
        default: printf("Produto desconhecido"); break;
    }
}

/* Imprime o valor no formato R$ 36,00 (o printf com %.2f escreveria ponto). */
void imprimirValor(float valor) {
    /* REQ: operadores aritmeticos e valor monetario formatado */
    int centavos = valor * 100 + 0.5;   /* valor em centavos (o 0.5 arredonda) */

    printf("R$ %d,%02d", centavos / 100, centavos % 100);   /* %02d escreve 2 digitos */
}

void mostrarCardapio(float precos[]) {
    int i;

    printf("\n===== CARDAPIO =====\n");
    /* REQ: for e vetor (exibicao) */
    for (i = 0; i < TOTAL_PRODUTOS; i++) {
        printf("%d - ", i + 1);
        imprimirNomeProduto(i);
        printf(" - ");
        imprimirValor(precos[i]);
        printf("\n");
    }
}

/* Soma preco x quantidade de cada produto (pedido atual ou vendas). */
/* REQ: funcao com retorno e vetor (processamento) */
float calcularTotal(float precos[], int quantidades[]) {
    int i;
    float total = 0;

    for (i = 0; i < TOTAL_PRODUTOS; i++) {
        total = total + precos[i] * quantidades[i];
    }
    return total;
}

/* Opcao 2: monta um pedido item por item. */
void realizarPedido(float precos[], int pedido[], int vendidas[]) {
    int i;
    int codigo;
    int indice;
    int disponivel;   /* quantas unidades ainda cabem deste produto neste pedido */
    int quantidade;
    char resposta;

    /* novo pedido: zera so o pedido atual.
       O vetor vendidas guarda todos os pedidos e nunca e zerado. */
    for (i = 0; i < TOTAL_PRODUTOS; i++) {
        pedido[i] = 0;
    }

    mostrarCardapio(precos);

    /* REQ: do-while, if-else e vetores (leitura das quantidades) */
    do {
        printf("\nCodigo do produto (1 a %d): ", TOTAL_PRODUTOS);
        codigo = lerNoIntervalo(1, TOTAL_PRODUTOS);
        indice = codigo - 1;

        disponivel = QTD_MAXIMA - pedido[indice];
        if (disponivel <= 0) {
            printf("Limite de %d unidades deste produto ja atingido neste pedido.\n", QTD_MAXIMA);
        } else {
            printf("Quantidade (1 a %d): ", disponivel);
            quantidade = lerNoIntervalo(1, disponivel);
            pedido[indice] = pedido[indice] + quantidade;
            vendidas[indice] = vendidas[indice] + quantidade;
            printf("Item adicionado ao pedido.\n");
        }

        printf("Deseja adicionar outro item? (S/N): ");
        resposta = lerSimNao();
    } while (resposta == 'S');

    printf("\nPedido registrado!\n");
}

/* Opcao 3: total do pedido atual. */
void mostrarTotal(float precos[], int pedido[], int pedidoFeito) {
    /* REQ: operador ! e if-else */
    if (!pedidoFeito) {
        printf("\nNenhum pedido realizado ainda.\n");
    } else {
        printf("\nTotal do pedido: ");
        imprimirValor(calcularTotal(precos, pedido));
        printf("\n");
    }
}

/* Opcao 4: resumo do pedido atual. */
void mostrarResumo(float precos[], int pedido[], int pedidoFeito) {
    int i;

    if (!pedidoFeito) {
        printf("\nNenhum pedido realizado ainda.\n");
    } else {
        printf("\nRESUMO DO PEDIDO\n\n");
        for (i = 0; i < TOTAL_PRODUTOS; i++) {
            /* REQ: if e if-else (mostra so o que foi pedido; unidade ou unidades) */
            if (pedido[i] > 0) {
                imprimirNomeProduto(i);
                printf(": %d ", pedido[i]);
                if (pedido[i] == 1) {
                    printf("unidade");
                } else {
                    printf("unidades");
                }
                printf(" - ");
                imprimirValor(precos[i] * pedido[i]);
                printf("\n");
            }
        }
        printf("\nTOTAL: ");
        imprimirValor(calcularTotal(precos, pedido));
        printf("\n");
    }
}

/* Opcao 5: vendas de todos os pedidos feitos desde que o programa abriu. */
void mostrarRelatorio(float precos[], int vendidas[], int pedidoFeito) {
    int i;
    int maior;         /* maior quantidade vendida de um produto */
    int indiceMaior;   /* posicao do produto mais vendido */

    if (!pedidoFeito) {
        printf("\nNenhuma venda registrada ainda.\n");
    } else {
        printf("\nRELATORIO DE VENDAS\n\n");
        printf("Unidades vendidas:\n");
        for (i = 0; i < TOTAL_PRODUTOS; i++) {
            imprimirNomeProduto(i);
            printf(": %d\n", vendidas[i]);
        }

        /* so troca quando aparece um maior: em caso de empate, vale o primeiro */
        maior = vendidas[0];
        indiceMaior = 0;
        for (i = 1; i < TOTAL_PRODUTOS; i++) {
            if (vendidas[i] > maior) {
                maior = vendidas[i];
                indiceMaior = i;
            }
        }

        printf("\nTotal vendido: ");
        imprimirValor(calcularTotal(precos, vendidas));
        printf("\nProduto mais vendido: ");
        imprimirNomeProduto(indiceMaior);
        printf(" (quantidade vendida: %d)\n", maior);
    }
}
