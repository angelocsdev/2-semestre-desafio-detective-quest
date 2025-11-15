#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// -------------------------------
//          STRUCT SALA
// -------------------------------
typedef struct Sala {
    char nome[50];
    struct Sala *esquerda;
    struct Sala *direita;
} Sala;

// -------------------------------
//     criarSala()
// Cria dinamicamente um nó da
// árvore contendo o nome do cômodo
// -------------------------------
Sala* criarSala(const char* nome) {
    Sala* nova = (Sala*) malloc(sizeof(Sala));
    if (nova == NULL) {
        printf("Erro ao alocar memoria.\n");
        exit(1);
    }

    strcpy(nova->nome, nome);
    nova->esquerda = NULL;
    nova->direita = NULL;

    return nova;
}

// -------------------------------
//     explorarSalas()
// Permite que o jogador navegue
// interativamente pela mansão
// -------------------------------
void explorarSalas(Sala* salaAtual) {
    char escolha;

    while (salaAtual != NULL) {
        printf("\nVocê está na: **%s**\n", salaAtual->nome);

        // Verifica se é folha
        if (salaAtual->esquerda == NULL && salaAtual->direita == NULL) {
            printf("\nVocê chegou ao fim deste caminho. Não há mais portas.\n");
            return;
        }

        printf("Escolha um caminho:\n");
        if (salaAtual->esquerda != NULL) printf("  (e) Ir para %s\n", salaAtual->esquerda->nome);
        if (salaAtual->direita != NULL) printf("  (d) Ir para %s\n", salaAtual->direita->nome);
        printf("  (s) Sair da exploração\n");
        printf("Sua escolha: ");
        scanf(" %c", &escolha);

        if (escolha == 'e' || escolha == 'E') {
            if (salaAtual->esquerda != NULL) {
                salaAtual = salaAtual->esquerda;
            } else {
                printf("Não há caminho à esquerda!\n");
            }
        }
        else if (escolha == 'd' || escolha == 'D') {
            if (salaAtual->direita != NULL) {
                salaAtual = salaAtual->direita;
            } else {
                printf("Não há caminho à direita!\n");
            }
        }
        else if (escolha == 's' || escolha == 'S') {
            printf("\nExploração encerrada.\n");
            return;
        }
        else {
            printf("Opção inválida! Tente novamente.\n");
        }
    }
}

// -------------------------------
//     main()
// Monta manualmente a árvore
// binária que representa o mapa
// -------------------------------
int main() {

    // ----------- Construção da Mansão (árvore binária) -----------

    // Raiz
    Sala* hall = criarSala("Hall de Entrada");

    // Nível 1
    hall->esquerda = criarSala("Sala de Estar");
    hall->direita  = criarSala("Sala de Jantar");

    // Nível 2 – lado esquerdo
    hall->esquerda->esquerda = criarSala("Biblioteca");
    hall->esquerda->direita  = criarSala("Escritório");

    // Nível 2 – lado direito
    hall->direita->esquerda = criarSala("Cozinha");
    hall->direita->direita  = criarSala("Jardim Interno");

    // ----------- Início da exploração -----------
    printf("======= DETECTIVE QUEST =======\n");
    printf("Explore a mansão e tente encontrar pistas.\n\n");

    explorarSalas(hall);

    printf("\nObrigado por jogar!\n");

    return 0;
}
