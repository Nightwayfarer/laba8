#ifndef DELETECLIENTDIALOG_H
#define DELETECLIENTDIALOG_H

#include <QDialog>

namespace Ui {
class DeleteClientDialog;
}

class DeleteClientDialog : public QDialog
{
    Q_OBJECT

public:
    explicit DeleteClientDialog(QWidget *parent = nullptr);
    ~DeleteClientDialog();

    QString getPhone() const;

private:
    Ui::DeleteClientDialog *ui;
};

#endif // DELETECLIENTDIALOG_H
