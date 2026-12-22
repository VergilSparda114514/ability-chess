#include "Piece.h"
#include "ResourceManager.h"
#include "raylib.h"

std::vector<Coordinate> Piece::GenerateLegalMoves(const Board<Piece>& board) const
{
    return GeneratePossibleMoves(board);
}

void Piece::Render() const
{
    DrawTexture(*ResourceManager::Get().GetTexture(key), x * 135, y * 135, WHITE);
}