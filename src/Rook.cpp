#include "Rook.h"

std::vector<Coordinate> Rook::GeneratePossibleMoves(const Board<Piece> &board) const
{
    return Piece::GeneratePossibleMoves(board);
}