#ifndef SELLTICKETDIALOG_H
#define SELLTICKETDIALOG_H

#include <QDialog>
#include <QMap>

namespace Ui {
class SellTicketDialog;
}

class SellTicketDialog : public QDialog
{
    Q_OBJECT

public:
    explicit SellTicketDialog(QWidget *parent = nullptr);
    ~SellTicketDialog();

    void setClients(const QStringList &phones);
    void setSessions(const QMap<int, QString> &sessionDescriptions); // id + текст

    QString getPhone() const;
    int getSessionId() const;

private:
    Ui::SellTicketDialog *ui;
};

#endif // SELLTICKETDIALOG_H
