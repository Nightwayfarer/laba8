#include "client.h"

Client::Client(const QString& name, const QString& phone)
    : name(name), phone(phone) {}

QString Client::getName() const {
    return name;
}

QString Client::getPhone() const {
    return phone;
}

bool Client::operator==(const Client& other) const {
    return phone == other.phone;
}
