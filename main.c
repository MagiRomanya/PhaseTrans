#include <raylib.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include <math.h>

typedef struct {
    int width, height;
    bool* grid;
} Grid;

bool get(Grid* grid, int i, int j) {
    return grid->grid[i*grid->width + j];
}

void set(Grid* grid, int i, int j, bool a) {
    grid->grid[i*grid->width + j] = a;
}

Grid create_grid(int width, int height) {
    int leftover = width*height % 8;
    int bytes = (width*height + leftover)*sizeof(bool);
    Grid grid = {.width = width, .height=height, .grid=(bool*) malloc(bytes)};
    memset(grid.grid, 0, bytes);
    return grid;
}

#define VOID_COLOR WHITE
#define FILL_COLOR SKYBLUE

float temperature = 1.5f;

int energy(Grid grid, int kA, int kB) {
    if (grid.grid[kA] == grid.grid[kB]) return 0;
    // Neighbours
    int nA = 0;
    int nB = 0;
    if (kA > 0)
        nA += grid.grid[kA-1]; // Left
    if (kA < grid.width*grid.height-1)
        nA += grid.grid[kA+1]; // Right
    if (kA % grid.width > 0)
        nA += grid.grid[kA-grid.width]; // Up
    if (kA % grid.width < grid.height-1)
        nA += grid.grid[kA+grid.width]; // Down

    if (kB > 0)
        nB += grid.grid[kB-1]; // Left
    if (kB < grid.width*grid.height-1)
        nB += grid.grid[kB+1]; // Right
    if (kB % grid.width > 0)
        nB += grid.grid[kB-grid.width]; // Up
    if (kB % grid.width < grid.height-1)
        nB += grid.grid[kB+grid.width]; // Down


    int e0 = -grid.grid[kA]*nA - grid.grid[kB]*nB;
    int e = -grid.grid[kA]*nB - grid.grid[kB]*nA;
    return e0 - e;
}

Image image;
Texture texture;

void swap_boltzmann(Grid* grid) {
    int kA = rand() % (grid->width * grid->height);
    int kB = rand() % (grid->width * grid->height);

    float q = expf(energy(*grid, kA, kB)/temperature);
    float swap_probability = q / (1.0f + q);
    if (rand() * 1.0f < swap_probability * RAND_MAX) {
        // SWAP
        bool temp = grid->grid[kA];
        grid->grid[kA] = grid->grid[kB];
        grid->grid[kB] = temp;

        // RENDER
        ImageDrawPixel(&image, kA % grid->width, kA / grid->width, grid->grid[kA] ? FILL_COLOR : VOID_COLOR);
        ImageDrawPixel(&image, kB % grid->width, kB / grid->width, grid->grid[kB] ? FILL_COLOR : VOID_COLOR);
        UpdateTexture(texture, image.data);
    }
}

int main(void) {
    printf("Hello World!\n");
    const int screenWidth = 800;
    const int screenHeight = 800;

    Grid grid = create_grid(50, 50);
    InitWindow(screenWidth, screenHeight, "Phase Transition");

    image = GenImageColor(grid.width, grid.height, VOID_COLOR);

    // Set N particles
    int n_particles = 1000;
    for (int k=0; k < n_particles; k++) {
        grid.grid[k] = 1;
        ImageDrawPixel(&image, k % grid.width, k / grid.width, FILL_COLOR);
    }

    texture = LoadTextureFromImage(image);

    SetTargetFPS(60);

    int frame = 0;
    while (!WindowShouldClose()) {
        for (int i = 0; i < 1000; i++)
            swap_boltzmann(&grid);
        BeginDrawing();

        ClearBackground(RAYWHITE);
        DrawTexturePro(texture, (Rectangle){.x=0,.y=0,.width=grid.width,.height=grid.height}, (Rectangle){.x=0,.y=0,.width=screenWidth,.height=screenHeight}, (Vector2){0.0,0.0}, 0.0, WHITE);
        DrawText(TextFormat("T = %0.2f", temperature),20,20,40, BLACK);
        if (IsKeyPressed(KEY_J)) {
            temperature -= 0.1f;
            if (temperature < 0.0f) temperature = 0.0f;
        }
        if (IsKeyPressed(KEY_K)) {
            temperature += 0.1f;
            if (temperature > 3.0f) temperature = 3.0f;
        }


        EndDrawing();

        frame = (frame+1) % 60;
    }

    CloseWindow();
    free(grid.grid);
}
