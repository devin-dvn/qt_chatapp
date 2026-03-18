#ifndef PROJECT_VERSION
#define PROJECT_VERSION "0.0.0-unknown"
#endif

#include "DatabaseManager.h" // 추가!
#include "UserModel.h"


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

    // 1. DB 초기화 및 데이터 생성 (이전 단계 코드)
    if (DatabaseManager::init()) {
        DatabaseManager::seedData();
    }

    // 2. 모델 생성 및 데이터 로드
    UserModel* userModel = new UserModel();
    userModel->loadFromDb();

    // 3. QML에 모델 전달
    engine.rootContext()->setContextProperty("userModel", userModel);

    // engine.rootContext()->setContextProperty("APP_VERSION", "0.0.1");
    // CMake에서 주입된 PROJECT_VERSION 매크로를 QML 변수로 변환
    engine.rootContext()->setContextProperty("PROJECT_VERSION", PROJECT_VERSION);
    app.setApplicationVersion(PROJECT_VERSION);

    //

    return QCoreApplication::exec();
}
