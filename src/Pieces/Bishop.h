#pragma once

#include "Piece.h"

class Bishop : public Piece
{
public:
    virtual void GenerateMoves(const Board<Piece>& board) override;
};