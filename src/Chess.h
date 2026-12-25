#include "Pieces/Pawn.h"
#include "Pieces/Knight.h"
#include "Pieces/Bishop.h"
#include "Pieces/Rook.h"
#include "Pieces/Queen.h"
#include "Pieces/King.h"

Board<Piece> FromFEN(const std::string& fen);
bool HandlePromotion(PieceColor playerColor, Board<Piece>& board);