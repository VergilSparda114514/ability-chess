#pragma once

#include "Piece.h"

class Pawn : public Piece
{
public:
    virtual void GenerateMoves(const Board<Piece>& board) override;
};