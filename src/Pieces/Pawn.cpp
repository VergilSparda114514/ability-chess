#include "Pawn.h"

void Pawn::GenerateMoves(const Board<Piece> &board)
{
    moves.clear();
    
    int direction = color == PieceColor::White ? -1 : 1;
    Coordinate move{ coordinate.x, coordinate.y + direction };

    if (!board.at(move))
    {
        moves.emplace_back(move);
        
        if (!moved && !board.at(move.x, move.y + direction))
        {
            moves.emplace_back(move.x, move.y + direction);
        }
    }

    auto captureLeft = board.at(move.x - 1, move.y);
    auto captureRight = board.at(move.x + 1, move.y);

    if (captureLeft)
    {
        if (captureLeft->get()->color != color)
        {
            moves.emplace_back(move.x - 1, move.y);
        }
    }

    if (captureRight)
    {
        if (captureRight->get()->color != color)
        {
            moves.emplace_back(move.x + 1, move.y);
        }
    }
}