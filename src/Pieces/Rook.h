#pragma once

#include "Piece.h"

class Rook : public Piece
{
public:
    virtual void GenerateMoves(const Board<Piece>& board) override;
};