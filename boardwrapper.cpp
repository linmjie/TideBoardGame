#include "boardwrapper.h"

BoardWrapper::BoardWrapper(QObject *parent)
    : QObject{parent},
    board(),
    m_isWhite(true)
{
    this->stringifiedPieces = this->getPiecesAsStrings();
}

void BoardWrapper::makeMove(int origin, int destination) {
    const board::piece piece = this->board.getPieces()[origin];
    board::move move = {piece, static_cast<byte>(origin), static_cast<byte>(destination)};
    this->board.makeMove(move);

    this->m_isWhite = !this->m_isWhite;
    this->stringifiedPieces = this->getPiecesAsStrings();

    emit isWhiteChanged();
    emit boardChanged();
}

void BoardWrapper::setMoveBitboard(int pos) {
    this->moveBitboard = this->board.getMoveMask(pos);
    emit validMovesChanged();
}

void BoardWrapper::resetMoveBitboard() {
    this->moveBitboard = 0;
    emit validMovesChanged();
}

bool BoardWrapper::isInMoveBitboard(int pos) {
    return (this->moveBitboard >> pos) & 1;
}

QString BoardWrapper::getPiece(int pos) {
    return this->stringifiedPieces[pos];
}

QString BoardWrapper::getPieceResource(board::piece piece) {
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

int BoardWrapper::getMoveBitboardAtPos(int pos) {
    return this->board.getMoveMask(pos);
}

std::array<QString, 49> BoardWrapper::getPiecesAsStrings() {
    auto pieces = this->board.getPieces();
    std::array<QString, 49> ret = {};
    for (int i = 0; i < pieces.size(); i++) {
        ret[i] = this->getPieceResource(pieces[i]);
    }
    return ret;
}

bool BoardWrapper::isWhite() const
{
    return m_isWhite;
}
