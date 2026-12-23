#pragma once

#include <algorithm>
#include <raylib.h>

#include <iostream>
#include <memory>
#include <vector>
#include <format>
#include <optional>

static constexpr int g_BoardWidth = 8;
static constexpr int g_BoardHeight = 8;
static constexpr float g_SquareSize = 135.0f;
static constexpr int g_FontSize = 20;
static constexpr int g_FontPadding = 4;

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

constexpr bool operator==(Coordinate x, Coordinate y) noexcept
{
    return x.x == y.x && x.y == y.y;
}

template <class Piece>
class Board
{
public:
    bool Update(PieceColor playerColor);
    void Render(PieceColor playerColor) const;

    void AddPiece(std::shared_ptr<Piece> piece);
    void GenerateMoves();

    std::optional<std::shared_ptr<Piece>> at(Coordinate coord) const noexcept;
    std::optional<std::shared_ptr<Piece>> at(int x, int y) const noexcept { return at({ x, y }); }

    static constexpr int GetWidth() noexcept { return g_BoardWidth; }
    static constexpr int GetHeight() noexcept { return g_BoardHeight; }
    
    static constexpr Coordinate MirrorCoordinate(Coordinate coordinate, bool mirrorY, PieceColor playerColor) noexcept;
    static constexpr Coordinate MirrorCoordinate(int x, int y, bool mirrorY, PieceColor playerColor) noexcept { return MirrorCoordinate({ x, y }, mirrorY, playerColor); }
private:
    PieceColor m_Turn = PieceColor::White;
    std::vector<std::shared_ptr<Piece>> m_Pieces{};

    std::shared_ptr<Piece> m_Selected = nullptr;
};

template <class Piece>
bool Board<Piece>::Update(PieceColor playerColor)
{
    auto [mouseX, mouseY] = GetMousePosition();
    int x = mouseX / g_SquareSize;
    int y = mouseY / g_SquareSize;

    if (IsMouseButtonPressed(0))
    {
        Coordinate coordinate = MirrorCoordinate(x, y, false, playerColor);
        
        if (m_Selected)
        {
            bool moved = false;

            for (Coordinate move : m_Selected->moves)
            {
                if (move == coordinate)
                {
                    moved = true;

                    std::shared_ptr<Piece> piece = at(move).value_or(nullptr);

                    if (piece)
                    {
                        m_Pieces.erase(std::ranges::find_if(m_Pieces, [piece](std::shared_ptr<Piece> ptr) { return ptr == piece; }));
                    }

                    m_Selected->coordinate = coordinate;
                    m_Selected->moved = true;
                    m_Selected = nullptr;
                    
                    GenerateMoves();

                    break;
                }
            }

            if (!moved)
            {
                auto piece = at(coordinate);

                if (piece)
                {
                    m_Selected = (*piece)->color == playerColor ? *piece : nullptr;
                }
            }

            return moved;
        }

        else
        {
            auto piece = at(coordinate);

            if (piece)
            {
                m_Selected = (*piece)->color == playerColor ? *piece : nullptr;
            }
        }
    }

    return false;
}

template <class Piece>
void Board<Piece>::Render(PieceColor playerColor) const
{
    for (int i = 0; i < g_BoardHeight; i++)
    {
        for (int j = 0; j < g_BoardWidth; j++)
        {
            Color color = (i + j) % 2 == 0 ? WHITE : BLUE;
            Color otherColor = (i + j) % 2 == 1 ? WHITE : BLUE;

            DrawRectangleRec({ .x = j * g_SquareSize, .y = i * g_SquareSize, .width = g_SquareSize, .height = g_SquareSize }, color);

            auto [file, rank] = MirrorCoordinate(j, i, true, playerColor);
            
            if (j == 0)
            {   
                DrawText(std::format("{}", rank + 1).c_str(), g_FontPadding, i * g_SquareSize, g_FontSize, otherColor);
            }

            if (i == 7)
            {
                float x = (j + 1) * g_SquareSize - (g_FontSize + g_FontPadding);
                float y = (i + 1) * g_SquareSize - (g_FontSize + g_FontPadding);

                DrawText(std::format("{}", static_cast<char>('a' + file)).c_str(), x, y, g_FontSize, otherColor);
            }
        }
    }

    for (const auto& piece : m_Pieces)
    {
        piece->Render(playerColor);
    }

    if (m_Selected)
    {
        for (Coordinate move : m_Selected->moves)
        {
            auto [x, y] = MirrorCoordinate(move, false, playerColor);
            DrawCircle((x + 0.5f) * g_SquareSize, (y + 0.5f) * g_SquareSize, g_SquareSize * 0.2f, GetColor(0x00000080));
        }
    }
}

template <class Piece>
void Board<Piece>::AddPiece(std::shared_ptr<Piece> piece)
{
    m_Pieces.emplace_back(std::move(piece));
    GenerateMoves();
}

template <class Piece>
void Board<Piece>::GenerateMoves()
{
    for (const auto& piece : m_Pieces)
    {
        piece->GenerateMoves(*this);
    }
}

template <class Piece>
std::optional<std::shared_ptr<Piece>> Board<Piece>::at(Coordinate coord) const noexcept
{
    for (const auto& piece : m_Pieces)
    {
        if (piece->coordinate == coord)
        {
            return piece;
        }
    }

    return std::nullopt;
}

template <class Piece>
constexpr Coordinate Board<Piece>::MirrorCoordinate(Coordinate coordinate, bool mirrorY, PieceColor playerColor) noexcept
{
    bool mirrorX = false;

    if (playerColor == PieceColor::Black)
    {
        mirrorX = !mirrorX;
        mirrorY = !mirrorY;
    }

    int x = mirrorX ? GetWidth() - coordinate.x - 1 : coordinate.x;
    int y = mirrorY ? GetHeight() - coordinate.y - 1 : coordinate.y;

    return { x, y };
}