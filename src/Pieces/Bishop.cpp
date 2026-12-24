#include "Bishop.h"

Bishop::Bishop(PieceColor pieceColor, Coordinate coord)
{
    key = pieceColor == PieceColor::White ? "B" : "b";
    coordinate = coord;
    movement = Movement::Multiple | Movement::Diagonal;
    color = pieceColor;
}

void Bishop::GenerateMoves(const Board<Piece> &board)
{
    Piece::GenerateMoves(board);
}