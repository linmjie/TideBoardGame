#include "util.h"

UTIL::UTIL(QObject *parent)
    : QObject{parent}
{}

//Yes I made a function for this
//There's no way to get 64 bit integers in the embedded Javascript okay
int UTIL::getBit(unsigned long long num, int shift) {
    return (num >> shift) & 1;
}
