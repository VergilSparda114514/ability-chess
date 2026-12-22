#include "Bishop.h"

std::vector<Coordinate> Bishop::GeneratePossibleMoves(const Board<Piece> &board) const
{
    return Piece::GeneratePossibleMoves(board);
}