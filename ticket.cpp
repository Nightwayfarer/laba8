#include "ticket.h"

Ticket::Ticket(int id, int sessionId, const QString& clientPhone)
    : id(id), sessionId(sessionId), clientPhone(clientPhone) {}

int Ticket::getId() const {
    return id;
}

int Ticket::getSessionId() const {
    return sessionId;
}

QString Ticket::getClientPhone() const {
    return clientPhone;
}
