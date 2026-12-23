#pragma once

#include "Piece.h"

class Knight : public Piece
{
public:
    virtual void GenerateMoves(const Board<Piece>& board) override;
};