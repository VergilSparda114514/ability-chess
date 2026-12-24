#include "Rook.h"
#include "Piece.h"

Rook::Rook(PieceColor pieceColor, Coordinate coord)
{
    key = pieceColor == PieceColor::White ? "R" : "r";
    coordinate = coord;
    movement = Movement::Multiple | Movement::File | Movement::Rank;
    color = pieceColor;
}

void Rook::GenerateMoves(const Board<Piece> &board)
{
    Piece::GenerateMoves(board);
}