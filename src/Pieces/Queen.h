#pragma once

#include "Piece.h"

class Queen : public Piece
{
public:
    virtual void GenerateMoves(const Board<Piece>& board) override;
};