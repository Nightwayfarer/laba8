#include "mainwindow.h"
#include "./ui_mainwindow.h"

#include <QMessageBox>
#include <QInputDialog>
#include "addclientdialog.h"
#include "addsessiondialog.h"
#include "sellticketdialog.h"
#include "returnticketdialog.h"
#include "deleteclientdialog.h"
#include "deletesessiondialog.h"


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , clientModel(new ClientModel(this))
    , sessionModel(new SessionModel(this))
    , ticketModel(new TicketModel(clientModel, sessionModel, this))
{
    ui->setupUi(this);
    setupModels();
    connectViews();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::setupModels() {
    ui->clientView->setModel(clientModel);
    ui->sessionView->setModel(sessionModel);
    ui->ticketView->setModel(ticketModel);
}

void MainWindow::connectViews() {
    ui->clientView->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->sessionView->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->ticketView->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
}

void MainWindow::on_addClientButton_clicked() {
    AddClientDialog dialog(this);
    if (dialog.exec() == QDialog::Accepted) {
        QString phone = dialog.phone();
        QString name = dialog.name();

        if (phone.isEmpty() || name.isEmpty()) {
            QMessageBox::warning(this, "Ошибка", "Все поля должны быть заполнены!");
            return;
        }
        if (!clientModel->addClient(phone, name)) {
            QMessageBox::warning(this, "Ошибка", "Клиент с таким номером уже существует.");
        }
    }
}

void MainWindow::on_addSessionButton_clicked() {
    AddSessionDialog dialog(this);
    if (dialog.exec() == QDialog::Accepted) {
        QString title = dialog.filmTitle();
        QDateTime dt = dialog.datetime();
        int seats = dialog.seatCount();

        if (title.isEmpty() || seats <= 0) {
            QMessageBox::warning(this, "Ошибка", "Некорректные данные.");
            return;
        }
        if (!sessionModel->addSession(title, dt, seats)) {
            QMessageBox::warning(this, "Ошибка", "Сеанс уже существует!");
        }
    }
}

void MainWindow::on_removeSessionButton_clicked() {
    DeleteSessionDialog dialog(this);
    if (dialog.exec() == QDialog::Accepted) {
        int id = dialog.getSessionId();
        if (!sessionModel->removeSessionById(id)) {
            QMessageBox::warning(this, "Ошибка", "Сеанс не найден!");
        }
    }
}

void MainWindow::on_removeClientButton_clicked() {
    DeleteClientDialog dialog(this);
    if (dialog.exec() == QDialog::Accepted) {
        QString phone = dialog.getPhone();
        if (!clientModel->removeClientByPhone(phone)) {
            QMessageBox::warning(this, "Ошибка", "Клиент не найден!");
        }
    }
}

void MainWindow::on_sellTicketButton_clicked() {
    SellTicketDialog dialog(this);
    dialog.setClients(clientModel->getPhones());
    dialog.setSessions(sessionModel->getSessionDescriptions());

    if (dialog.exec() == QDialog::Accepted) {
        if (!ticketModel->sellTicket(dialog.getPhone(), dialog.getSessionId())) {
            QMessageBox::warning(this, "Ошибка", "Билет не может быть продан.");
        }
    }
}

void MainWindow::on_returnTicketButton_clicked() {
    ReturnTicketDialog dialog(this);
    if (dialog.exec() == QDialog::Accepted) {
        int id = dialog.getTicketId();
        if (!ticketModel->removeTicketById(id)) {
            QMessageBox::warning(this, "Ошибка", "Билет не найден.");
        }
    }
}
