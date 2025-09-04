#include "sessionmodel.h"
#include "entityfactory.h"


SessionModel::SessionModel(QObject* parent)
    : QAbstractTableModel(parent) {}

int SessionModel::rowCount(const QModelIndex&) const { return sessions.count(); }
int SessionModel::columnCount(const QModelIndex&) const { return 4; }

QVariant SessionModel::data(const QModelIndex& index, int role) const {
    if (!index.isValid() || role != Qt::DisplayRole) return {};

    const Session& s = sessions.at(index.row());
    switch (index.column()) {
    case 0: return s.getId();
    case 1: return s.getMovieName();
    case 2: return s.getStartTime().toString("yyyy-MM-dd hh:mm");
    case 3: return s.getAvailableSeats();
    default: return {};
    }
}

QVariant SessionModel::headerData(int section, Qt::Orientation orientation, int role) const {
    if (role != Qt::DisplayRole || orientation != Qt::Horizontal) return {};

    switch (section) {
    case 0: return "ID";
    case 1: return "Фильм";
    case 2: return "Время";
    case 3: return "Свободно мест";
    default: return {};
    }
}

bool SessionModel::addSession(const QString &film, const QDateTime &datetime, int seats) {
    Session newSession = EntityFactory::createSession(film, datetime, seats);
    for (const auto& s : sessions) {
        if (s == newSession) return 0;
    }
    beginInsertRows({}, sessions.count(), sessions.count());
    sessions.append(newSession);
    sessions.last().addObserver(this);
    endInsertRows();
    return 1;
}

bool SessionModel::removeSessionById(int id) {
    for (int i = 0; i < sessions.count(); ++i) {
        if (sessions[i].getId() == id) {
            beginRemoveRows({}, i, i);
            sessions.removeAt(i);
            endRemoveRows();
            return true;
        }
    }
    return false;
}

Session* SessionModel::getSessionById(int id) {
    for (Session& s : sessions) {
        if (s.getId() == id) return &s;
    }
    return nullptr;
}

const QList<Session>& SessionModel::getSessions() const {
    return sessions;
}

QMap<int, QString> SessionModel::getSessionDescriptions() const {
    QMap<int, QString> map;
    for (const Session& s : sessions) {
        QString desc = QString("%1 (%2)")
        .arg(s.getMovieName())
            .arg(s.getStartTime().toString("yyyy-MM-dd hh:mm"));
        map[s.getId()] = desc;
    }
    return map;
}

void SessionModel::update() {
    emit dataChanged(index(0, 0), index(rowCount() - 1, columnCount() - 1));
}

