#include "controlledboard.h"

ControlledBoard::ControlledBoard(QObject *parent)
    : QObject{parent},
    board(),
    m_isWhite(true)
{}

void ControlledBoard::makeMove(int origin, int destination) {
    const board::piece piece = this->board.getPieces()[origin];
    board::move move = {piece, static_cast<byte>(origin), static_cast<byte>(destination)};
    this->board.makeMove(move);
    this->m_isWhite = !this->m_isWhite;

    emit isWhiteChanged();
    emit boardChanged();
}

QString ControlledBoard::getPieceResource(int pos) {
    const board::piece piece = this->board.getPieces()[pos];
    switch (piece) {
        case board::w_general: return "white_general";
        case board::w_officer: return "white_officer";
        case board::w_rook: return "white_rook";
        case board::w_knight: return "white_knight";
        case board::w_pawn: return "white_pawn";
        case board::b_general: return "black_general";
        case board::b_officer: return "black_officer";
        case board::b_rook: return "black_rook";
        case board::b_knight: return "black_knight";
        case board::b_pawn: return "black_pawn";
        case board::none: return ""; //Empty move bitboard
    }
    assert(false);
}

int ControlledBoard::getMoveBitboardAtPos(int pos) {
    return this->board.getMoveMask(pos);
}

bool ControlledBoard::isWhite() const
{
    return m_isWhite;
}
