#pragma once

#include "Piece.h"

class Queen : public Piece
{
protected:
    virtual std::vector<Coordinate> GeneratePossibleMoves(const Board<Piece>& board) const override;
};