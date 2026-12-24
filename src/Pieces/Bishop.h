#pragma once

#include "Piece.h"

class Bishop : public Piece
{
public:
    Bishop(PieceColor pieceColor = PieceColor::White, Coordinate coord = {});
    
    virtual void GenerateMoves(const Board<Piece>& board) override;
};