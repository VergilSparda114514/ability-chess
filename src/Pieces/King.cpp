#include "King.h"

#include <memory>

King::King(PieceColor pieceColor, Coordinate coord)
{
    key = pieceColor == PieceColor::White ? "K" : "k";
    coordinate = coord;
    movement = Movement::Single | Movement::File | Movement::Rank | Movement::Diagonal;
    color = pieceColor;
}

void King::GenerateMoves(const Board<Piece> &board)
{
    Piece::GenerateMoves(board);

    if (!moved)
    {
        m_Castles.clear();

        TryCastle(1, 3, board); // O-O
        TryCastle(-1, 4, board); // O-O-O
    }
}

void King::Move(Coordinate coord, std::shared_ptr<Piece> capture, Board<Piece>& board)
{
    Piece::Move(coord, capture, board);
    
    for (auto& castle : m_Castles)
    {
        if (std::get<0>(castle) == coord)
        {
            std::get<2>(castle)->Move({ coordinate.x + std::get<1>(castle), coordinate.y }, capture, board);
        }
    }
}

void King::TryCastle(int direction, int length, const Board<Piece>& board)
{
    bool vacant = true;

    for (int i = 1; i < length; i++)
    {
        if (board.at(coordinate.x + i * direction, coordinate.y))
        {
            vacant = false;
            break;
        }
    }

    if (vacant)
    {
        std::shared_ptr<Piece> rook = board.at(coordinate.x + length * direction, coordinate.y);

        if (rook && !rook->moved)
        {
            moves.emplace_back(coordinate.x + 2 * direction, coordinate.y);
            m_Castles.emplace_back(Coordinate{ coordinate.x + 2 * direction, coordinate.y }, -direction, rook);
        }
    }
}