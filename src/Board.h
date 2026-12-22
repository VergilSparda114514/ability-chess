#pragma once

#include <raylib.h>

#include <memory>
#include <vector>
#include <format>

enum class PieceColor : bool
{
    Black = 0,
    White = 1,
};

struct Coordinate
{
    int x = 0;
    int y = 0;
};

static constexpr int g_BoardWidth = 8;
static constexpr int g_BoardHeight = 8;
static constexpr float g_SquareSize = 135.0f;
static constexpr int g_FontSize = 20;
static constexpr int g_FontPadding = 4;

template <class Piece>
class Board
{
public:
    void Update();
    void Render() const;

    void AddPiece(std::unique_ptr<Piece> piece)
    {
        m_Pieces.emplace_back(std::move(piece));
    }
private:
    PieceColor m_Turn = PieceColor::White;
    std::vector<std::unique_ptr<Piece>> m_Pieces{};
};

template <class Piece>
void Board<Piece>::Update()
{
    
}

template <class Piece>
void Board<Piece>::Render() const
{
    for (int i = 0; i < g_BoardHeight; i++)
    {
        for (int j = 0; j < g_BoardWidth; j++)
        {
            Color color = (i + j) % 2 == 1 ? WHITE : BLUE;
            Color otherColor = (i + j) % 2 == 0 ? WHITE : BLUE;
            DrawRectangleRec({ .x = j * g_SquareSize, .y = i * g_SquareSize, .width = g_SquareSize, .height = g_SquareSize }, color);
            
            if (j == 0)
            {
                DrawText(std::format("{}", 8 - i).c_str(), g_FontPadding, i * g_SquareSize, g_FontSize, otherColor);
            }

            if (i == 7)
            {
                float x = (j + 1) * g_SquareSize - (g_FontSize + g_FontPadding);
                float y = (i + 1) * g_SquareSize - (g_FontSize + g_FontPadding);
                DrawText(std::format("{}", static_cast<char>('a' + j)).c_str(), x, y, g_FontSize, otherColor);
            }
        }
    }

    for (const auto& piece : m_Pieces)
    {
        piece->Render();
    }
}