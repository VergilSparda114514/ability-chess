#include <raylib.h>

#include "Chess.h"
#include "ResourceManager.h"

int main()
{
    SetConfigFlags(FLAG_MSAA_4X_HINT | FLAG_VSYNC_HINT | FLAG_WINDOW_HIGHDPI);
    InitWindow(1920, 1080, "Chess");

    ResourceManager::Get().LoadAll("../res/");
    Board<Piece> board = FromFEN("rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR");

    while (!WindowShouldClose())
    {
        BeginDrawing();
        
        ClearBackground(GetColor(0x181818FF));
        
        board.Update();
        board.Render();

        EndDrawing();
    }

    CloseWindow();
}