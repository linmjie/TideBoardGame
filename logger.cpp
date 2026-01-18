#include "logger.h"
#include "./board/board.h"

#include <iostream>

LOGGER::LOGGER(QObject *parent)
    : QObject{parent}
{}

void LOGGER::print(QString str) {
    std::cout << str.toStdString() << '\n';
}

void LOGGER::printBitboard(unsigned long long board) {
    board::printBitBoard(board);
}
