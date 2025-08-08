#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define TAM 8

char tabuleiro[TAM][TAM];

// Inicializa o tabuleiro com '.'
void inicializar_tabuleiro() {
    for (int i = 0; i < TAM; i++) {
        for (int j = 0; j < TAM; j++) {
            tabuleiro[i][j] = '.';
        }
    }
}

// Imprime o tabuleiro no terminal
void imprimir_tabuleiro() {
    printf("\n   1 2 3 4 5 6 7 8\n");
    for (int i = 0; i < TAM; i++) {
        printf("%d  ", i + 1);
        for (int j = 0; j < TAM; j++) {
            printf("%c ", tabuleiro[i][j]);
        }
        printf("\n");
    }
}

// Verifica se a posição está dentro do tabuleiro
bool dentro(int x, int y) {
    return x >= 0 && x < TAM && y >= 0 && y < TAM;
}

// Marca posição válida com '*'
void marcar(int x, int y) {
    if (dentro(x, y)) tabuleiro[x][y] = '*';
}

// Movimentos das peças
void movimentos_bispo(int x, int y) {
    for (int i = 1; i < TAM; i++) {
        marcar(x + i, y + i);
        marcar(x - i, y + i);
        marcar(x + i, y - i);
        marcar(x - i, y - i);
    }
}

void movimentos_torre(int x, int y) {
    for (int i = 0; i < TAM; i++) {
        if (i != x) marcar(i, y);
        if (i != y) marcar(x, i);
    }
}

void movimentos_rainha(int x, int y) {
    movimentos_torre(x, y);
    movimentos_bispo(x, y);
}

void movimentos_cavalo(int x, int y) {
    int dx[] = {2, 2, -2, -2, 1, 1, -1, -1};
    int dy[] = {1, -1, 1, -1, 2, -2, 2, -2};

    for (int i = 0; i < 8; i++) {
        marcar(x + dx[i], y + dy[i]);
    }
}

// Executa o movimento da peça escolhida
void executar_movimento(char peca, int x, int y) {
    switch (peca) {
        case 'B': movimentos_bispo(x, y); break;
        case 'T': movimentos_torre(x, y); break;
        case 'R': movimentos_rainha(x, y); break;
        case 'C': movimentos_cavalo(x, y); break;
        default: printf("Peça inválida!\n"); break;
    }
}

int main() {
    int linha, coluna;
    char peca;

    printf("=== MateCheck - Sistema de Jogo de Xadrez ===\n");
    printf("Peças disponíveis: B = Bispo | T = Torre | R = Rainha | C = Cavalo\n");

    // Entrada da peça
    printf("Escolha a peça (B/T/R/C): ");
    scanf(" %c", &peca);

    // Entrada da posição
    printf("Digite a linha (1 a 8): ");
    scanf("%d", &linha);
    printf("Digite a coluna (1 a 8): ");
    scanf("%d", &coluna);

    linha--; // Ajuste para índice 0
    coluna--;

    if (!dentro(linha, coluna)) {
        printf("Posição inválida!\n");
        return 1;
    }

    // Inicializa tabuleiro e marca posição da peça
    inicializar_tabuleiro();
    tabuleiro[linha][coluna] = peca;

    // Executa movimento
    executar_movimento(peca, linha, coluna);

    // Imprime resultado
    imprimir_tabuleiro();
    printf("\nLegenda: %c = Peça | * = Movimento válido\n", peca);

    return 0;
}