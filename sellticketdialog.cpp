#include "sellticketdialog.h"
#include "ui_sellticketdialog.h"

SellTicketDialog::SellTicketDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::SellTicketDialog)
{
    ui->setupUi(this);
    connect(ui->cancelButton, &QPushButton::clicked, this, &QDialog::reject);
    connect(ui->sellButton, &QPushButton::clicked, this, &QDialog::accept);
}

SellTicketDialog::~SellTicketDialog()
{
    delete ui;
}

void SellTicketDialog::setClients(const QStringList &phones) {
    ui->clientComboBox->addItems(phones);
}

void SellTicketDialog::setSessions(const QMap<int, QString> &sessionDescriptions) {
    for (auto it = sessionDescriptions.begin(); it != sessionDescriptions.end(); ++it) {
        ui->sessionComboBox->addItem(it.value(), it.key());
    }
}

QString SellTicketDialog::getPhone() const {
    return ui->clientComboBox->currentText();
}

int SellTicketDialog::getSessionId() const {
    return ui->sessionComboBox->currentData().toInt();
}
