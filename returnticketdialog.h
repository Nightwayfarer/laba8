#ifndef RETURNTICKETDIALOG_H
#define RETURNTICKETDIALOG_H

#include <QDialog>

namespace Ui {
class ReturnTicketDialog;
}

class ReturnTicketDialog : public QDialog
{
    Q_OBJECT

public:
    explicit ReturnTicketDialog(QWidget *parent = nullptr);
    ~ReturnTicketDialog();

    int getTicketId() const;

private:
    Ui::ReturnTicketDialog *ui;
};

#endif // RETURNTICKETDIALOG_H
