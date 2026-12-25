#include "Pawn.h"
#include "Piece.h"
#include <cctype>
#include <ios>
#include <iostream>
#include <memory>
#include <optional>

Pawn::Pawn(PieceColor pieceColor, Coordinate coord)
{
    key = pieceColor == PieceColor::White ? "P" : "p";
    coordinate = coord;
    movement = Movement::Single | Movement::Rank;
    color = pieceColor;
}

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
            m_DoubleAdvance = { move.x, move.y + direction };
            moves.emplace_back(m_DoubleAdvance);
        }
    }
    
    if (m_EnPassant)
    {
        moves.emplace_back(*m_EnPassant);
        m_EnPassant = std::nullopt;
    }

    std::shared_ptr<Piece> captureLeft = board.at(move.x - 1, move.y);
    std::shared_ptr<Piece> captureRight = board.at(move.x + 1, move.y);

    if (captureLeft)
    {
        if (captureLeft->color != color)
        {
            moves.emplace_back(move.x - 1, move.y);
        }
    }

    if (captureRight)
    {
        if (captureRight->color != color)
        {
            moves.emplace_back(move.x + 1, move.y);
        }
    }
}

void Pawn::Move(Coordinate coord, std::shared_ptr<Piece> capture, Board<Piece>& board)
{
    bool isCapture = capture != nullptr;
    bool enPassant = !moved && coord == m_DoubleAdvance;

    Piece::Move(coord, capture, board);

    Coordinate behind = { coordinate.x, coordinate.y + (color == PieceColor::White ? 1 : -1) };
    std::shared_ptr<Pawn> enPassantCapture = std::dynamic_pointer_cast<Pawn>(board.at(behind));

    if (!isCapture && enPassantCapture && enPassantCapture->color != color)
    {
        board.Capture(behind);
    }

    if (enPassant)
    {
        std::shared_ptr<Pawn> left = std::dynamic_pointer_cast<Pawn>(board.at(coordinate.x - 1, coordinate.y));
        std::shared_ptr<Pawn> right = std::dynamic_pointer_cast<Pawn>(board.at(coordinate.x + 1, coordinate.y));

        if (left && left->color != color)
        {
            left->m_EnPassant = { coordinate.x, coordinate.y + (color == PieceColor::White ? 1 : -1) };
        }

        if (right && right->color != color)
        {
            right->m_EnPassant = { coordinate.x, coordinate.y + (color == PieceColor::White ? 1 : -1) };
        }
    }

    int promotionY = color == PieceColor::White ? 0 : board.GetHeight() - 1;

    if (coord.y == promotionY)
    {
        board.Promote(coordinate);
    }
}