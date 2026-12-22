#include "Knight.h"

std::vector<Coordinate> Knight::GeneratePossibleMoves(const Board<Piece> &board) const
{
    return Piece::GeneratePossibleMoves(board);
}