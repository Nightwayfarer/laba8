#include "deleteclientdialog.h"
#include "ui_deleteclientdialog.h"

DeleteClientDialog::DeleteClientDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::DeleteClientDialog)
{
    ui->setupUi(this);
    connect(ui->cancelButton, &QPushButton::clicked, this, &QDialog::reject);
    connect(ui->deleteButton, &QPushButton::clicked, this, &QDialog::accept);
}

DeleteClientDialog::~DeleteClientDialog()
{
    delete ui;
}

QString DeleteClientDialog::getPhone() const {
    return ui->phoneEdit->text();
}
