#pragma once

#include "Piece.h"

class Pawn : public Piece
{
private:
    virtual std::vector<Coordinate> GeneratePossibleMoves(const Board<Piece>& board) const override;
};