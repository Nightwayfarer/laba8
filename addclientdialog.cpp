#include "addclientdialog.h"
#include "ui_addclientdialog.h"

AddClientDialog::AddClientDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::AddClientDialog)
{
    ui->setupUi(this);
    connect(ui->cancelButton, &QPushButton::clicked, this, &QDialog::reject);
    connect(ui->okButton, &QPushButton::clicked, this, &QDialog::accept);

}

AddClientDialog::~AddClientDialog()
{
    delete ui;
}


QString AddClientDialog::phone() const {
    return ui->phoneEdit->text().trimmed();
}

QString AddClientDialog::name() const {
    return ui->nameEdit->text().trimmed();
}
