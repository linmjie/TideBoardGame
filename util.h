#ifndef UTIL_H
#define UTIL_H

#include <QObject>
#include <QQmlEngine>

class UTIL : public QObject
{
    Q_OBJECT
    QML_SINGLETON
    QML_ELEMENT

public:
    explicit UTIL(QObject *parent = nullptr);

public slots:
    int getBit(unsigned long long num, int shift);

signals:
};

#endif // UTIL_H
