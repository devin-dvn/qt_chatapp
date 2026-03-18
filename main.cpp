#ifndef PROJECT_VERSION
#define PROJECT_VERSION "0.0.0-unknown"
#endif

#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    QQmlApplicationEngine engine;
    QObject::connect(
        &engine,
        &QQmlApplicationEngine::objectCreationFailed,
        &app,
        []() { QCoreApplication::exit(-1); },
        Qt::QueuedConnection);
    engine.loadFromModule("qt_chat", "Main");

    // engine.rootContext()->setContextProperty("APP_VERSION", "0.0.1");
    // CMake에서 주입된 PROJECT_VERSION 매크로를 QML 변수로 변환
    engine.rootContext()->setContextProperty("PROJECT_VERSION", PROJECT_VERSION);
    app.setApplicationVersion(PROJECT_VERSION);

    return QCoreApplication::exec();
}
