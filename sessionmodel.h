#ifndef SESSIONMODEL_H
#define SESSIONMODEL_H

#include <QAbstractTableModel>
#include "session.h"
#include "observer.h"

class SessionModel : public QAbstractTableModel, public Observer {
    Q_OBJECT

public:
    explicit SessionModel(QObject* parent = nullptr);

    int rowCount(const QModelIndex& parent = QModelIndex()) const override;
    int columnCount(const QModelIndex& parent = QModelIndex()) const override;
    QVariant data(const QModelIndex& index, int role = Qt::DisplayRole) const override;
    QVariant headerData(int section, Qt::Orientation orientation, int role) const override;

    bool addSession(const QString &film, const QDateTime &datetime, int seats);
    bool removeSessionById(int id);
    Session* getSessionById(int id);
    const QList<Session>& getSessions() const;
    QMap<int, QString> getSessionDescriptions() const;

    void update() override;


private:
    QList<Session> sessions;
};
#endif // SESSIONMODEL_H
