#ifndef DELETESESSIONDIALOG_H
#define DELETESESSIONDIALOG_H

#include <QDialog>

namespace Ui {
class DeleteSessionDialog;
}

class DeleteSessionDialog : public QDialog
{
    Q_OBJECT

public:
    explicit DeleteSessionDialog(QWidget *parent = nullptr);
    ~DeleteSessionDialog();

    int getSessionId() const;

private:
    Ui::DeleteSessionDialog *ui;
};

#endif // DELETESESSIONDIALOG_H
