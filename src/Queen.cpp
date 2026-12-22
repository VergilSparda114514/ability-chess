#include "Queen.h"

std::vector<Coordinate> Queen::GeneratePossibleMoves(const Board<Piece> &board) const
{
    return Piece::GeneratePossibleMoves(board);
}