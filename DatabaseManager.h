#ifndef DATABASEMANAGER_H
#define DATABASEMANAGER_H

#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QDateTime>
#include <QDebug>

class DatabaseManager {
public:
    static bool init() {
        QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE");
        db.setDatabaseName("messenger.db");

        if (!db.open()) {
            qDebug() << "DB 연결 실패:" << db.lastError().text();
            return false;
        }

        QSqlQuery query;
        // 사용자 테이블 생성
        query.exec("CREATE TABLE IF NOT EXISTS users (id INTEGER PRIMARY KEY, name TEXT, role TEXT)");
        return true;
    }

    static void seedData() {
        QSqlQuery checkQuery("SELECT COUNT(*) FROM users");
        if (checkQuery.next() && checkQuery.value(0).toInt() > 0) return; // 이미 데이터가 있으면 중단

        QSqlQuery query;
        query.prepare("INSERT INTO users (name, role) VALUES (?, ?)");
        for(int i=1; i<=20; ++i) {
            query.addBindValue(QString("사용자 %1").arg(i));
            query.addBindValue(i % 2 == 0 ? "과장" : "대리");
            query.exec();
        }
    }

    static void seedChatData() {
        QSqlQuery query;
        // 기존 데이터 삭제 (테스트용)
        query.exec("DELETE FROM messages");

        // 약 1,000개의 메시지 생성 (사용자 1과 나 사이의 대화 가정)
        query.prepare("INSERT INTO messages (sender, content, time) VALUES (?, ?, ?)");

        QDateTime now = QDateTime::currentDateTime();
        for(int i = 0; i < 1000; ++i) {
            // 짝수번은 '나', 홀수번은 '상대방'
            QString sender = (i % 2 == 0) ? "나" : "사용자 1";
            QString content = QString("메시지 번호 %1: 안녕하세요. 성능 테스트 중입니다.").arg(i);
            QString time = now.addSecs(- (1000 - i) * 60).toString("yyyy-MM-dd hh:mm:ss");

            query.addBindValue(sender);
            query.addBindValue(content);
            query.addBindValue(time);
            query.exec();
        }
    }
};

#endif
