#include <stdio.h>
#include <string.h>

#define MAX_TERRITORIOS 5

/* 
  Estrutura que representa um território.
  - nome: nome do território (até 29 caracteres + '\0')
  - cor: cor do exército (até 9 caracteres + '\0')
  - tropas: quantidade de tropas (inteiro)
*/
struct Territorio {
    char nome[30];
    char cor[10];
    int tropas;
};

/* 
 Função para limpar o buffer de entrada (descarta até o newline).
 Útil após leituras com scanf para evitar que caracteres residuais
 atrapalhem leituras seguintes.
*/
void limparBufferEntrada() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int main(void) {
    struct Territorio territorios[MAX_TERRITORIOS];
    int i;

    printf("=============================================\n");
    printf("  SISTEMA DE CADASTRO DE TERRITORIOS\n");
    printf("  Cadastro de %d territorios\n", MAX_TERRITORIOS);
    printf("=============================================\n\n");

    /* Laço de entrada para cadastrar os 5 territórios */
    for (i = 0; i < MAX_TERRITORIOS; i++) {
        printf("Cadastro do Territorio %d\n", i + 1);

        /* Leitura do nome: usa scanset para permitir espaços até o '\n' */
        printf("Digite o nome (max 29 caracteres): ");
        /* " %29[^\n]" -> o espaço inicial consome whitespace pendente */
        if (scanf(" %29[^\n]", territorios[i].nome) != 1) {
            /* caso improvável de falha, seta string vazia */
            strcpy(territorios[i].nome, "");
        }
        limparBufferEntrada(); /* descarta o '\n' que ficou no buffer */

        /* Leitura da cor do exército: cor geralmente é uma palavra */
        printf("Digite a cor do exercito (max 9 caracteres): ");
        if (scanf(" %9s", territorios[i].cor) != 1) {
            strcpy(territorios[i].cor, "");
        }
        limparBufferEntrada();

        /* Leitura e validação da quantidade de tropas (deve ser >= 0) */
        do {
            printf("Digite a quantidade de tropas (numero inteiro >= 0): ");
            if (scanf("%d", &territorios[i].tropas) != 1) {
                /* entrada inválida: limpa buffer e marca tropas com -1 para repetir */
                limparBufferEntrada();
                territorios[i].tropas = -1;
                printf("Entrada inválida. Por favor digite um número inteiro.\n");
            } else if (territorios[i].tropas < 0) {
                /* número negativo não é aceitável */
                limparBufferEntrada();
                printf("Quantidade inválida. Informe um número maior ou igual a 0.\n");
            } else {
                /* leitura válida */
                limparBufferEntrada();
                break;
            }
        } while (1);

        printf("-> Territorio %d cadastrado com sucesso!\n\n", i + 1);
    }

    /* Exibição dos dados de todos os territórios cadastrados */
    printf("\n=============================================\n");
    printf("  LISTA DE TERRITORIOS CADASTRADOS\n");
    printf("=============================================\n");

    for (i = 0; i < MAX_TERRITORIOS; i++) {
        printf("Territorio %d\n", i + 1);
        printf("  Nome : %s\n", territorios[i].nome);
        printf("  Cor  : %s\n", territorios[i].cor);
        printf("  Tropas: %d\n", territorios[i].tropas);
        printf("---------------------------------------------\n");
    }

    printf("Fim do programa.\n");
    return 0;
}