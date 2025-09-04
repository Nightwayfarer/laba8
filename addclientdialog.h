#ifndef ADDCLIENTDIALOG_H
#define ADDCLIENTDIALOG_H

#include <QDialog>


namespace Ui {
class AddClientDialog;
}

class AddClientDialog : public QDialog
{
    Q_OBJECT

public:
    explicit AddClientDialog(QWidget *parent = nullptr);
    ~AddClientDialog();

    QString phone() const;
    QString name() const;

private:
    Ui::AddClientDialog *ui;
};

#endif // ADDCLIENTDIALOG_H
