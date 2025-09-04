#include "clientmodel.h"
#include "entityfactory.h"

ClientModel::ClientModel(QObject* parent)
    : QAbstractTableModel(parent) {}

int ClientModel::rowCount(const QModelIndex&) const {
    return clients.count();
}

int ClientModel::columnCount(const QModelIndex&) const {
    return 2; // name, phone
}

QVariant ClientModel::data(const QModelIndex& index, int role) const {
    if (!index.isValid() || role != Qt::DisplayRole) return {};

    const Client& client = clients.at(index.row());
    switch (index.column()) {
    case 0: return client.getName();
    case 1: return client.getPhone();
    default: return {};
    }
}

QVariant ClientModel::headerData(int section, Qt::Orientation orientation, int role) const {
    if (role != Qt::DisplayRole || orientation != Qt::Horizontal) return {};

    switch (section) {
    case 0: return "Имя";
    case 1: return "Телефон";
    default: return {};
    }
}

bool ClientModel::addClient(const QString &phone, const QString &name) {
    for (const auto &client : clients) {
        if (client.getPhone() == phone) {
            return false;
        }
    }
    beginInsertRows({}, clients.count(), clients.count());
    Client newClient = EntityFactory::createClient(phone, name);
    clients.append(newClient);
    endInsertRows();
    return 1;
}

bool ClientModel::removeClientByPhone(const QString& phone) {
    for (int i = 0; i < clients.count(); ++i) {
        if (clients[i].getPhone() == phone) {
            beginRemoveRows({}, i, i);
            clients.removeAt(i);
            endRemoveRows();
            return true;
        }
    }
    return false;
}

const QList<Client>& ClientModel::getClients() const {
    return clients;
}

QStringList ClientModel::getPhones() const {
    QStringList list;
    for (const auto& client : clients) {
        list << client.getPhone();
    }
    return list;
}
