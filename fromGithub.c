
#include "raylib.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>
#include <string.h>

#define BOARD_WIDTH 10
#define BOARD_HEIGHT 20
#define BLOCK_SIZE 30

#define SCREEN_WIDTH 700
#define SCREEN_HEIGHT 720

#define PI 3.14159265f

int board[BOARD_HEIGHT][BOARD_WIDTH];

int shapes[7][4][4] = {
    {{0,0,0,0},{1,1,1,1},{0,0,0,0},{0,0,0,0}},
    {{1,1,0,0},{1,1,0,0},{0,0,0,0},{0,0,0,0}},
    {{0,1,0,0},{1,1,1,0},{0,0,0,0},{0,0,0,0}},
    {{1,0,0,0},{1,1,1,0},{0,0,0,0},{0,0,0,0}},
    {{0,0,1,0},{1,1,1,0},{0,0,0,0},{0,0,0,0}},
    {{0,1,1,0},{1,1,0,0},{0,0,0,0},{0,0,0,0}},
    {{1,1,0,0},{0,1,1,0},{0,0,0,0},{0,0,0,0}}
};

Color colors[7] = {
    {0, 240, 255, 255},  // Cyan
    {255, 230, 0, 255},  // Yellow
    {190, 0, 255, 255},  // Purple
    {30, 80, 255, 255},  // Blue
    {255, 120, 0, 255}, // Orange
    {0, 255, 120, 255}, // Green
    {255, 30, 130, 255} // Pink
};

typedef struct {
    int shape;
    int x;
    int y;
    int matrix[4][4];
} Piece;

Piece current;

int score = 0;
int lines = 0;

bool gameOver = false;

float fallTimer = 0;
float fallSpeed = 0.5f;
float animationTime = 0;

// SOUND EFFECTS
Sound moveSound;
Sound rotateSound;
Sound dropSound;
Sound clearSound;
Sound gameOverSound;

// Generate a sound without external audio files
Sound CreateTone(float startFreq, float endFreq,
                 float duration, float volume) {

    int sampleRate = 22050;
    unsigned int sampleCount =
        (unsigned int)(sampleRate * duration);

    short *samples = malloc(sampleCount * sizeof(short));

    if (samples == NULL) {
        return (Sound){0};
    }

    float phase = 0;

    for (unsigned int i = 0; i < sampleCount; i++) {

        float t = (float)i / sampleCount;

        float frequency =
            startFreq + (endFreq - startFreq) * t;

        phase += 2.0f * PI * frequency / sampleRate;

        float envelope = 1.0f - t;

        float value = sinf(phase) * envelope * volume;

        samples[i] = (short)(value * 32767);
    }

    Wave wave = {0};

    wave.frameCount = sampleCount;
    wave.sampleRate = sampleRate;
    wave.sampleSize = 16;
    wave.channels = 1;
    wave.data = samples;

    Sound sound = LoadSoundFromWave(wave);

    UnloadWave(wave);

    return sound;
}

void LoadGameSounds() {

    moveSound = CreateTone(500, 700, 0.06f, 0.35f);
    rotateSound = CreateTone(700, 1100, 0.12f, 0.4f);
    dropSound = CreateTone(300, 100, 0.18f, 0.5f);
    clearSound = CreateTone(500, 1400, 0.45f, 0.5f);
    gameOverSound = CreateTone(500, 80, 0.8f, 0.5f);
}

void UnloadGameSounds() {

    UnloadSound(moveSound);
    UnloadSound(rotateSound);
    UnloadSound(dropSound);
    UnloadSound(clearSound);
    UnloadSound(gameOverSound);
}

// Check movement
bool CanMove(int dx, int dy, int matrix[4][4]) {

    for (int y = 0; y < 4; y++) {
        for (int x = 0; x < 4; x++) {

            if (matrix[y][x]) {

                int nx = current.x + x + dx;
                int ny = current.y + y + dy;

                if (nx < 0 || nx >= BOARD_WIDTH ||
                    ny >= BOARD_HEIGHT)
                    return false;

                if (ny >= 0 && board[ny][nx])
                    return false;
            }
        }
    }

    return true;
}

// Create new block
void NewPiece() {

    current.shape = GetRandomValue(0, 6);
    current.x = 3;
    current.y = 0;

    memcpy(current.matrix, shapes[current.shape],
           sizeof(current.matrix));

    if (!CanMove(0, 0, current.matrix)) {

        gameOver = true;
        PlaySound(gameOverSound);
    }
}

// Place block on board
void LockPiece() {

    for (int y = 0; y < 4; y++) {
        for (int x = 0; x < 4; x++) {

            if (current.matrix[y][x]) {

                int bx = current.x + x;
                int by = current.y + y;

                if (by >= 0 && by < BOARD_HEIGHT)
                    board[by][bx] = current.shape + 1;
            }
        }
    }
}

// Clear completed lines
int ClearLines() {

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
                for (int col = 0; col < BOARD_WIDTH; col++) {
                    board[row][col] = board[row - 1][col];
                }
            }

            for (int col = 0; col < BOARD_WIDTH; col++)
                board[0][col] = 0;

            y++;
        }
    }

    lines += cleared;

    switch (cleared) {
        case 1: score += 100; break;
        case 2: score += 300; break;
        case 3: score += 500; break;
        case 4: score += 800; break;
    }

    fallSpeed = 0.5f - (lines / 10) * 0.04f;

    if (fallSpeed < 0.08f)
        fallSpeed = 0.08f;

    return cleared;
}

// Rotate block
void RotatePiece() {

    int rotated[4][4] = {0};

    for (int y = 0; y < 4; y++) {
        for (int x = 0; x < 4; x++) {

            rotated[x][3 - y] = current.matrix[y][x];
        }
    }

    if (CanMove(0, 0, rotated)) {

        memcpy(current.matrix, rotated, sizeof(rotated));

        PlaySound(rotateSound);
    }
}

// Neon block drawing
void DrawNeonBlock(int x, int y, Color color) {

    DrawRectangle(x - 2, y - 2,
                  BLOCK_SIZE + 3, BLOCK_SIZE + 3,
                  Fade(color, 0.15f));

    DrawRectangle(x, y,
                  BLOCK_SIZE - 2, BLOCK_SIZE - 2,
                  Fade(color, 0.35f));

    DrawRectangle(x + 4, y + 4,
                  BLOCK_SIZE - 10, BLOCK_SIZE - 10,
                  color);

    DrawRectangleLines(x + 2, y + 2,
                       BLOCK_SIZE - 6, BLOCK_SIZE - 6,
                       WHITE);
}

// Draw board
void DrawBoard() {

    int startX = 65;
    int startY = 75;

    DrawRectangle(startX, startY,
                  BOARD_WIDTH * BLOCK_SIZE,
                  BOARD_HEIGHT * BLOCK_SIZE,
                  (Color){10, 12, 30, 255});

    // Grid
    for (int y = 0; y < BOARD_HEIGHT; y++) {
        for (int x = 0; x < BOARD_WIDTH; x++) {

            int px = startX + x * BLOCK_SIZE;
            int py = startY + y * BLOCK_SIZE;

            DrawRectangleLines(px, py,
                               BLOCK_SIZE, BLOCK_SIZE,
                               (Color){35, 45, 75, 255});

            if (board[y][x]) {

                DrawNeonBlock(px + 1, py + 1,
                              colors[board[y][x] - 1]);
            }
        }
    }

    // Current piece
    for (int y = 0; y < 4; y++) {
        for (int x = 0; x < 4; x++) {

            if (current.matrix[y][x]) {

                int px = startX +
                         (current.x + x) * BLOCK_SIZE;

                int py = startY +
                         (current.y + y) * BLOCK_SIZE;

                DrawNeonBlock(px + 1, py + 1,
                              colors[current.shape]);
            }
        }
    }

    // Neon border
    DrawRectangleLines(startX - 3, startY - 3,
                       BOARD_WIDTH * BLOCK_SIZE + 6,
                       BOARD_HEIGHT * BLOCK_SIZE + 6,
                       (Color){0, 240, 255, 255});
}

// Background effects
void DrawBackground() {

    ClearBackground((Color){5, 5, 20, 255});

    // Neon grid
    for (int x = 0; x < SCREEN_WIDTH; x += 35) {
        DrawLine(x, 0, x, SCREEN_HEIGHT,
                 Fade((Color){30, 50, 100, 255}, 0.18f));
    }

    for (int y = 0; y < SCREEN_HEIGHT; y += 35) {
        DrawLine(0, y, SCREEN_WIDTH, y,
                 Fade((Color){30, 50, 100, 255}, 0.18f));
    }

    // Animated neon circles
    float pulse = 0.5f + 0.5f * sinf(animationTime * 3);

    DrawCircleLines(550, 100, 35 + pulse * 8,
                    Fade(PURPLE, 0.5f));

    DrawCircleLines(550, 100, 50 + pulse * 8,
                    Fade(SKYBLUE, 0.3f));
}

// Draw information panel
void DrawUI() {

    DrawText("NEON", 405, 90, 42, SKYBLUE);
    DrawText("TETRIS", 405, 135, 42, PURPLE);

    DrawLine(405, 195, 650, 195, SKYBLUE);

    DrawText("SCORE", 410, 225, 20, LIGHTGRAY);
    DrawText(TextFormat("%06d", score),
             410, 255, 35, YELLOW);

    DrawText("LINES", 410, 320, 20, LIGHTGRAY);
    DrawText(TextFormat("%d", lines),
             410, 350, 35, GREEN);

    DrawLine(405, 410, 650, 410, PURPLE);

    DrawText("CONTROLS", 410, 435, 20, SKYBLUE);

    DrawText("LEFT / RIGHT", 410, 475, 17, WHITE);
    DrawText("MOVE BLOCK", 410, 495, 13, GRAY);

    DrawText("UP ARROW", 410, 525, 17, WHITE);
    DrawText("ROTATE", 410, 545, 13, GRAY);

    DrawText("DOWN ARROW", 410, 575, 17, WHITE);
    DrawText("SOFT DROP", 410, 595, 13, GRAY);

    DrawText("ESC - EXIT", 410, 640, 15, PINK);
}

void ResetGame() {

    memset(board, 0, sizeof(board));

    score = 0;
    lines = 0;

    fallSpeed = 0.5f;
    fallTimer = 0;

    gameOver = false;

    NewPiece();
}

int main() {

    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT,
               "NEON TETRIS - C GAME");

    InitAudioDevice();

    SetTargetFPS(60);

    SetMasterVolume(0.7f);

    LoadGameSounds();

    ResetGame();

    while (!WindowShouldClose()) {

        float dt = GetFrameTime();

        animationTime += dt;

        if (!gameOver) {

            // Move left
            if (IsKeyPressed(KEY_LEFT)) {

                if (CanMove(-1, 0, current.matrix)) {
                    current.x--;
                    PlaySound(moveSound);
                }
            }

            // Move right
            if (IsKeyPressed(KEY_RIGHT)) {

                if (CanMove(1, 0, current.matrix)) {
                    current.x++;
                    PlaySound(moveSound);
                }
            }

            // Rotate
            if (IsKeyPressed(KEY_UP))
                RotatePiece();

            // Soft drop
            if (IsKeyPressed(KEY_DOWN) &&
                CanMove(0, 1, current.matrix)) {

                current.y++;
                score++;
            }

            // Automatic falling
            fallTimer += dt;

            if (fallTimer >= fallSpeed) {

                fallTimer = 0;

                if (CanMove(0, 1, current.matrix)) {

                    current.y++;

                } else {

                    LockPiece();

                    int cleared = ClearLines();

                    if (cleared > 0)
                        PlaySound(clearSound);
                    else
                        PlaySound(dropSound);

                    NewPiece();
                }
            }
        }

        // DRAW
        BeginDrawing();

        DrawBackground();

        DrawBoard();

        DrawUI();

        if (gameOver) {

            DrawRectangle(65, 280, 300, 100,
                          Fade(BLACK, 0.9f));

            DrawRectangleLines(65, 280, 300, 100, PINK);

            DrawText("GAME OVER", 95, 295,
                     32, PINK);

            DrawText("PRESS ENTER TO RESTART",
                     95, 340, 16, SKYBLUE);

            if (IsKeyPressed(KEY_R))
                ResetGame();
        }

        DrawText("NEON ARCADE EDITION",
                 65, 690, 14, PURPLE);

        EndDrawing();
    }

    UnloadGameSounds();

    CloseAudioDevice();

    CloseWindow();

    return 0;
}
