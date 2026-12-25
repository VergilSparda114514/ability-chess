#pragma once

#include "../Board.h"

#include <cstdint>
#include <memory>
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
    virtual void GenerateMoves(const Board<Piece>& board);
    virtual void Move(Coordinate coord, std::shared_ptr<Piece> capture, Board<Piece>& board);
    
    void Render(PieceColor playerColor) const;
public:
    std::string key{};
    std::vector<Coordinate> moves{};
    
    Coordinate coordinate{};
    bool moved = false;

    uint32_t movement = Movement::None;
    PieceColor color = PieceColor::White;
};