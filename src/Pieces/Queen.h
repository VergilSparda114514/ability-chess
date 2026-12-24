#pragma once

#include "Piece.h"

class Queen : public Piece
{
public:
    Queen(PieceColor pieceColor = PieceColor::White, Coordinate coord = {});

    virtual void GenerateMoves(const Board<Piece>& board) override;
};