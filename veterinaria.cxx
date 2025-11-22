#include <stdio.h>
#include <string.h>

typedef struct {
    char nomeAnimal[40];
    char motivo[60];
    float peso;
    int status;  
} Atendimento;


void limpaBuffer();
void ler_string(char *str, int tamanho);
int tamanho(FILE *arq);
void cadastrar(FILE *arq);
void consultar(FILE *arq);
void excluir_por_indice(FILE *arq);
void excluir_por_nome(FILE *arq);
void gerar_txt(FILE *arq);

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
        printf("4 - Excluir atendimento (por índice)\n");
        printf("5 - Excluir atendimento (por nome do animal)\n");
        printf("6 - Gerar relatório TXT \n");
        printf("0 - Sair\n");
        printf("Escolha: ");
        scanf("%d", &op);
        limpaBuffer();

        switch (op) {
            case 1: cadastrar(arq); break;
            case 2: consultar(arq); break;
            case 3: printf("Total de atendimentos: %d\n", tamanho(arq)); break;
            case 4: excluir_por_indice(arq); break;
            case 5: excluir_por_nome(arq); break;
            case 6: gerar_txt(arq); break;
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

    A.status = 1; 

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
    printf("Status: %s\n", A.status == 1 ? "ATIVO" : "EXCLUIDO");
}

void excluir_por_indice(FILE *arq) {
    int pos, total = tamanho(arq);

    printf("Índice a excluir: ");
    scanf("%d", &pos);
    limpaBuffer();

    if (pos < 0 || pos >= total) {
        printf("Índice inválido!\n");
        return;
    }

    Atendimento A;

    fseek(arq, pos * sizeof(Atendimento), SEEK_SET);
    fread(&A, sizeof(Atendimento), 1, arq);

    A.status = 0;

    fseek(arq, pos * sizeof(Atendimento), SEEK_SET);
    fwrite(&A, sizeof(Atendimento), 1, arq);

    printf("Atendimento marcado como EXCLUIDO!\n");
}

void excluir_por_nome(FILE *arq) {
    char nome[40];
    int total = tamanho(arq);
    int removidos = 0;

    printf("Digite o nome do animal: ");
    ler_string(nome, 40);

    Atendimento A;

    for (int i = 0; i < total; i++) {
        fseek(arq, i * sizeof(Atendimento), SEEK_SET);
        fread(&A, sizeof(Atendimento), 1, arq);

        if (strcmp(A.nomeAnimal, nome) == 0) {
            A.status = 0;
            fseek(arq, i * sizeof(Atendimento), SEEK_SET);
            fwrite(&A, sizeof(Atendimento), 1, arq);
            removidos++;
        }
    }

    if (removidos == 0)
        printf("Nenhum animal encontrado.\n");
    else
        printf("%d atendimento(s) marcado(s) como EXCLUIDO!\n", removidos);
}

void gerar_txt(FILE *arq) {
    FILE *txt = fopen("relatorio_atendimentos.txt", "w");
    if (txt == NULL) {
        printf("Erro ao criar arquivo TXT!\n");
        return;
    }

    int total = tamanho(arq);
    Atendimento A;

    fprintf(txt, "RELATÓRIO COMPLETO DE ATENDIMENTOS\n\n");
    fprintf(txt, "COD   %-20s %-30s %-8s %-10s\n",
            "ANIMAL", "MOTIVO", "PESO", "STATUS");
    fprintf(txt, "--------------------------------------------------------------------------\n");

    for (int i = 0; i < total; i++) {
        fseek(arq, i * sizeof(Atendimento), SEEK_SET);
        fread(&A, sizeof(Atendimento), 1, arq);

        fprintf(txt,
            "%03d   %-20s %-30s %-8.2f %-10s\n",
            i + 1,
            A.nomeAnimal,
            A.motivo,
            A.peso,
            A.status == 1 ? "ATIVO" : "EXCLUIDO"
        );
    }

    fclose(txt);
    printf("Relatório gerado: relatorio_atendimentos.txt\n");
}