#ifndef LOGGER_H
#define LOGGER_H

#include <QObject>
#include <QQmlEngine>

class LOGGER : public QObject
{
    Q_OBJECT
    QML_SINGLETON
    QML_ELEMENT

public:
    explicit LOGGER(QObject *parent = nullptr);

public slots:
    void print(QString);
    void printBitboard(unsigned long long board);

signals:
};

#endif // LOGGER_H
