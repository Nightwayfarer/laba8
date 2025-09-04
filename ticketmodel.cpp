#include "ticketmodel.h"
#include "sessionmodel.h"
#include "clientmodel.h"
#include "entityfactory.h"


TicketModel::TicketModel(ClientModel* clientModel, SessionModel* sessionModel, QObject* parent)
    : QAbstractTableModel(parent), clientModel(clientModel), sessionModel(sessionModel) {}

int TicketModel::rowCount(const QModelIndex&) const {
    return tickets.count();
}

int TicketModel::columnCount(const QModelIndex&) const {
    return 3; // ID билета, Телефон клиента, ID сеанса
}

QVariant TicketModel::data(const QModelIndex& index, int role) const {
    if (!index.isValid() || role != Qt::DisplayRole) return {};

    const Ticket& t = tickets.at(index.row());
    switch (index.column()) {
    case 0: return t.getId();
    case 1: return t.getClientPhone();
    case 2: return t.getSessionId();
    default: return {};
    }
}

QVariant TicketModel::headerData(int section, Qt::Orientation orientation, int role) const {
    if (role != Qt::DisplayRole || orientation != Qt::Horizontal) return {};

    switch (section) {
    case 0: return "ID";
    case 1: return "Телефон клиента";
    case 2: return "ID сеанса";
    default: return {};
    }
}

void TicketModel::addTicket(const Ticket& ticket) {
    for (const Ticket& t : tickets) {
        if (t.getId() == ticket.getId()) return; // Дубликаты не добавляем
    }
    beginInsertRows({}, tickets.count(), tickets.count());
    tickets.append(ticket);
    endInsertRows();
}

bool TicketModel::removeTicketById(int id) {
    for (int i = 0; i < tickets.count(); ++i) {
        if (tickets[i].getId() == id) {
            int sessionId = tickets[i].getSessionId();
            Session* s = sessionModel->getSessionById(sessionId);
            if (s) {
                s->returnSeat();  // Увеличиваем доступные места
            }

            beginRemoveRows({}, i, i);
            tickets.removeAt(i);
            endRemoveRows();
            return true;
        }
    }
    return false;
}

const QList<Ticket>& TicketModel::getTickets() const {
    return tickets;
}


bool TicketModel::sellTicket(const QString& phone, int sessionId) {
    // Проверка существования клиента
    bool clientFound = false;
    for (const auto& c : clientModel->getClients()) {
        if (c.getPhone() == phone) {
            clientFound = true;
            break;
        }
    }
    if (!clientFound) return false;

    // Проверка доступности сеанса
    Session* s = sessionModel->getSessionById(sessionId);
    if (!s || s->getAvailableSeats() <= 0) return false;

    s->sellSeat();
    int maxId = 0;
    for (const Ticket& t : tickets) {
        if (t.getId() > maxId) {
            maxId = t.getId();
        }
    }
    int newId = maxId + 1;

    Ticket t = EntityFactory::createTicket(newId, sessionId, phone);
    addTicket(t);
    return true;
}
