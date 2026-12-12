#include "raylib.h"

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#include <string.h>
#include <math.h>

#define BOARD_WIDTH 10
#define BOARD_HEIGHT 20
#define BLOCK_SIZE 30
#define QUEUE_SIZE 64
#define PREVIEW_COUNT 4
#define SCREEN_WIDTH 1000
#define SCREEN_HEIGHT 760

typedef struct {
    int shape[4][4];
    Color color;
} Piece;

int board[BOARD_HEIGHT][BOARD_WIDTH];
Color boardColors[BOARD_HEIGHT][BOARD_WIDTH];

Piece pieces[7];
Piece currentPiece;
Piece holdPiece;

Piece pieceQueue[QUEUE_SIZE];
int queueHead = 0;
int queueTail = 0;
int queueCount = 0;

int currentX = 3;
int currentY = 0;

int score = 0;
int lines = 0;
int level = 1;

int highScores[5] = {0};
bool highScoresUpdated = false;
bool newHighScore = false;

bool gameOver = false;
bool paused = false;
bool canHold = true;
bool hasHold = false;

float fallTimer = 0.0f;
float fallSpeed = 0.7f;

Sound moveSound;
Sound rotateSound;
Sound dropSound;
Sound clearSound;
Sound gameOverSound;

Music backgroundMusic;

Color backgroundColor = {8, 10, 25, 255};
Color gridColor = {25, 35, 65, 255};
Color neonBlue = {0, 220, 255, 255};
Color neonPink = {255, 40, 180, 255};
Color neonPurple = {160, 60, 255, 255};
Color neonGreen = {0, 255, 150, 255};

#define PARTICLE_COUNT 85

typedef struct {
    Vector2 position;
    float speed;
    float radius;
    float phase;
} BackgroundParticle;

BackgroundParticle backgroundParticles[PARTICLE_COUNT];
float backgroundTime = 0.0f;

void InitializeBackgroundEffects(void) {
    for (int i = 0; i < PARTICLE_COUNT; i++) {
        backgroundParticles[i].position.x = (float)GetRandomValue(0, SCREEN_WIDTH);
        backgroundParticles[i].position.y = (float)GetRandomValue(0, SCREEN_HEIGHT);
        backgroundParticles[i].speed = (float)GetRandomValue(12, 38);
        backgroundParticles[i].radius = (float)GetRandomValue(1, 3);
        backgroundParticles[i].phase = (float)GetRandomValue(0, 628) / 100.0f;
    }
}

void UpdateBackgroundEffects(float dt) {
    backgroundTime += dt;

    for (int i = 0; i < PARTICLE_COUNT; i++) {
        BackgroundParticle *p = &backgroundParticles[i];
        p->position.y -= p->speed * dt;
        p->position.x += sinf(backgroundTime * 0.7f + p->phase) * 9.0f * dt;

        if (p->position.y < -5) {
            p->position.y = SCREEN_HEIGHT + 5;
            p->position.x = (float)GetRandomValue(0, SCREEN_WIDTH);
        }
        if (p->position.x < 0) p->position.x = SCREEN_WIDTH;
        if (p->position.x > SCREEN_WIDTH) p->position.x = 0;
    }
}

void DrawCyberGrid(void) {
    float offset = fmodf(backgroundTime * 34.0f, 42.0f);
    Color faintBlue = Fade(neonBlue, 0.10f);

    /* Perspective lines */
    Vector2 horizon = {SCREEN_WIDTH / 2.0f, 300.0f};
    for (int i = -10; i <= 10; i++) {
        float bottomX = SCREEN_WIDTH / 2.0f + i * 95.0f;
        DrawLineEx(horizon, (Vector2){bottomX, (float)SCREEN_HEIGHT}, 1.0f, faintBlue);
    }

    /* Moving horizontal grid lines */
    for (int i = 0; i < 13; i++) {
        float y = 300.0f + i * 42.0f + offset;
        if (y <= SCREEN_HEIGHT) {
            float depth = (y - 300.0f) / (SCREEN_HEIGHT - 300.0f);
            DrawLineEx(
                (Vector2){0, y}, (Vector2){(float)SCREEN_WIDTH, y},
                1.0f, Fade(neonBlue, 0.04f + depth * 0.10f)
            );
        }
    }
}

void DrawNeonCircuits(void) {
    float pulse = 0.35f + 0.35f * (0.5f + 0.5f * sinf(backgroundTime * 2.0f));
    Color cyan = Fade(neonBlue, pulse);
    Color purple = Fade(neonPurple, pulse * 0.75f);

    /* Left-side circuit lines */
    DrawLineEx((Vector2){0, 145}, (Vector2){22, 145}, 2, cyan);
    DrawLineEx((Vector2){22, 145}, (Vector2){22, 205}, 2, cyan);
    DrawLineEx((Vector2){22, 205}, (Vector2){38, 205}, 2, cyan);
    DrawCircleV((Vector2){22, 145}, 4 + pulse * 2, cyan);

    DrawLineEx((Vector2){0, 520}, (Vector2){25, 520}, 2, purple);
    DrawLineEx((Vector2){25, 520}, (Vector2){25, 585}, 2, purple);
    DrawLineEx((Vector2){25, 585}, (Vector2){55, 585}, 2, purple);
    DrawCircleV((Vector2){25, 520}, 4 + pulse * 2, purple);

    /* Right-side circuit lines */
    DrawLineEx((Vector2){1000, 175}, (Vector2){978, 175}, 2, purple);
    DrawLineEx((Vector2){978, 175}, (Vector2){978, 235}, 2, purple);
    DrawLineEx((Vector2){978, 235}, (Vector2){955, 235}, 2, purple);
    DrawCircleV((Vector2){978, 175}, 4 + pulse * 2, purple);

    DrawLineEx((Vector2){1000, 565}, (Vector2){975, 565}, 2, cyan);
    DrawLineEx((Vector2){975, 565}, (Vector2){975, 625}, 2, cyan);
    DrawLineEx((Vector2){975, 625}, (Vector2){945, 625}, 2, cyan);
    DrawCircleV((Vector2){975, 565}, 4 + pulse * 2, cyan);
}

void DrawFloatingParticles(void) {
    for (int i = 0; i < PARTICLE_COUNT; i++) {
        BackgroundParticle p = backgroundParticles[i];
        float glow = 0.35f + 0.25f * sinf(backgroundTime * 2.0f + p.phase);
        Color c = (i % 3 == 0) ? neonPink :
                  (i % 3 == 1) ? neonBlue : neonPurple;

        DrawCircleV(p.position, p.radius + 2.0f, Fade(c, glow * 0.16f));
        DrawCircleV(p.position, p.radius, Fade(c, glow + 0.25f));
    }
}

void DrawAnimatedBackground(void) {
    DrawCyberGrid();
    DrawNeonCircuits();
    DrawFloatingParticles();
}



Color pieceColors[7] = {
    {0, 240, 255, 255},
    {0, 100, 255, 255},
    {255, 150, 0, 255},
    {255, 230, 0, 255},
    {0, 255, 120, 255},
    {180, 0, 255, 255},
    {255, 40, 100, 255}
};

// Forward declaration for one-time leaderboard update
void UpdateHighScores(void);

// Piece definitions
void InitializePieces(void) {
    int shapes[7][4][4] = {
        {
            {0, 0, 0, 0},
            {1, 1, 1, 1},
            {0, 0, 0, 0},
            {0, 0, 0, 0}
        },
        {
            {1, 0, 0, 0},
            {1, 1, 1, 0},
            {0, 0, 0, 0},
            {0, 0, 0, 0}
        },
        {
            {0, 0, 1, 0},
            {1, 1, 1, 0},
            {0, 0, 0, 0},
            {0, 0, 0, 0}
        },
        {
            {1, 1, 0, 0},
            {1, 1, 0, 0},
            {0, 0, 0, 0},
            {0, 0, 0, 0}
        },
        {
            {0, 1, 1, 0},
            {1, 1, 0, 0},
            {0, 0, 0, 0},
            {0, 0, 0, 0}
        },
        {
            {0, 1, 0, 0},
            {1, 1, 1, 0},
            {0, 0, 0, 0},
            {0, 0, 0, 0}
        },
        {
            {1, 1, 0, 0},
            {0, 1, 1, 0},
            {0, 0, 0, 0},
            {0, 0, 0, 0}
        }
    };

    for (int p = 0; p < 7; p++) {
        pieces[p].color = pieceColors[p];

        for (int y = 0; y < 4; y++) {
            for (int x = 0; x < 4; x++) {
                pieces[p].shape[y][x] = shapes[p][y][x];
            }
        }
    }
}

// Sound generation
Sound CreateTone(float frequency, float duration) {
    int sampleRate = 44100;
    int sampleCount = (int)(sampleRate * duration);

    short *samples = malloc(sampleCount * sizeof(short));

    if (samples == NULL) {
        return (Sound){0};
    }

    for (int i = 0; i < sampleCount; i++) {
        float t = (float)i / sampleRate;
        float fade = 1.0f - ((float)i / sampleCount);
        samples[i] = (short)(sinf(2.0f * PI * frequency * t) * 10000 * fade);
    }

    Wave wave = {
        .frameCount = sampleCount,
        .sampleRate = sampleRate,
        .sampleSize = 16,
        .channels = 1,
        .data = samples
    };

    Sound sound = LoadSoundFromWave(wave);
    UnloadWave(wave);
    return sound;
}

void InitializeSounds(void) {
    InitAudioDevice();

    moveSound = CreateTone(400, 0.07f);
    rotateSound = CreateTone(600, 0.10f);
    dropSound = CreateTone(180, 0.15f);
    clearSound = CreateTone(850, 0.25f);
    gameOverSound = CreateTone(100, 0.6f);
}

// Board functions
bool IsValidPosition(Piece piece, int offsetX, int offsetY) {
    for (int y = 0; y < 4; y++) {
        for (int x = 0; x < 4; x++) {
            if (piece.shape[y][x]) {
                int boardX = offsetX + x;
                int boardY = offsetY + y;

                if (boardX < 0 || boardX >= BOARD_WIDTH ||
                    boardY >= BOARD_HEIGHT) {
                    return false;
                }

                if (boardY >= 0 && board[boardY][boardX]) {
                    return false;
                }
            }
        }
    }

    return true;
}

void LockPiece(void) {
    for (int y = 0; y < 4; y++) {
        for (int x = 0; x < 4; x++) {
            if (currentPiece.shape[y][x]) {
                int boardX = currentX + x;
                int boardY = currentY + y;

                if (boardY >= 0 && boardY < BOARD_HEIGHT &&
                    boardX >= 0 && boardX < BOARD_WIDTH) {
                    board[boardY][boardX] = 1;
                    boardColors[boardY][boardX] = currentPiece.color;
                }
            }
        }
    }
}

int ClearLines(void) {
    int cleared = 0;

    for (int y = BOARD_HEIGHT - 1; y >= 0; y--) {
        bool full = true;

        for (int x = 0; x < BOARD_WIDTH; x++) {
            if (!board[y][x]) {
                full = false;
                break;
            }
        }

        if (full) {
            cleared++;

            for (int row = y; row > 0; row--) {
                for (int x = 0; x < BOARD_WIDTH; x++) {
                    board[row][x] = board[row - 1][x];
                    boardColors[row][x] = boardColors[row - 1][x];
                }
            }

            for (int x = 0; x < BOARD_WIDTH; x++) {
                board[0][x] = 0;
            }

            y++;
        }
    }

    return cleared;
}

// Queue functions
void EnqueuePiece(Piece piece) {
    if (queueCount >= QUEUE_SIZE) {
        return;
    }

    pieceQueue[queueTail] = piece;
    queueTail = (queueTail + 1) % QUEUE_SIZE;
    queueCount++;
}

Piece DequeuePiece(void) {
    Piece piece = pieceQueue[queueHead];

    queueHead = (queueHead + 1) % QUEUE_SIZE;
    queueCount--;

    return piece;
}

void FillQueue(void) {
    while (queueCount < 10) {
        int randomPiece = GetRandomValue(0, 6);
        EnqueuePiece(pieces[randomPiece]);
    }
}

void SpawnPiece(void) {
    FillQueue();

    currentPiece = DequeuePiece();

    currentX = 3;
    currentY = 0;

    canHold = true;

    if (!IsValidPosition(currentPiece, currentX, currentY)) {
        gameOver = true;
        PlaySound(gameOverSound);
        UpdateHighScores();  // Save this game's score once, immediately
    }
}

// Game functions
void ProcessLines(void) {
    int cleared = ClearLines();

    if (cleared > 0) {
        int points[] = {0, 100, 300, 500, 800};

        score += points[cleared] * level;
        lines += cleared;

        PlaySound(clearSound);

        level = (lines / 10) + 1;
        fallSpeed = 0.7f - ((level - 1) * 0.06f);

        if (fallSpeed < 0.08f) {
            fallSpeed = 0.08f;
        }
    }
}

void MovePiece(int dx, int dy) {
    if (IsValidPosition(currentPiece, currentX + dx, currentY + dy)) {
        currentX += dx;
        currentY += dy;

        if (dx != 0) {
            PlaySound(moveSound);
        }
    }
}

void RotatePiece(void) {
    Piece rotated = currentPiece;

    for (int y = 0; y < 4; y++) {
        for (int x = 0; x < 4; x++) {
            rotated.shape[x][3 - y] = currentPiece.shape[y][x];
        }
    }

    if (IsValidPosition(rotated, currentX, currentY)) {
        currentPiece = rotated;
        PlaySound(rotateSound);
    }
}

void HardDrop(void) {
    while (IsValidPosition(currentPiece, currentX, currentY + 1)) {
        currentY++;
    }

    LockPiece();
    PlaySound(dropSound);
    ProcessLines();
    SpawnPiece();
}

void HoldPiece(void) {
    if (!canHold) {
        return;
    }

    if (!hasHold) {
        holdPiece = currentPiece;
        hasHold = true;
        SpawnPiece();
    } else {
        Piece temp = currentPiece;
        currentPiece = holdPiece;
        holdPiece = temp;

        currentX = 3;
        currentY = 0;
    }

    canHold = false;
}

int GetGhostY(void) {
    int ghostY = currentY;

    while (IsValidPosition(currentPiece, currentX, ghostY + 1)) {
        ghostY++;
    }

    return ghostY;
}

void RestartGame(void) {
    memset(board, 0, sizeof(board));
    memset(boardColors, 0, sizeof(boardColors));

    score = 0;
    lines = 0;
    level = 1;

    fallSpeed = 0.7f;
    fallTimer = 0.0f;

    gameOver = false;
    highScoresUpdated = false;
    newHighScore = false;
    paused = false;
    hasHold = false;
    canHold = true;

    queueHead = 0;
    queueTail = 0;
    queueCount = 0;

    FillQueue();
    SpawnPiece();
}

// High score functions
void LoadHighScores(void) {
    FILE *file = fopen("neon_scores.dat", "rb");

    // Keep the default zero scores if the file does not exist.
    if (file == NULL) {
        return;
    }

    size_t count = fread(highScores, sizeof(int), 5, file);
    fclose(file);

    // Recover safely if the file is incomplete or damaged.
    if (count != 5) {
        for (int i = 0; i < 5; i++) {
            highScores[i] = 0;
        }
    }

    // Prevent invalid negative values from appearing on the leaderboard.
    for (int i = 0; i < 5; i++) {
        if (highScores[i] < 0) {
            highScores[i] = 0;
        }
    }

    // Keep the leaderboard sorted from highest to lowest.
    for (int i = 0; i < 5; i++) {
        for (int j = i + 1; j < 5; j++) {
            if (highScores[j] > highScores[i]) {
                int temp = highScores[i];
                highScores[i] = highScores[j];
                highScores[j] = temp;
            }
        }
    }
}

void SaveHighScores(void) {
    FILE *file = fopen("neon_scores.dat", "wb");

    if (file == NULL) {
        TraceLog(LOG_ERROR, "Could not save high scores to neon_scores.dat");
        return;
    }

    size_t written = fwrite(highScores, sizeof(int), 5, file);
    fclose(file);

    if (written != 5) {
        TraceLog(LOG_ERROR, "Failed to write the complete high score table");
    }
}

void UpdateHighScores(void) {
    // This prevents the same game score from being inserted every frame.
    if (highScoresUpdated) {
        return;
    }

    highScoresUpdated = true;

    newHighScore = (score > highScores[0]);

    int scores[6];

    for (int i = 0; i < 5; i++) {
        scores[i] = highScores[i];
    }

    scores[5] = score;

    // Sort all six scores in descending order.
    for (int i = 0; i < 6; i++) {
        for (int j = i + 1; j < 6; j++) {
            if (scores[j] > scores[i]) {
                int temp = scores[i];
                scores[i] = scores[j];
                scores[j] = temp;
            }
        }
    }

    for (int i = 0; i < 5; i++) {
        highScores[i] = scores[i];
    }

    SaveHighScores();
}

// Drawing functions
void DrawNeonText(const char *text, int x, int y, int size, Color color) {
    DrawText(text, x + 2, y + 2, size, Fade(color, 0.25f));
    DrawText(text, x, y, size, color);
}

void DrawBlock(int x, int y, Color color) {
    Rectangle block = {
        (float)x,
        (float)y,
        BLOCK_SIZE - 2,
        BLOCK_SIZE - 2
    };

    DrawRectangleRounded(block, 0.15f, 5, Fade(color, 0.25f));
    DrawRectangleRounded(
        (Rectangle){x + 2, y + 2, BLOCK_SIZE - 6, BLOCK_SIZE - 6},
        0.15f, 5, color
    );

    DrawRectangle(
        x + 5, y + 5,
        BLOCK_SIZE - 12, 3,
        Fade(WHITE, 0.5f)
    );
}

void DrawBoard(void) {
    int startX = 45;
    int startY = 65;

    DrawRectangle(
        startX - 5,
        startY - 5,
        BOARD_WIDTH * BLOCK_SIZE + 10,
        BOARD_HEIGHT * BLOCK_SIZE + 10,
        (Color){12, 16, 40, 255}
    );

    DrawRectangleLines(
        startX - 5,
        startY - 5,
        BOARD_WIDTH * BLOCK_SIZE + 10,
        BOARD_HEIGHT * BLOCK_SIZE + 10,
        neonBlue
    );

    for (int y = 0; y < BOARD_HEIGHT; y++) {
        for (int x = 0; x < BOARD_WIDTH; x++) {
            int px = startX + x * BLOCK_SIZE;
            int py = startY + y * BLOCK_SIZE;

            DrawRectangle(
                px, py,
                BLOCK_SIZE - 1,
                BLOCK_SIZE - 1,
                gridColor
            );

            if (board[y][x]) {
                DrawBlock(px, py, boardColors[y][x]);
            }
        }
    }
}

void DrawPiece(Piece piece, int posX, int posY, Color color) {
    for (int y = 0; y < 4; y++) {
        for (int x = 0; x < 4; x++) {
            if (piece.shape[y][x]) {
                DrawBlock(
                    posX + x * BLOCK_SIZE,
                    posY + y * BLOCK_SIZE,
                    color
                );
            }
        }
    }
}

void DrawGhostPiece(void) {
    int ghostY = GetGhostY();

    Piece ghost = currentPiece;

    DrawPiece(
        ghost,
        45 + currentX * BLOCK_SIZE,
        65 + ghostY * BLOCK_SIZE,
        Fade(currentPiece.color, 0.25f)
    );
}

void DrawCurrentPiece(void) {
    DrawPiece(
        currentPiece,
        45 + currentX * BLOCK_SIZE,
        65 + currentY * BLOCK_SIZE,
        currentPiece.color
    );
}

void DrawPreviewPiece(Piece piece, int x, int y) {
    for (int row = 0; row < 4; row++) {
        for (int col = 0; col < 4; col++) {
            if (piece.shape[row][col]) {
                DrawBlock(
                    x + col * 20,
                    y + row * 20,
                    piece.color
                );
            }
        }
    }
}

void DrawUI(void) {
    DrawNeonText("NEON TETRIS", 400, 25, 30, neonBlue);

    DrawNeonText("SCORE", 390, 100, 20, neonPink);
    DrawText(TextFormat("%07d", score), 390, 130, 28, WHITE);

    DrawNeonText("LEVEL", 390, 190, 20, neonPurple);
    DrawText(TextFormat("%d", level), 390, 220, 28, WHITE);

    DrawNeonText("LINES", 390, 270, 20, neonGreen);
    DrawText(TextFormat("%d", lines), 390, 300, 28, WHITE);

    DrawNeonText("HOLD", 620, 100, 20, neonPink);

    DrawRectangleLines(610, 130, 115, 100, neonPink);

    if (hasHold) {
        DrawPreviewPiece(holdPiece, 630, 150);
    }

    DrawNeonText("NEXT", 760, 100, 20, neonBlue);

    for (int i = 0; i < PREVIEW_COUNT && i < queueCount; i++) {
        int index = (queueHead + i) % QUEUE_SIZE;

        DrawRectangleLines(
            750,
            130 + i * 100,
            130,
            85,
            Fade(neonBlue, 0.5f)
        );

        DrawPreviewPiece(
            pieceQueue[index],
            790,
            145 + i * 100
        );
    }

    DrawNeonText("HIGH SCORES", 760, 555, 18, neonGreen);

    for (int i = 0; i < 5; i++) {
        DrawText(
            TextFormat("%d. %d", i + 1, highScores[i]),
            765,
            585 + i * 25,
            17,
            WHITE
        );
    }

    DrawText("ARROWS  - MOVE", 45, 690, 16, LIGHTGRAY);
    DrawText("UP      - ROTATE", 45, 710, 16, LIGHTGRAY);
    DrawText("SPACE   - HARD DROP", 45, 730, 16, LIGHTGRAY);

    DrawText("C - HOLD     P - PAUSE     R - RESTART", 390, 700, 16, LIGHTGRAY);
}

// Main function
int main(void) {
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "NEON TETRIS");
    SetTargetFPS(60);

    srand((unsigned int)time(NULL));
    InitializeBackgroundEffects();

    InitializePieces();
    InitializeSounds();
    LoadHighScores();

    RestartGame();

    while (!WindowShouldClose()) {
        float dt = GetFrameTime();
        UpdateBackgroundEffects(dt);

        if (!gameOver && !paused) {
            if (IsKeyPressed(KEY_LEFT)) {
                MovePiece(-1, 0);
            }

            if (IsKeyPressed(KEY_RIGHT)) {
                MovePiece(1, 0);
            }

            if (IsKeyPressed(KEY_UP)) {
                RotatePiece();
            }

            if (IsKeyPressed(KEY_SPACE)) {
                HardDrop();
            }

            if (IsKeyPressed(KEY_C)) {
                HoldPiece();
            }

            if (IsKeyDown(KEY_DOWN)) {
                fallTimer += dt * 10.0f;
            }

            fallTimer += dt;

            if (fallTimer >= fallSpeed) {
                fallTimer = 0.0f;

                if (IsValidPosition(currentPiece, currentX, currentY + 1)) {
                    currentY++;

                    if (IsKeyDown(KEY_DOWN)) {
                        score++;
                    }
                } else {
                    LockPiece();
                    ProcessLines();
                    SpawnPiece();
                }
            }
        }

        if (IsKeyPressed(KEY_P) && !gameOver) {
            paused = !paused;
        }

        if (IsKeyPressed(KEY_R)) {
            RestartGame();
        }

        BeginDrawing();

        ClearBackground(backgroundColor);
        DrawAnimatedBackground();

        DrawBoard();

        if (!gameOver) {
            DrawGhostPiece();
            DrawCurrentPiece();
        }

        DrawUI();

        if (paused) {
            DrawRectangle(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, Fade(BLACK, 0.65f));
            DrawNeonText("PAUSED", 410, 330, 45, neonBlue);
            DrawText("PRESS P TO RESUME", 385, 390, 20, WHITE);
        }

        if (gameOver) {
            DrawRectangle(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, Fade(BLACK, 0.75f));

            DrawNeonText("GAME OVER", 365, 270, 45, neonPink);

            DrawText(
                TextFormat("FINAL SCORE: %d", score),
                395, 330, 25, WHITE
            );

            DrawText(
                TextFormat("TOP SCORE: %d", highScores[0]),
                405, 370, 22, neonGreen
            );

            if (newHighScore) {
                DrawNeonText("NEW HIGH SCORE!", 390, 405, 22, neonBlue);
            }

            DrawText("PRESS R TO RESTART", 390, 445, 20, neonBlue);
        }

        EndDrawing();
    }

    UnloadSound(moveSound);
    UnloadSound(rotateSound);
    UnloadSound(dropSound);
    UnloadSound(clearSound);
    UnloadSound(gameOverSound);

    CloseAudioDevice();
    CloseWindow();

    return 0;
}
