#ifndef CLIENT_H
#define CLIENT_H

#include <QString>

/**
 * @brief Класс, представляющий клиента, покупающего билеты.
 */
class Client {
public:
    Client(const QString& name, const QString& phone);

    QString getName() const;
    QString getPhone() const;

    bool operator==(const Client& other) const;

private:
    QString name;       ///< ФИО клиента
    QString phone;   ///< Паспорт (уникален)
};

#endif // CLIENT_H
