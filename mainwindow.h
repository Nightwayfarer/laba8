#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "clientmodel.h"
#include "sessionmodel.h"
#include "ticketmodel.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_addClientButton_clicked();
    void on_removeClientButton_clicked();
    void on_addSessionButton_clicked();
    void on_removeSessionButton_clicked();
    void on_sellTicketButton_clicked();
    void on_returnTicketButton_clicked();


private:
    Ui::MainWindow *ui;

    ClientModel* clientModel;
    SessionModel* sessionModel;
    TicketModel* ticketModel;

    void setupModels();
    void connectViews();
};
#endif // MAINWINDOW_H
