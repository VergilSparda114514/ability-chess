#pragma once

#include "Piece.h"

class Rook : public Piece
{
public:
    Rook(PieceColor pieceColor = PieceColor::White, Coordinate coord = {});

    virtual void GenerateMoves(const Board<Piece>& board) override;
};