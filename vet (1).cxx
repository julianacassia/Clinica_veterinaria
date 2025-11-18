#include <stdio.h>
#include <string.h>

typedef struct {
    char nomeAnimal[40];
    char motivo[60];
    float peso;
} Atendimento;

void limpaBuffer();
void ler_string(char *str, int tamanho);
int tamanho(FILE *arq);
void cadastrar(FILE *arq);
void consultar(FILE *arq);

int main() {
    FILE *arq;
    int op;

    arq = fopen("clinica_vet.bin", "r+b");
    if (arq == NULL) {
        arq = fopen("clinica_vet.bin", "w+b");
        if (arq == NULL) {
            printf("Erro ao abrir o arquivo!\n");
            return 1;
        }
    }

    do {
        printf("\n====== CLÍNICA VETERINÁRIA ======\n");
        printf("1 - Registrar atendimento\n");
        printf("2 - Consultar atendimento\n");
        printf("3 - Quantidade de registros\n");
        printf("0 - Sair\n");
        printf("Escolha: ");
        scanf("%d", &op);
        limpaBuffer();

        switch (op) {
            case 1:
                cadastrar(arq);
                break;
            case 2:
                consultar(arq);
                break;
            case 3:
                printf("Total de atendimentos: %d\n", tamanho(arq));
                break;
        }

    } while (op != 0);

    fclose(arq);
    return 0;
}

void limpaBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void ler_string(char *str, int tamanho) {
    fgets(str, tamanho, stdin);
    str[strcspn(str, "\n")] = '\0'; 
}

int tamanho(FILE *arq) {
    fseek(arq, 0, SEEK_END);
    long bytes = ftell(arq);
    return bytes / sizeof(Atendimento);
}

void cadastrar(FILE *arq) {
    Atendimento A;

    printf("Nome do animal: ");
    ler_string(A.nomeAnimal, 40);

    printf("Motivo da consulta: ");
    ler_string(A.motivo, 60);

    printf("Peso (kg): ");
    scanf("%f", &A.peso);
    limpaBuffer();

    fseek(arq, 0, SEEK_END);
    fwrite(&A, sizeof(Atendimento), 1, arq);

    printf("\n🐶 Atendimento registrado com sucesso!\n");
}

void consultar(FILE *arq) {
    int pos;
    Atendimento A;

    printf("Digite o índice do atendimento: ");
    scanf("%d", &pos);
    limpaBuffer();

    if (pos < 0 || pos >= tamanho(arq)) {
        printf("Índice inválido!\n");
        return;
    }

    fseek(arq, pos * sizeof(Atendimento), SEEK_SET);
    fread(&A, sizeof(Atendimento), 1, arq);

    printf("\n=== Atendimento %d ===\n", pos);
    printf("Animal: %s\n", A.nomeAnimal);
    printf("Motivo: %s\n", A.motivo);
    printf("Peso: %.2f kg\n", A.peso);
}