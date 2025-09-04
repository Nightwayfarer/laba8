#ifndef ADDSESSIONDIALOG_H
#define ADDSESSIONDIALOG_H

#include <QDialog>
#include <QDateTime>

namespace Ui {
class AddSessionDialog;
}

class AddSessionDialog : public QDialog
{
    Q_OBJECT

public:
    explicit AddSessionDialog(QWidget *parent = nullptr);
    ~AddSessionDialog();

    QString filmTitle() const;
    QDateTime datetime() const;
    int seatCount() const;

private:
    Ui::AddSessionDialog *ui;
};

#endif // ADDSESSIONDIALOG_H
