#pragma once

#include "Piece.h"

class Knight : public Piece
{
public:
    Knight(PieceColor pieceColor = PieceColor::White, Coordinate coord = {});

    virtual void GenerateMoves(const Board<Piece>& board) override;
};