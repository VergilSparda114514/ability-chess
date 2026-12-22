#pragma once

#include "Board.h"

#include <cstdint>
#include <vector>

enum Movement : uint32_t
{
    None = 0,
    Single = 1 << 0,
    Multiple = 1 << 1,
    File = 1 << 2,
    Rank = 1 << 3,
    Diagonal = 1 << 4,
    Jump = 1 << 5,
};

class Piece
{
public:
    std::vector<Coordinate> GenerateLegalMoves(const Board<Piece>& board) const;
    void Render() const;
protected:
    virtual std::vector<Coordinate> GeneratePossibleMoves(const Board<Piece>& board) const = 0;
public:
    std::string key{};
    
    union
    {
        Coordinate coordinate{};
        struct
        {
            int x;
            int y;
        };
    };

    bool moved = false;

    uint32_t movement = Movement::None;
    PieceColor color = PieceColor::White;
};