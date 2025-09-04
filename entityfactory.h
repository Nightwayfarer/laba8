#ifndef ENTITYFACTORY_H
#define ENTITYFACTORY_H


#include <QString>
#include "client.h"
#include "session.h"
#include "ticket.h"

/**
 * @brief Класс-фабрика для создания сущностей: Клиент, Сеанс, Билет
 */
class EntityFactory {
public:
    static Client createClient(const QString &phone, const QString &name);
    static Session createSession(const QString &film, const QDateTime &datetime, int seats);
    static Ticket createTicket(int id, int sessionId, const QString &clientPhone);
};

#endif // ENTITYFACTORY_H
