#ifndef TICKETMODEL_H
#define TICKETMODEL_H

#include <QAbstractTableModel>
#include "ticket.h"
#include "clientmodel.h"
#include "sessionmodel.h"

/**
 * @brief Модель билетов для отображения в QTableView.
 */
class TicketModel : public QAbstractTableModel {
    Q_OBJECT

public:
    explicit TicketModel(ClientModel* clientModel, SessionModel* sessionModel, QObject* parent = nullptr);


    // Переопределение базовых методов модели
    int rowCount(const QModelIndex& parent = QModelIndex()) const override;
    int columnCount(const QModelIndex& parent = QModelIndex()) const override;
    QVariant data(const QModelIndex& index, int role = Qt::DisplayRole) const override;
    QVariant headerData(int section, Qt::Orientation orientation, int role) const override;

    void addTicket(const Ticket& ticket);
    bool removeTicketById(int id);
    const QList<Ticket>& getTickets() const;
    bool sellTicket(const QString& phone, int sessionId);


private:
    QList<Ticket> tickets;
    ClientModel* clientModel;
    SessionModel* sessionModel;
};
#endif // TICKETMODEL_H
