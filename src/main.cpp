#include <raylib.h>

#include "Board.h"
#include "Chess.h"
#include "ResourceManager.h"

#include <iostream>

static bool ImageButton(Texture2D texture, Vector2 position)
{
    Rectangle rect = { position.x, position.y, static_cast<float>(texture.width), static_cast<float>(texture.height) };

    bool hovered = false;
    bool pressed = false;

    if (CheckCollisionPointRec(GetMousePosition(), rect))
    {
        hovered = true;

        if (IsMouseButtonPressed(0))
        {
            pressed = true;
        }
    }

    DrawTexture(texture, position.x, position.y, hovered ? GetColor(0x999999FF) : WHITE);

    return pressed;
}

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

        if (board.promoting)
        {
            DrawRectangleRec({ 0, 0, 1.0f * GetScreenWidth(), 1.0f * GetScreenHeight() }, GetColor(0x00000080));

            float backgroundWidth = 600.0f;
            float backgroundHeight = 200.0f;

            DrawRectangleRounded({ (GetScreenWidth() - backgroundWidth) * 0.5f, (GetScreenHeight() - backgroundHeight) * 0.5f, backgroundWidth, backgroundHeight }, 0.15f, 15, WHITE);

            Texture2D queen = *ResourceManager::Get().GetTexture(playerColor == PieceColor::White ? "Q" : "q");
            Texture2D rook = *ResourceManager::Get().GetTexture(playerColor == PieceColor::White ? "R" : "r");
            Texture2D bishop = *ResourceManager::Get().GetTexture(playerColor == PieceColor::White ? "B" : "b");
            Texture2D knight = *ResourceManager::Get().GetTexture(playerColor == PieceColor::White ? "N" : "n");
            
            if (ImageButton(queen, { GetScreenWidth() * 0.5f - queen.width * 2, (GetScreenHeight() - queen.height) * 0.5f }))
            {
                board.promoting = false;
                board.Capture(board.promotionSquare);
                board.AddPiece(std::make_shared<Queen>(playerColor, board.promotionSquare));
            }

            else if (ImageButton(rook, { GetScreenWidth() * 0.5f - rook.width, (GetScreenHeight() - rook.height) * 0.5f }))
            {
                board.promoting = false;
                board.Capture(board.promotionSquare);
                board.AddPiece(std::make_shared<Rook>(playerColor, board.promotionSquare));
            }

            else if (ImageButton(bishop, { GetScreenWidth() * 0.5f, (GetScreenHeight() - bishop.height) * 0.5f }))
            {
                board.promoting = false;
                board.Capture(board.promotionSquare);
                board.AddPiece(std::make_shared<Bishop>(playerColor, board.promotionSquare));
            }

            else if (ImageButton(knight, { GetScreenWidth() * 0.5f + knight.width, (GetScreenHeight() - knight.height) * 0.5f }))
            {
                board.promoting = false;
                board.Capture(board.promotionSquare);
                board.AddPiece(std::make_shared<Knight>(playerColor, board.promotionSquare));
            }
        }

        EndDrawing();
    }

    CloseWindow();
}