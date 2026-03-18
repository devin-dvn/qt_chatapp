#ifndef USERMODEL_H
#define USERMODEL_H

#include <QAbstractListModel>
#include <QVector>

struct UserData {
    int id;
    QString name;
    QString role;
};

class UserModel : public QAbstractListModel {
    Q_OBJECT
public:
    enum UserRoles { IdRole = Qt::UserRole + 1, NameRole, RoleRole };

    explicit UserModel(QObject *parent = nullptr);

    // 필수 재정의 함수
    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QHash<int, QByteArray> roleNames() const override;

    // DB에서 데이터 로드
    void loadFromDb();

private:
    QVector<UserData> m_users;
};

#endif
