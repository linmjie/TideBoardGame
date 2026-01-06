#ifndef CONTROLLEDBOARD_H
#define CONTROLLEDBOARD_H

#include <QObject>
#include <QQmlEngine>
#include "board/board.h"

class ControlledBoard : public QObject
{
    Q_OBJECT
    QML_SINGLETON
    QML_ELEMENT

    Q_PROPERTY(bool isWhite READ isWhite NOTIFY isWhiteChanged FINAL)

    Board board;
public:
    explicit ControlledBoard(QObject *parent = nullptr);

    bool isWhite() const;

public slots:
    void makeMove(int origin, int destination);
    QString getPieceResource(int pos);
    int getMoveBitboardAtPos(int pos);

signals:
    void isWhiteChanged();
    void boardChanged();
private:
    bool m_isWhite;
};

#endif // CONTROLLEDBOARD_H
