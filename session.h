#ifndef SESSION_H
#define SESSION_H

#include <QString>
#include "subject.h"
#include <QDateTime>

/**
 * @brief Класс, представляющий киносеанс.
 */
class Session : public Subject {
public:
    Session(int id, const QString& movieName, const QDateTime& startTime, int totalSeats);

    int getId() const;
    QString getMovieName() const;
    QDateTime getStartTime() const;
    int getTotalSeats() const;
    int getAvailableSeats() const;

    void sellSeat();
    void returnSeat();

    bool operator==(const Session& other) const;


    // Subject реализация:
    void addObserver(Observer* observer) override;
    void removeObserver(Observer* observer) override;
    void notifyObservers() override;

private:
    int id;
    QString movieName;
    QDateTime startTime;
    int totalSeats;
    int seatsSold;

    std::vector<Observer*> observers;
};

#endif // SESSION_H
