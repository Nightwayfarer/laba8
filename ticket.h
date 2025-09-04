#ifndef TICKET_H
#define TICKET_H

#include <QString>

/**
 * @brief Класс, представляющий билет на киносеанс.
 */
class Ticket {
public:
    Ticket(int id, int sessionId, const QString& clientPhone);

    int getId() const;
    int getSessionId() const;
    QString getClientPhone() const;

private:
    int id;                     ///< Уникальный ID билета
    int sessionId;              ///< ID сеанса
    QString clientPhone;     ///< Паспорт клиента, купившего билет
};

#endif // TICKET_H
