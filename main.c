//memory tile game simulation


#include <raylib.h> //drawing library
#include <stdlib.h> //general utilities
#include <time.h> //time library
#include <math.h> //math library
#include <stdio.h> 




#define TILE_COUNT 9   // Number of tiles
#define MAX_MEMORY 1000 //maximum array size for memory of tiles




//------------------------------------------------------------------------------------
// Program main entry point
//------------------------------------------------------------------------------------
int main(void){
    // Initialization
    //--------------------------------------------------------------------------------------
    const int screenWidth = 400;
    const int screenHeight = 450;
    float blinkTime = 0.4f; //seconds
    int correctTiles = 0;
    SetRandomSeed(time(NULL));

    InitWindow(screenWidth, screenHeight, "Memory Tile");

    int memory[MAX_MEMORY];

    Color colors[TILE_COUNT] = {
        BLACK, BLACK, BLACK, BLACK, BLACK, BLACK, BLACK, BLACK, BLACK
    };

    Rectangle colorsRecs[TILE_COUNT] = { 0 };     // Rectangles array
    float recSize = 110.0f;
    float position_x = 20.0f;
    float x_space = 20.0f;
    float y_space = 20.0f;
    float position_y = 80.0f;

    // Fills colorsRecs data (for every rectangle)
    int cols = 3;
    for (int i = 0; i < TILE_COUNT; i++){
        //position
        colorsRecs[i].x = position_x + 100.0f *(i%cols) + x_space*(i%cols);
        colorsRecs[i].y = position_y + 100.0f *((int)i/cols) + y_space*((int)i/cols);
        printf("(%0.2f, %0.2f)\n", colorsRecs[i].x, colorsRecs[i].y);
        //size
        colorsRecs[i].width = recSize;
        colorsRecs[i].height = recSize;
    }

    //bool flags
    bool isBlinkRand = false;
    bool isWrong = false;
    bool isNext = false;
    bool pauseFlag = false;
    int count = 0;
    int num_match = 0;
    int tileNum = GetRandomValue(0,8);
    memory[count] = tileNum;


    float timeStart = GetTime(); //initial time
    float pauseTime;
    int colorState[TILE_COUNT] = { 0 };           // Color state: 0-DEFAULT, 1-MOUSE_HOVER

    Vector2 mousePoint = { 0.0f, 0.0f };

    SetTargetFPS(60);               // Set our game to run at 60 frames-per-second
    //--------------------------------------------------------------------------------------

    // Main game loop
    while (!WindowShouldClose())    // Detect window close button or ESC key
    {
        // Update
        //----------------------------------------------------------------------------------
        mousePoint = GetMousePosition();
        bool leftButtonDown = IsMouseButtonDown(MOUSE_BUTTON_LEFT);

        for (int i = 0; i < TILE_COUNT; i++){
            if (CheckCollisionPointRec(mousePoint, colorsRecs[i])){
                if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
                    if (colorState[memory[count-1]]){
                        num_match++;
                    }
                    else isWrong = true;
                }
                colorState[i] = 1;
            }
            else colorState[i] = 0;
        }


        if (IsKeyPressed(KEY_SPACE)){
            isBlinkRand = true;
        }

        if (isBlinkRand) {
            timeStart = GetTime(); //initial time
            count ++;
            tileNum = GetRandomValue(0,8); //random tile from 1-9 (0-8)
            memory[count] = tileNum;

            colors[memory[count-1]] = LIGHTGRAY;
            isBlinkRand = false;
        }

        //reset to all black after some time
        if ((GetTime() - timeStart) > blinkTime){
            for (int i = 0; i < TILE_COUNT; i++){
                colors[i] = BLACK;
            }
            pauseTime = GetTime();
            pauseFlag = true;
        }

        if (pauseFlag && (GetTime() - pauseTime) > 2*blinkTime){
            pauseTime = timeStart;
            if ((GetTime() - pauseTime) > 0.8f){
                isBlinkRand = true;
                pauseFlag = false;
            }
        }


        // Draw
        //----------------------------------------------------------------------------------
        BeginDrawing();

            ClearBackground(RAYWHITE);

            DrawText("Memory Tile", screenWidth*(0.35), screenHeight*(0.04), 20, BLACK);
            DrawText(TextFormat("Match count: %d", num_match), screenWidth*(0.4), screenHeight*(0.1), 10, BLACK);

            for (int i = 0; i < TILE_COUNT; i++){    // Draw all rectangles 
                DrawRectangleRec(colorsRecs[i], colors[i]);

                //hover mouse over square has color
                if (colorState[i]){
                    DrawRectangleRec(colorsRecs[i], Fade(BLUE, 0.72f));
                }
            }


        EndDrawing();
        //----------------------------------------------------------------------------------
    }

    // De-Initialization
    //--------------------------------------------------------------------------------------
    CloseWindow();                // Close window and OpenGL context

    return 0;
}