#include "King.h"

std::vector<Coordinate> King::GeneratePossibleMoves(const Board<Piece> &board) const
{
    return Piece::GeneratePossibleMoves(board);
}