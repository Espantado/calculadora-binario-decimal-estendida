#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>
#define MAX_BITS 64

void binarioParaDecimal(void);
void decimalParaBinario(void);
void calculadoraInfixa(void);
double converteBinarioParaDouble(const char *bin);
void converteDoubleParaBinario(double num, char *resultado);
double calculaPotencia(double base, int expoente);
void limpaBuffer(void);

int main(void) {
    setlocale(LC_ALL, "Portuguese");
    int opcao;
    int continuar = 1;
    char resposta[10];
    while (continuar) {
        printf("\n CALCULADORA BINARIO / DECIMAL \n");
        printf("1. Converter Binario para Decimal\n");
        printf("2. Converter Decimal para Binario\n");
        printf("3. Calculadora Infixa (Expressão)\n");
        printf("4. Sair\n");
        printf("Escolha uma operação: ");

        if (scanf("%d", &opcao) != 1) {
            printf("Entrada invalida.\n");
            break;
        }
        limpaBuffer();

        switch (opcao) {
            case 1:
                binarioParaDecimal();
                break;
            case 2:
                decimalParaBinario();
                break;
            case 3:
                calculadoraInfixa();
                break;
            case 4:
                continuar = 0;
                break;
            default:
                printf("Opção invalida!\n");
        }
        if (continuar && opcao >= 1 && opcao <= 3) {
            int respostaValida = 0;

            while (!respostaValida) {
                printf("\nDeseja realizar outra operação? (Sim / Não): ");

                if (scanf("%9s", resposta) != 1) {
                    continuar = 0;
                    break;
                }
                limpaBuffer();

                if (strcasecmp(resposta, "Sim") == 0 || strcasecmp(resposta, "S") == 0) {
                    continuar = 1;
                    respostaValida = 1;
                }
                else if (strcasecmp(resposta, "Não") == 0 || strcasecmp(resposta, "Nao") == 0 || strcasecmp(resposta, "N") == 0) {
                    continuar = 0;
                    respostaValida = 1;
                }
                else {
                    printf("Entrada invalida. Por favor, responda com Sim ou Não.\n");
                }
            }
        }
    }

    printf("Programa encerrado.\n");
    return 0;
}

// muda binario para decimal //
void binarioParaDecimal(void) {
    char bin[MAX_BITS];
    double res;
    printf("Digite o numero em binario (ex: 10.11 ou 1101): \n");
    scanf("%s", bin);
    limpaBuffer();

    res = converteBinarioParaDouble(bin);
    printf("Resultado em Decimal: %0.f\n", res);
}
double converteBinarioParaDouble(const char *bin) {
    double parteInteira = 0.0;
    double parteFracionaria = 0.0;
    double divisor = 2.0;
    int sinal = 1;
    int i = 0;
    int ponto = -1;

    if (bin[0] == '-') {
        sinal = -1;
        i = 1;
    }
     if (bin[i] == '.') {
            ponto = i;
            break;
        }
        i++;
    }

    // reseta i para o inicio do numero. //
    i = (sinal == -1) ? 1 : 0;

    // pprocessa parte inteira. //
    if (ponto == -1) {
        while (bin[i] != '\0') {
            parteInteira = parteInteira * 2.0 + (bin[i] - '0');
            i++;
        }
    } else {
        while (i < ponto) {
            parteInteira = parteInteira * 2.0 + (bin[i] - '0');
            i++;
        }
        // processa parte fracionaria. //
        i = ponto + 1;
        while (bin[i] != '\0') {
            parteFracionaria += (bin[i] - '0') / divisor;
            divisor *= 2.0;
            i++;
        }
    }

    return sinal * (parteInteira + parteFracionaria);
}

// muda decimal para binario. //
void decimalParaBinario(void) {
    double num;
    char resultado[MAX_BITS * 2];
    printf("Digite o numero em decimal (ex: 25.75): \n");
    if (scanf("%lf", &num) != 1) {
        printf("Entrada invalida.\n");
        limpaBuffer();
        return;
    }
    limpaBuffer();

    converteDoubleParaBinario(num, resultado);
    printf("Resultado em Binario: %s\n", resultado);
}

void converteDoubleParaBinario(double num, char *resultado) {
    char intStr[MAX_BITS];
    char fracStr[MAX_BITS];
    long parteInt;
    double parteFrac;
    int i = 0, j, k;
    int ehNegativo = 0;

    if (num < 0) {
        ehNegativo = 1;
        num = -num;
    }

    parteInt = (long)num;
    parteFrac = num - parteInt;

    // muda parte inteira (divisões sucessivas). //
    if (parteInt == 0) {
        intStr[i++] = '0';
    } else {
        while (parteInt > 0) {
            intStr[i++] = (parteInt % 2) + '0';
            parteInt /= 2;
        }
    }
    intStr[i] = '0';

    // inverte a string da parte inteira. //
    k = 0;
    if (ehNegativo) {
        resultado[k++] = '-';
    }
    for (j = i - 1; j >= 0; j--) {
        resultado[k++] = intStr[j];
    }

    // muda parte fracionaria (multiplicações sucessivas). //
    if (parteFrac > 0.0) {
        resultado[k++] = '.';
        i = 0;
        while (parteFrac > 0.0 && i < 15) {
            parteFrac *= 2.0;
            if (parteFrac >= 1.0) {
                fracStr[i++] = '1';
                parteFrac -= 1.0;
            } else {
                fracStr[i++] = '0';
            }
        }
        fracStr[i] = '\0';

        for (j = 0; j < i; j++) {
            resultado[k++] = fracStr[j];
        }
    }
    resultado[k] = '\0';
}

    // encontra o ponto fracionario, se houver //
    while (bin[i] != '\0') {
        if (bin[i] == '.') {
            ponto = i;
            break;
        }
        i++;
    }

    // reseta i para o inicio do numero. //
    i = (sinal == -1) ? 1 : 0;

    // pprocessa parte inteira. //
    if (ponto == -1) {
        while (bin[i] != '\0') {
            parteInteira = parteInteira * 2.0 + (bin[i] - '0');
            i++;
        }
    } else {
        while (i < ponto) {
            parteInteira = parteInteira * 2.0 + (bin[i] - '0');
            i++;
        }
        // processa parte fracionaria. //
        i = ponto + 1;
        while (bin[i] != '\0') {
            parteFracionaria += (bin[i] - '0') / divisor;
            divisor *= 2.0;
            i++;
        }
    }

    return sinal * (parteInteira + parteFracionaria);
}
/ muda decimal para binario. //
void decimalParaBinario(void) {
    double num;
    char resultado[MAX_BITS * 2];
    printf("Digite o numero em decimal (ex: 25.75): \n");
    if (scanf("%lf", &num) != 1) {
        printf("Entrada invalida.\n");
        limpaBuffer();
        return;
    }
    limpaBuffer();

    converteDoubleParaBinario(num, resultado);
    printf("Resultado em Binario: %s\n", resultado);
}

void converteDoubleParaBinario(double num, char *resultado) {
    char intStr[MAX_BITS];
    char fracStr[MAX_BITS];
    long parteInt;
    double parteFrac;
    int i = 0, j, k;
    int ehNegativo = 0;

    if (num < 0) {
        ehNegativo = 1;
        num = -num;
    }

    parteInt = (long)num;
    parteFrac = num - parteInt;

    // muda parte inteira (divisões sucessivas). //
    if (parteInt == 0) {
        intStr[i++] = '0';
    } else {
        while (parteInt > 0) {
            intStr[i++] = (parteInt % 2) + '0';
            parteInt /= 2;
        }
    }
    intStr[i] = '0';

    // inverte a string da parte inteira. //
    k = 0;
    if (ehNegativo) {
        resultado[k++] = '-';
    }
    for (j = i - 1; j >= 0; j--) {
        resultado[k++] = intStr[j];
    }

    // muda parte fracionaria (multiplicações sucessivas). //
    if (parteFrac > 0.0) {
        resultado[k++] = '.';
        i = 0;
        while (parteFrac > 0.0 && i < 15) {
            parteFrac *= 2.0;
            if (parteFrac >= 1.0) {
                fracStr[i++] = '1';
                parteFrac -= 1.0;
            } else {
                fracStr[i++] = '0';
            }
        }
        fracStr[i] = '\0';

        for (j = 0; j < i; j++) {
            resultado[k++] = fracStr[j];
        }
    }
    resultado[k] = '\0';
}

    // encontra o ponto fracionario, se houver //
    while (bin[i] != '\0') {
        if (bin[i] == '.') {
            ponto = i;
            break;
        }
        i++;
    }

    // reseta i para o inicio do numero. //
    i = (sinal == -1) ? 1 : 0;

    // pprocessa parte inteira. //
    if (ponto == -1) {
        while (bin[i] != '\0') {
            parteInteira = parteInteira * 2.0 + (bin[i] - '0');
            i++;
        }
    } else {
        while (i < ponto) {
            parteInteira = parteInteira * 2.0 + (bin[i] - '0');
            i++;
        }
        // processa parte fracionaria. //
        i = ponto + 1;
        while (bin[i] != '\0') {
            parteFracionaria += (bin[i] - '0') / divisor;
            divisor *= 2.0;
            i++;
        }
    }

    return sinal * (parteInteira + parteFracionaria);
}

// muda decimal para binario. //
void decimalParaBinario(void) {
    double num;
    char resultado[MAX_BITS * 2];
    printf("Digite o numero em decimal (ex: 25.75): \n");
    if (scanf("%lf", &num) != 1) {
        printf("Entrada invalida.\n");
        limpaBuffer();
        return;
    }
    limpaBuffer();

    converteDoubleParaBinario(num, resultado);
    printf("Resultado em Binario: %s\n", resultado);
}

void converteDoubleParaBinario(double num, char *resultado) {
    char intStr[MAX_BITS];
    char fracStr[MAX_BITS];
    long parteInt;
    double parteFrac;
    int i = 0, j, k;
    int ehNegativo = 0;

    if (num < 0) {
        ehNegativo = 1;
        num = -num;
    }

    parteInt = (long)num;
    parteFrac = num - parteInt;

    // muda parte inteira (divisões sucessivas). //
    if (parteInt == 0) {
        intStr[i++] = '0';
    } else {
        while (parteInt > 0) {
            intStr[i++] = (parteInt % 2) + '0';
            parteInt /= 2;
        }
    }
    intStr[i] = '0';

    // inverte a string da parte inteira. //
    k = 0;
    if (ehNegativo) {
        resultado[k++] = '-';
    }
    for (j = i - 1; j >= 0; j--) {
        resultado[k++] = intStr[j];
    }

    // muda parte fracionaria (multiplicações sucessivas). //
    if (parteFrac > 0.0) {
        resultado[k++] = '.';
        i = 0;
        while (parteFrac > 0.0 && i < 15) {
            parteFrac *= 2.0;
            if (parteFrac >= 1.0) {
                fracStr[i++] = '1';
                parteFrac -= 1.0;
            } else {
                fracStr[i++] = '0';
            }
        }
        fracStr[i] = '\0';

        for (j = 0; j < i; j++) {
            resultado[k++] = fracStr[j];
        }
    }
    resultado[k] = '\0';
}

// calculadora infixa //
void calculadoraInfixa(void) {
    double val1, val2, res = 0.0;
    char op[10];
    int valido = 1;

    printf("Insira a operação matematica desejada (Qualquer uma das 4 operação básicas. \n");
    printf ("Valor a ser calculado: ");
    if (scanf("%lf s% lf", &val1, op, &val2) != 3) {
        printf("Formato de expressão invalido.\n");
        limpaBuffer();
        return;
    }
    limpaBuffer();

    if (strcmp(op, "+") == 0) {
        res = val1 + val2;
    } else if (strcmp(op, "-") == 0) {
        res = val1 - val2;
    } else if (strcmp(op, "*") == 0) {
        res = val1 * val2;
    } else if (strcmp(op, "/") == 0) {
        if (val2 != 0.0) {
            res = val1 / val2;
        } else {
            printf("Erro: Divisão por zero.\n");
            valido = 0;
        }
    } else if (strcmp(op, "div") == 0) {
        if ((long)val2 != 0) {
            res = (double)((long)val1 / (long)val2);
        } else {
            printf("Erro: Divisão inteira por zero.\n");
            valido = 0;
        }
    } else if (strcmp(op, "^") == 0) {
        res = calculaPotencia(val1, (int)val2);
    } else {
        printf("Operador '%s' nao reconhecido.\n", op);
        valido = 0;
    }

    if (valido) {
        char binRes[MAX_BITS * 2];
        printf("\nRESULTADO \n");
        printf("Decimal: %g\n", res);
        converteDoubleParaBinario(res, binRes);
        printf("Binario: %s\n", binRes);
    }
}
    double v1, v2, res = 0.0;
    char op[10];

    printf("Insira a operacao (ex: 11 %% 50 ou 2 + 2): ");

    // Para ler o caractere '%' no scanf, usamos "%%" no formato
    if (scanf("%lf %s %lf", &v1, op, &v2) != 3) {
        printf("Formato de expressao invalido.\n");
        limpaBuffer();
        return;
    }
    limpaBuffer();

    // Lógica para os operadores incluindo %
    if (strcmp(op, "+") == 0) {
        res = v1 + v2;
    } else if (strcmp(op, "-") == 0) {
        res = v1 - v2;
    } else if (strcmp(op, "*") == 0) {
        res = v1 * v2;
    } else if (strcmp(op, "/") == 0) {
        res = (v2 != 0) ? v1 / v2 : 0;
    } else if (strcmp(op, "%") == 0) {
        // Cálculo de porcentagem: (v1 / 100) * v2
        res = (v1 / 100.0) * v2;
    } else {
        printf("Operador '%s' nao reconhecido.\n", op);
        return;
    }

    char binRes[MAX_BITS * 2];
    printf("\nRESULTADO (Decimal): %g\n", res);
    converteDoubleParaBinario(res, binRes);
    printf("Resultado (Binario): %s\n", binRes);
}
double calculaPotencia(double base, int expoente) {
    double resultado = 1.0;
    int i;
    int expAbs = (expoente < 0) ? -expoente : expoente;

    for (i = 0; i < expAbs; i++) {
        resultado *= base;
    }

    if (expoente < 0) {
        return 1.0 / resultado;
    }
    return resultado;
}

// limpar o buffer de entrada. //
void limpaBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}
