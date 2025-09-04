#include "session.h"

Session::Session(int id, const QString& movieName, const QDateTime& startTime, int totalSeats)
    : id(id), movieName(movieName), startTime(startTime),
    totalSeats(totalSeats), seatsSold(0) {}

int Session::getId() const { return id; }

QString Session::getMovieName() const { return movieName; }

QDateTime Session::getStartTime() const { return startTime; }

int Session::getTotalSeats() const { return totalSeats; }

int Session::getAvailableSeats() const {
    return totalSeats - seatsSold;
}

void Session::sellSeat() {
    ++seatsSold;
    notifyObservers();
}

void Session::returnSeat() {
    --seatsSold;
    notifyObservers();
}

void Session::addObserver(Observer* observer) {
    observers.push_back(observer);
}

void Session::removeObserver(Observer* observer) {
    observers.erase(std::remove(observers.begin(), observers.end(), observer), observers.end());
}

void Session::notifyObservers() {
    for (Observer* o : observers) {
        if (o) o->update();
    }
}

bool Session::operator==(const Session& other) const {
    return id == other.id;
}


