#pragma once

#include "Piece.h"

class Pawn : public Piece
{
public:
    Pawn(PieceColor pieceColor = PieceColor::White, Coordinate coord = {});

    virtual void GenerateMoves(const Board<Piece>& board) override;
    virtual void Move(Coordinate coord, std::shared_ptr<Piece> capture, Board<Piece>& board) override;
private:
    Coordinate m_DoubleAdvance{};
    std::optional<Coordinate> m_EnPassant = std::nullopt;
};