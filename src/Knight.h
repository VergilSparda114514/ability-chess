#pragma once

#include "Piece.h"

class Knight : public Piece
{
private:
    virtual std::vector<Coordinate> GeneratePossibleMoves(const Board<Piece>& board) const override;
};