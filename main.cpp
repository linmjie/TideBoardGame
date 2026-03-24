#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QIcon>

#include <iostream>

class QtStreamBuf : public std::streambuf
{
public:
    QtStreamBuf() = default;

protected:
    // This is called when a character is inserted into the stream
    virtual int_type overflow(int_type c) override {
        if (c != EOF) {
            buffer += static_cast<char>(c);
            if (c == '\n') {  // Flush on newline
                flushBuffer();
            }
        }
        return c;
    }

    virtual int sync() override {
        flushBuffer();
        return 0;
    }

private:
    std::string buffer;

    void flushBuffer() {
        if (!buffer.empty()) {
            qInfo() << QString::fromStdString(buffer);
            buffer.clear();
        }
    }
};

int main(int argc, char *argv[])
{
    QtStreamBuf qtStreamBuf;
    std::cout.rdbuf(&qtStreamBuf);

    QGuiApplication app(argc, argv);

    app.setWindowIcon(QIcon(":Tide_Game/assets/images/white_pawn.png"));

    QQmlApplicationEngine engine;
    QObject::connect(
        &engine,
        &QQmlApplicationEngine::objectCreationFailed,
        &app,
        []() { QCoreApplication::exit(-1); },
        Qt::QueuedConnection);
    engine.loadFromModule("TideBoardGame", "Main");

    return app.exec();
}
