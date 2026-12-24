#include "Knight.h"
#include "Piece.h"

Knight::Knight(PieceColor pieceColor, Coordinate coord)
{
    key = pieceColor == PieceColor::White ? "N" : "n";
    coordinate = coord;
    movement = Movement::Single | Movement::Jump;
    color = pieceColor;
}

void Knight::GenerateMoves(const Board<Piece> &board)
{
    Piece::GenerateMoves(board);
}