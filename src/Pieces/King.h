#pragma once

#include "Piece.h"

class King : public Piece
{
public:
    King(PieceColor pieceColor = PieceColor::White, Coordinate coord = {});

    virtual void GenerateMoves(const Board<Piece>& board) override;
    virtual void Move(Coordinate coord, std::shared_ptr<Piece> capture, Board<Piece>& board) override;
private:
    void TryCastle(int direction, int length, const Board<Piece>& board);

    std::vector<std::tuple<Coordinate, int, std::shared_ptr<Piece>>> m_Castles{};
};