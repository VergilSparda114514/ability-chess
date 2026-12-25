#include "Piece.h"

#include "../ResourceManager.h"

#include <array>
#include <cstddef>
#include <memory>

static constexpr std::array<Coordinate, 2> fileDirections = { Coordinate{ 0, -1 }, Coordinate{ 0, 1 } };
static constexpr std::array<Coordinate, 2> rankDirections = { Coordinate{ -1, 0 }, Coordinate{ 1, 0 } };
static constexpr std::array<Coordinate, 4> diagonalDirections = 
    {
        Coordinate{ -1, -1 },
        Coordinate{  1,  1 },
        Coordinate{  1, -1 },
        Coordinate{ -1,  1 },
    };
static constexpr std::array<Coordinate, 8> jumpDirections = 
    {
        Coordinate{ -1,  2 },
        Coordinate{  1,  2 },
        Coordinate{ -1, -2 },
        Coordinate{  1, -2 },
        Coordinate{  2, -1 },
        Coordinate{  2,  1 },
        Coordinate{ -2, -1 },
        Coordinate{ -2,  1 },
    };

template <size_t Length>
static void GetPossibleMoves(Coordinate coordinate, const std::array<Coordinate, Length>& directions, bool single, PieceColor color, const Board<Piece>& board, std::vector<Coordinate>& moves)
{
    for (Coordinate direction : directions)
    {
        int x = coordinate.x + direction.x;
        int y = coordinate.y + direction.y;

        while (x >= 0 && x < board.GetWidth() && y >= 0 && y < board.GetHeight())
        {
            std::shared_ptr<Piece> piece = board.at(x, y);
            
            if (piece)
            {
                if (piece->color != color)
                {
                    moves.emplace_back(x, y);
                }

                break;
            }

            moves.emplace_back(x, y);

            if (single)
            {
                break;
            }

            x += direction.x;
            y += direction.y;
        }
    }
}

void Piece::Move(Coordinate coord, std::shared_ptr<Piece> capture, Board<Piece>& board)
{
    if (capture)
    {
        board.Capture(coord);
    }

    coordinate = coord;
    moved = true;
}

void Piece::GenerateMoves(const Board<Piece>& board)
{
    moves.clear();
    
    if (movement & Movement::File)
    {
        GetPossibleMoves(coordinate, fileDirections, movement & Movement::Single, color, board, moves);
    }

    if (movement & Movement::Rank)
    {
        GetPossibleMoves(coordinate, rankDirections, movement & Movement::Single, color, board, moves);
    }

    if (movement & Movement::Diagonal)
    {
        GetPossibleMoves(coordinate, diagonalDirections, movement & Movement::Single, color, board, moves);
    }

    if (movement & Movement::Jump)
    {
        GetPossibleMoves(coordinate, jumpDirections, movement & Movement::Single, color, board, moves);
    }
}

void Piece::Render(PieceColor playerColor) const
{
    auto [x, y] = Board<Piece>::MirrorCoordinate(coordinate, false, playerColor);
    DrawTexture(*ResourceManager::Get().GetTexture(key), x * 135, y * 135, WHITE);
}