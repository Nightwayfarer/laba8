#include "returnticketdialog.h"
#include "ui_returnticketdialog.h"

ReturnTicketDialog::ReturnTicketDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::ReturnTicketDialog)
{
    ui->setupUi(this);
    connect(ui->cancelButton, &QPushButton::clicked, this, &QDialog::reject);
    connect(ui->returnButton, &QPushButton::clicked, this, &QDialog::accept);
}

ReturnTicketDialog::~ReturnTicketDialog()
{
    delete ui;
}

int ReturnTicketDialog::getTicketId() const {
    return ui->ticketIdEdit->text().toInt();
}
