#include "Chess.h"
#include "Board.h"

#include <cctype>
#include <memory>
#include <sstream>

Board<Piece> FromFEN(const std::string& fen)
{
    Board<Piece> board{};

    std::stringstream ss{ fen };
    std::string rank{};

    int i = 0;

    while (std::getline(ss, rank, '/'))
    {
        int x = 0;

        for (int j = 0; j < rank.length(); j++, x++)
        {
            char c = rank[j];

            if (c >= '0' && c <= '9')
            {
                x += std::stoi(rank.substr(j, 1)) - 1;
            }

            else
            {
                std::shared_ptr<Piece> piece{};
                Coordinate coordinate = { x, i };
                PieceColor color = std::isupper(c) ? PieceColor::White : PieceColor::Black;

                switch (std::tolower(c))
                {
                case 'p':
                    board.AddPiece(std::make_shared<Pawn>(color, coordinate));
                    break;
                case 'n':
                    board.AddPiece(std::make_shared<Knight>(color, coordinate));
                    break;
                case 'b':
                    board.AddPiece(std::make_shared<Bishop>(color, coordinate));
                    break;
                case 'r':
                    board.AddPiece(std::make_shared<Rook>(color, coordinate));
                    break;
                case 'q':
                    board.AddPiece(std::make_shared<Queen>(color, coordinate));
                    break;
                case 'k':
                    board.AddPiece(std::make_shared<King>(color, coordinate));
                    break;
                }
            }
        }

        i++;
    }

    return board;
}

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

bool HandlePromotion(PieceColor playerColor, Board<Piece> &board)
{   
    bool promoted = false;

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
            promoted = true;

            board.promoting = false;
            board.Capture(board.promotionSquare);
            board.AddPiece(std::make_shared<Queen>(playerColor, board.promotionSquare));
        }

        else if (ImageButton(rook, { GetScreenWidth() * 0.5f - rook.width, (GetScreenHeight() - rook.height) * 0.5f }))
        {
            promoted = true;

            board.promoting = false;
            board.Capture(board.promotionSquare);
            board.AddPiece(std::make_shared<Rook>(playerColor, board.promotionSquare));
        }

        else if (ImageButton(bishop, { GetScreenWidth() * 0.5f, (GetScreenHeight() - bishop.height) * 0.5f }))
        {
            promoted = true;

            board.promoting = false;
            board.Capture(board.promotionSquare);
            board.AddPiece(std::make_shared<Bishop>(playerColor, board.promotionSquare));
        }

        else if (ImageButton(knight, { GetScreenWidth() * 0.5f + knight.width, (GetScreenHeight() - knight.height) * 0.5f }))
        {
            promoted = true;

            board.promoting = false;
            board.Capture(board.promotionSquare);
            board.AddPiece(std::make_shared<Knight>(playerColor, board.promotionSquare));
        }
    }

    return promoted;
}