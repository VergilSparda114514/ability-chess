#include "Chess.h"
#include "Board.h"

#include <cctype>
#include <memory>
#include <sstream>

Board<Piece> FromFEN(const std::string& fen)
{
    Board<Piece> board{};

    std::stringstream ss{ fen };
    std::string rank{};

    int i = 0;

    while (std::getline(ss, rank, '/'))
    {
        int x = 0;

        for (int j = 0; j < rank.length(); j++, x++)
        {
            char c = rank[j];

            if (c >= '0' && c <= '9')
            {
                x += std::stoi(rank.substr(j, 1)) - 1;
            }

            else
            {
                std::shared_ptr<Piece> piece{};
                Coordinate coordinate = { x, i };
                PieceColor color = std::isupper(c) ? PieceColor::White : PieceColor::Black;

                switch (std::tolower(c))
                {
                case 'p':
                    board.AddPiece(std::make_shared<Pawn>(color, coordinate));
                    break;
                case 'n':
                    board.AddPiece(std::make_shared<Knight>(color, coordinate));
                    break;
                case 'b':
                    board.AddPiece(std::make_shared<Bishop>(color, coordinate));
                    break;
                case 'r':
                    board.AddPiece(std::make_shared<Rook>(color, coordinate));
                    break;
                case 'q':
                    board.AddPiece(std::make_shared<Queen>(color, coordinate));
                    break;
                case 'k':
                    board.AddPiece(std::make_shared<King>(color, coordinate));
                    break;
                }
            }
        }

        i++;
    }

    return board;
}