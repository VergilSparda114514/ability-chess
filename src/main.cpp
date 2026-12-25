#include <raylib.h>

#include "Chess.h"
#include "ResourceManager.h"

#include <iostream>

int main()
{
    SetConfigFlags(FLAG_MSAA_4X_HINT | FLAG_WINDOW_HIGHDPI);
    InitWindow(1920, 1080, "Chess");

    ResourceManager::Get().LoadAll("../res/");
    Board<Piece> board = FromFEN("rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR");

    bool player = true;

    while (!WindowShouldClose())
    {
        PieceColor playerColor = static_cast<PieceColor>(player);

        BeginDrawing();
        
        ClearBackground(GetColor(0x181818FF));

        if (IsKeyPressed(KEY_K))
        {
            player = !player;
        }
        
        if (board.Update(playerColor))
        {
            player = !player;
        }
        
        board.Render(playerColor);

        if (HandlePromotion(playerColor, board))
        {
            player = !player;
        }

        EndDrawing();
    }

    CloseWindow();
}