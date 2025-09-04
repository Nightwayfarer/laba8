#include "entityfactory.h"

Client EntityFactory::createClient(const QString &phone, const QString &name) {
    return Client(name, phone);
}

Session EntityFactory::createSession(const QString &film, const QDateTime &datetime, int seats) {
    static int sessionIdCounter = 0;
    return Session(sessionIdCounter++, film, datetime, seats);
}

Ticket EntityFactory::createTicket(int id, int sessionId, const QString &clientPhone) {
    return Ticket(id, sessionId, clientPhone);
}
