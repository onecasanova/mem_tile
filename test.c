
#include "raylib.h"

int main(void) {
    InitWindow(800, 450, "Array Timer Example");
    SetTargetFPS(60);

    int numbers[] = {10, 20, 30, 40, 50};
    int arraySize = sizeof(numbers) / sizeof(numbers[0]);

    int currentIndex = 0;
    float timer = 0.0f;
    float displayDuration = 1.5f; // Seconds to show each number

    while (!WindowShouldClose()) {
        // 1. Update Timer
        timer += GetFrameTime();

        if (timer >= displayDuration) {
            timer = 0.0f; // Reset timer
            currentIndex++;

            // Loop back to the start when reaching the end
            if (currentIndex >= arraySize) {
                currentIndex = 0; 
            }
        }

        // 2. Draw Current Element
        BeginDrawing();
            ClearBackground(RAYWHITE);
            
            DrawText(TextFormat("Current Number: %d", numbers[currentIndex]), 250, 200, 30, DARKGRAY);
            
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
