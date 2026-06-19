#include <raylib.h>

#define SCREEN_W 1200
#define SCREEN_H 900

#define WATER_THRESHOLD 0.25f
#define LAND_THRESHOLD 0.4f

#define WATER_COLOR (Color){30, 60, 180, 255}
#define SHORE_COLOR (Color){180, 160, 120, 255}
#define LAND_COLOR (Color){10, 85, 10, 255}

int main () {
    InitWindow(SCREEN_W, SCREEN_H, "Map Gen");
    SetTargetFPS(60);

    // Generate Perlin Noise Image
    Image map = GenImagePerlinNoise(SCREEN_W, SCREEN_H, 0, 0, 4.0f);

    // Convert to Greyscale
    Color* pixels = LoadImageColors(map);

    for (int i = 0; i < SCREEN_W * SCREEN_H; i++) {
        float noise = (float)pixels[i].r / 255.0f;

        if (noise < WATER_THRESHOLD) {
            pixels[i] = WATER_COLOR;
        } else if (noise < LAND_THRESHOLD) {
            pixels[i] = SHORE_COLOR;
        } else {
            pixels[i] = LAND_COLOR;
        }
    }

    Image coloredMap = {
        .data = pixels,
        .width = SCREEN_W,
        .height = SCREEN_H,
        .mipmaps = 1,
        .format = PIXELFORMAT_UNCOMPRESSED_R8G8B8A8
    };
    
    Texture2D mapTexture = LoadTextureFromImage(coloredMap);

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(BLACK);

        DrawTexture(mapTexture, 0, 0, WHITE);

        EndDrawing();
    }

    UnloadTexture(mapTexture);
    UnloadImageColors(pixels);
    UnloadImage(map);
    CloseWindow();

    return 0;
}