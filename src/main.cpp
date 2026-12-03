#include <raylib.h>

int main()
{
    InitWindow(1280,720,"Particle Playground");

    while(!WindowShouldClose())
    {

        BeginDrawing();

        ClearBackground(DARKGRAY);

        EndDrawing();
    }

    CloseWindow();

    return 0;
}