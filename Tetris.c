#include <stdio.h>
#include <stdlib.h>

#define ROWS 20
#define COLS 10

// ---- Tipos de Tetramino ----
// Cada peça do Tetris é representada por uma matriz 4x4
typedef struct {
    int shape[4][4];   // formato da peça
    int x, y;          // posição no tabuleiro
} Tetramino;

// ---- Tabuleiro ----
typedef struct {
    int grid[ROWS][COLS];  // 0 = vazio, 1 = ocupado
} Board;

// ---- Estado geral do jogo ----
typedef struct {
    Board board;
    Tetramino current;
    int score;
    int gameOver;
} Game;

// ---- Peças pré-definidas ----
// representadas em matriz 4x4
int TETRAMINOS[7][4][4] = {
    // I
    {
        {0,0,0,0},
        {1,1,1,1},
        {0,0,0,0},
        {0,0,0,0}
    },
    // O
    {
        {1,1,0,0},
        {1,1,0,0},
        {0,0,0,0},
        {0,0,0,0}
    },
    // T
    {
        {0,1,0,0},
        {1,1,1,0},
        {0,0,0,0},
        {0,0,0,0}
    },
    // L
    {
        {1,0,0,0},
        {1,1,1,0},
        {0,0,0,0},
        {0,0,0,0}
    },
    // J
    {
        {0,0,1,0},
        {1,1,1,0},
        {0,0,0,0},
        {0,0,0,0}
    },
    // S
    {
        {0,1,1,0},
        {1,1,0,0},
        {0,0,0,0},
        {0,0,0,0}
    },
    // Z
    {
        {1,1,0,0},
        {0,1,1,0},
        {0,0,0,0},
        {0,0,0,0}
    }
};

// Inicializa o tabuleiro
void initBoard(Board* b) {
    for (int i = 0; i < ROWS; i++)
        for (int j = 0; j < COLS; j++)
            b->grid[i][j] = 0;
}

// Copia uma peça para o estado atual
void spawnTetramino(Game* g, int index) {
    Tetramino t;
    t.x = COLS / 2 - 2;
    t.y = 0;

    // Copia formato
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            t.shape[i][j] = TETRAMINOS[index][i][j];

    g->current = t;
}

// Verifica colisão simples
int collision(Game* g, Tetramino* t) {
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            if (!t->shape[i][j]) continue;
            int newY = t->y + i;
            int newX = t->x + j;

            if (newX < 0 || newX >= COLS || newY >= ROWS)
                return 1;

            if (newY >= 0 && g->board.grid[newY][newX])
                return 1;
        }
    }
    return 0;
}

// Move a peça pra baixo
void moveDown(Game* g) {
    g->current.y++;
    if (collision(g, &g->current)) {
        g->current.y--;
        // A peça travou, inserir no tabuleiro
        for (int i = 0; i < 4; i++) {
            for (int j = 0; j < 4; j++) {
                if (g->current.shape[i][j]) {
                    int by = g->current.y + i;
                    int bx = g->current.x + j;
                    if (by >= 0)
                        g->board.grid[by][bx] = 1;
                }
            }
        }
        spawnTetramino(g, rand() % 7);
    }
}

// Imprime o tabuleiro (modo texto)
void printGame(Game* g) {
    system("clear"); // para Linux/Mac; no Windows use system("cls")

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            int filled = g->board.grid[i][j];

            // Verifica se a peça atual está na posição
            for (int y = 0; y < 4; y++) {
                for (int x = 0; x < 4; x++) {
                    if (g->current.shape[y][x] &&
                        g->current.y + y == i &&
                        g->current.x + x == j) {
                        filled = 1;
                    }
                }
            }

            printf(filled ? "[]" : " .");
        }
        printf("\n");
    }
}

int main() {
    Game game;
    game.score = 0;
    game.gameOver = 0;

    initBoard(&game.board);

    spawnTetramino(&game, rand() % 7);

    // Loop simplificado (não jogável)
    for (int step = 0; step < 30; step++) {
        printGame(&game);
        moveDown(&game);
        usleep(200000);
    }

    return 0;
}
