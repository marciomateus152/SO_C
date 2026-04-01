#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define NOME_MAX 32
#define BLOCOS_DISCO 128
#define TAM_BLOCO 256
#define TAM_MAPA (BLOCOS_DISCO / 8)

#define COR_R "\033[31m"
#define COR_G "\033[32m"
#define COR_B "\033[34m"
#define COR_C "\033[36m"
#define COR_Y "\033[33m"
#define NEGRITO "\033[1m"
#define RESET "\033[0m"

typedef enum { T_PASTA, T_ARQUIVO } TipoNo;

typedef struct No {
    char nome[NOME_MAX];
    TipoNo tipo;
    int indice_bloco;
    int tamanho;
    struct No *pai;
    struct No *filho;
    struct No *irmao;
    char data_criacao[20]; // CORRIGIDO: Agora é um array para guardar o texto da hora
} No;

typedef struct {
    No *raiz;
    No *atual;
    unsigned char mapa[TAM_MAPA];
    char disco[BLOCOS_DISCO][TAM_BLOCO];
} NucleoV;

void ligar_bit(unsigned char *m, int n) {
    m[n / 8] |= (unsigned char)(1 << (n % 8));
}

int ler_bit(unsigned char *m, int n) {
    return (m[n / 8] >> (n % 8)) & 1;
}

int achar_bloco_livre(NucleoV *v) {
    for (int i = 0; i < BLOCOS_DISCO; i++) {
        if (!ler_bit(v->mapa, i)) return i;
    }
    return -1;
}

void obter_hora(char *buffer) {
    time_t t = time(NULL);
    struct tm *info = localtime(&t);
    if (info) strftime(buffer, 20, "%H:%M:%S", info);
}

No* criar_no(const char *nome, TipoNo tipo, No *pai) {
    No *novo = (No*)malloc(sizeof(No));
    if (!novo) return NULL;
    memset(novo, 0, sizeof(No));
    strncpy(novo->nome, nome, NOME_MAX - 1);
    novo->tipo = tipo;
    novo->indice_bloco = -1;
    novo->pai = pai;
    obter_hora(novo->data_criacao); // CORRIGIDO: Passando o array corretamente
    return novo;
}

void inserir_no(No *pai, No *filho) {
    if (!pai->filho) {
        pai->filho = filho;
    } else {
        No *aux = pai->filho;
        while (aux->irmao) aux = aux->irmao;
        aux->irmao = filho;
    }
}

void cmd_listar(NucleoV *v) {
    No *aux = v->atual->filho;
    printf(NEGRITO "\nCaminho: %s\n" RESET, v->atual->nome);
    printf("%-15s %-10s %-8s %-8s\n", "NOME", "TIPO", "TAM", "HORA");
    while (aux) {
        printf("%-15s %-10s %-8d %-8s\n", aux->nome, 
               (aux->tipo == T_PASTA ? COR_C "PASTA" RESET : COR_G "ARQ" RESET),
               aux->tamanho, aux->data_criacao);
        aux = aux->irmao;
    }
}

void cmd_tutorial() {
    printf(NEGRITO COR_B "\n=== TUTORIAL DO NUCLEO-V ===\n" RESET);
    printf("Bem-vindo ao Sistema Operacional Virtual Nucleo-V!\n");
    printf("Aqui voce pode gerenciar arquivos e pastas em um sistema de arquivos simulado.\n\n");
    printf(NEGRITO "Comandos disponiveis:\n" RESET);
    printf(COR_G "ajuda" RESET " - Mostra a lista de comandos.\n");
    printf(COR_G "tutorial" RESET " - Mostra este tutorial.\n");
    printf(COR_G "listar" RESET " - Lista os arquivos e pastas no diretorio atual.\n");
    printf(COR_G "pasta <nome>" RESET " - Cria uma nova pasta com o nome especificado.\n");
    printf(COR_G "criar <nome>" RESET " - Cria um novo arquivo com o nome especificado.\n");
    printf(COR_G "escrever <nome>" RESET " - Permite escrever conteudo em um arquivo existente.\n");
    printf(COR_G "ler <nome>" RESET " - Exibe o conteudo de um arquivo.\n");
    printf(COR_G "entrar <nome>" RESET " - Entra em uma pasta (ou '..' para voltar).\n");
    printf(COR_G "mapa" RESET " - Mostra o mapa de ocupacao dos blocos de disco.\n");
    printf(COR_G "sair" RESET " - Sai do programa.\n\n");
    printf(NEGRITO "Exemplos de uso:\n" RESET);
    printf("1. Criar uma pasta chamada 'docs': " COR_Y "pasta docs\n" RESET);
    printf("2. Entrar na pasta 'docs': " COR_Y "entrar docs\n" RESET);
    printf("3. Criar um arquivo 'teste.txt': " COR_Y "criar teste.txt\n" RESET);
    printf("4. Escrever no arquivo: " COR_Y "escrever teste.txt\n" RESET " (depois digite o conteudo)\n");
    printf("5. Ler o arquivo: " COR_Y "ler teste.txt\n" RESET);
    printf("6. Listar o diretorio: " COR_Y "listar\n" RESET);
    printf("7. Voltar ao diretorio pai: " COR_Y "entrar ..\n" RESET);
    printf("\nDica: Use cores para identificar tipos (pastas em ciano, arquivos em verde).\n");
    printf("Divirta-se explorando o sistema de arquivos virtual!\n\n");
}

void mostrar_menu() {
    printf(NEGRITO COR_B "\n=== MENU PRINCIPAL ===\n" RESET);
    printf("Escolha uma opcao digitando o numero correspondente:\n");
    printf("1. Listar arquivos e pastas\n");
    printf("2. Criar pasta\n");
    printf("3. Criar arquivo\n");
    printf("4. Escrever em arquivo\n");
    printf("5. Ler arquivo\n");
    printf("6. Entrar em pasta\n");
    printf("7. Mostrar mapa de disco\n");
    printf("8. Ajuda\n");
    printf("9. Tutorial\n");
    printf("0. Sair\n");
    printf(NEGRITO "Opcao: " RESET);
}

int main() {
    NucleoV *v = (NucleoV *)calloc(1, sizeof(NucleoV));
    if (!v) return 1;

    v->raiz = criar_no("/", T_PASTA, NULL);
    v->atual = v->raiz;

    printf(COR_B NEGRITO "NUCLEO-V: SISTEMA OPERACIONAL VIRTUAL\n" RESET);
    printf("Digite 'tutorial' para ver o guia de uso.\n");

    while (1) {
        mostrar_menu();
        char opcao[10] = {0};
        if (!fgets(opcao, sizeof(opcao), stdin)) break;
        int escolha = atoi(opcao);

        switch (escolha) {
            case 1: // listar
                cmd_listar(v);
                break;
            case 2: { // criar pasta
                printf("Nome da pasta: ");
                char nome[64] = {0};
                if (fgets(nome, sizeof(nome), stdin)) {
                    nome[strcspn(nome, "\n")] = 0;
                    inserir_no(v->atual, criar_no(nome, T_PASTA, v->atual));
                }
                break;
            }
            case 3: { // criar arquivo
                printf("Nome do arquivo: ");
                char nome[64] = {0};
                if (fgets(nome, sizeof(nome), stdin)) {
                    nome[strcspn(nome, "\n")] = 0;
                    int b = achar_bloco_livre(v);
                    if (b != -1) {
                        No *novo = criar_no(nome, T_ARQUIVO, v->atual);
                        novo->indice_bloco = b;
                        ligar_bit(v->mapa, b);
                        inserir_no(v->atual, novo);
                    } else {
                        printf(COR_R "Erro: Disco cheio!\n" RESET);
                    }
                }
                break;
            }
            case 4: { // escrever
                printf("Nome do arquivo: ");
                char nome[64] = {0};
                if (fgets(nome, sizeof(nome), stdin)) {
                    nome[strcspn(nome, "\n")] = 0;
                    No *aux = v->atual->filho;
                    while (aux && strcmp(aux->nome, nome) != 0) aux = aux->irmao;
                    if (aux && aux->tipo == T_ARQUIVO) {
                        printf("Conteudo: ");
                        if (fgets(v->disco[aux->indice_bloco], TAM_BLOCO, stdin)) {
                            v->disco[aux->indice_bloco][strcspn(v->disco[aux->indice_bloco], "\n")] = 0;
                            aux->tamanho = (int)strlen(v->disco[aux->indice_bloco]);
                        }
                    } else {
                        printf(COR_R "Arquivo nao encontrado!\n" RESET);
                    }
                }
                break;
            }
            case 5: { // ler
                printf("Nome do arquivo: ");
                char nome[64] = {0};
                if (fgets(nome, sizeof(nome), stdin)) {
                    nome[strcspn(nome, "\n")] = 0;
                    No *aux = v->atual->filho;
                    while (aux && strcmp(aux->nome, nome) != 0) aux = aux->irmao;
                    if (aux && aux->tipo == T_ARQUIVO) {
                        printf(COR_Y "%s\n" RESET, v->disco[aux->indice_bloco]);
                    } else {
                        printf(COR_R "Arquivo nao encontrado!\n" RESET);
                    }
                }
                break;
            }
            case 6: { // entrar
                printf("Nome da pasta (ou '..' para voltar): ");
                char nome[64] = {0};
                if (fgets(nome, sizeof(nome), stdin)) {
                    nome[strcspn(nome, "\n")] = 0;
                    if (strcmp(nome, "..") == 0) {
                        if (v->atual->pai) v->atual = v->atual->pai;
                    } else {
                        No *aux = v->atual->filho;
                        while (aux) {
                            if (aux->tipo == T_PASTA && strcmp(aux->nome, nome) == 0) {
                                v->atual = aux;
                                break;
                            }
                            aux = aux->irmao;
                        }
                        if (!aux) printf(COR_R "Pasta nao encontrada!\n" RESET);
                    }
                }
                break;
            }
            case 7: // mapa
                for (int i = 0; i < BLOCOS_DISCO; i++) {
                    if (i > 0 && i % 32 == 0) printf("\n");
                    printf("%s", ler_bit(v->mapa, i) ? COR_R "X" RESET : COR_G "." RESET);
                }
                printf("\n");
                break;
            case 8: // ajuda
                printf("Comandos: Use o menu numerado para navegar.\n");
                break;
            case 9: // tutorial
                cmd_tutorial();
                break;
            case 0: // sair
                goto sair;
            default:
                printf(COR_R "Opcao invalida!\n" RESET);
                break;
        }
    }
    sair:

    free(v);
    return 0;
}