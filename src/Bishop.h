#pragma once

#include "Piece.h"

class Bishop : public Piece
{
private:
    virtual std::vector<Coordinate> GeneratePossibleMoves(const Board<Piece>& board) const override;
};