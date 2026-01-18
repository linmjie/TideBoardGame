#ifndef BOARDWRAPPER_H
#define BOARDWRAPPER_H

#include <QObject>
#include <QQmlEngine>
#include "board/board.h"

class BoardWrapper : public QObject
{
    Q_OBJECT
    QML_SINGLETON
    QML_ELEMENT

    Q_PROPERTY(bool isWhite READ isWhite NOTIFY isWhiteChanged FINAL)

    Board board;
    std::array<QString, 49> stringifiedPieces;
    unsigned long long moveBitboard;
public:
    explicit BoardWrapper(QObject *parent = nullptr);

    bool isWhite() const;

public slots:
    void setMoveBitboard(int pos);
    void resetMoveBitboard();
    bool isInMoveBitboard(int pos);
    void makeMove(int origin, int destination);
    QString getPiece(int pos);

signals:
    void isWhiteChanged();
    void boardChanged();
    void validMovesChanged();

private:
    int getMoveBitboardAtPos(int pos);
    QString getPieceResource(board::piece piece);
    std::array<QString, 49> getPiecesAsStrings();
    bool m_isWhite;
};

#endif // BOARDWRAPPER_H
