#include "Pawn.h"

std::vector<Coordinate> Pawn::GeneratePossibleMoves(const Board<Piece> &board) const
{
    return Piece::GeneratePossibleMoves(board);
}