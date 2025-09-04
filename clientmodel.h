#ifndef CLIENTMODEL_H
#define CLIENTMODEL_H

#include <QAbstractTableModel>
#include "client.h"

/**
 * @brief Модель клиентов для отображения в QTableView.
 */
class ClientModel : public QAbstractTableModel {
    Q_OBJECT

public:
    explicit ClientModel(QObject* parent = nullptr);

    // Переопределение основных методов модели
    int rowCount(const QModelIndex& parent = QModelIndex()) const override;
    int columnCount(const QModelIndex& parent = QModelIndex()) const override;
    QVariant data(const QModelIndex& index, int role = Qt::DisplayRole) const override;
    QVariant headerData(int section, Qt::Orientation orientation, int role) const override;

    bool addClient(const QString &phone, const QString &name);
    bool removeClientByPhone(const QString& phone);
    const QList<Client>& getClients() const;
    QStringList getPhones() const;


private:
    QList<Client> clients;
};

#endif // CLIENTMODEL_H
