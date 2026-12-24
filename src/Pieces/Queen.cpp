#include "Queen.h"
#include "Piece.h"

Queen::Queen(PieceColor pieceColor, Coordinate coord)
{
    key = pieceColor == PieceColor::White ? "Q" : "q";
    coordinate = coord;
    movement = Movement::Multiple | Movement::File | Movement::Rank | Movement::Diagonal;
    color = pieceColor;
}

void Queen::GenerateMoves(const Board<Piece> &board)
{
    Piece::GenerateMoves(board);
}