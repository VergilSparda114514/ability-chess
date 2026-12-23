#pragma once

#include "Piece.h"

class King : public Piece
{
public:
    virtual void GenerateMoves(const Board<Piece>& board) override;
};