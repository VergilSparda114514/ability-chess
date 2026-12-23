#include "Chess.h"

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
        for (int j = 0; j < rank.length(); j++)
        {
            char c = rank[j];

            if (c >= '0' && c <= '9')
            {
                j += std::stoi(rank.substr(j, 1)) - 1;
            }

            else
            {
                std::shared_ptr<Piece> piece{};

                switch (std::tolower(c))
                {
                case 'p':
                    piece = std::make_shared<Pawn>();
                    piece->movement = Movement::Single | Movement::File;

                    break;
                case 'n':
                    piece = std::make_shared<Knight>();
                    piece->movement = Movement::Single | Movement::Jump;
                    
                    break;
                case 'b':
                    piece = std::make_shared<Bishop>();
                    piece->movement = Movement::Multiple | Movement::Diagonal;
                    
                    break;
                case 'r':
                    piece = std::make_shared<Rook>();
                    piece->movement = Movement::Multiple | Movement::File | Movement::Rank;
                    
                    break;
                case 'q':
                    piece = std::make_shared<Queen>();
                    piece->movement = Movement::Multiple | Movement::File | Movement::Rank | Movement::Diagonal;
                    
                    break;
                case 'k':
                    piece = std::make_shared<King>();
                    piece->movement = Movement::Single | Movement::File | Movement::Rank | Movement::Diagonal;
                    
                    break;
                }
                
                piece->key = c;
                piece->color = std::islower(c) ? PieceColor::Black : PieceColor::White;
                piece->coordinate = { j, i };

                board.AddPiece(std::move(piece));
            }
        }

        i++;
    }

    return board;
}