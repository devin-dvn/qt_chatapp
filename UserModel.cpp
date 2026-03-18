#include "UserModel.h"
#include <QSqlQuery>

UserModel::UserModel(QObject *parent) : QAbstractListModel(parent) {}

int UserModel::rowCount(const QModelIndex &parent) const { return m_users.size(); }

QVariant UserModel::data(const QModelIndex &index, int role) const {
    if (!index.isValid() || index.row() >= m_users.size()) return QVariant();
    const UserData &user = m_users[index.row()];
    if (role == IdRole) return user.id;
    if (role == NameRole) return user.name;
    if (role == RoleRole) return user.role;
    return QVariant();
}

QHash<int, QByteArray> UserModel::roleNames() const {
    QHash<int, QByteArray> roles;
    roles[IdRole] = "userId";
    roles[NameRole] = "userName";
    roles[RoleRole] = "userRole";
    return roles;
}

void UserModel::loadFromDb() {
    beginResetModel();
    m_users.clear();
    QSqlQuery query("SELECT id, name, role FROM users");
    while (query.next()) {
        m_users.append({query.value(0).toInt(), query.value(1).toString(), query.value(2).toString()});
    }
    endResetModel();
}
