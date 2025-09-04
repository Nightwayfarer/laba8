#include "deletesessiondialog.h"
#include "ui_deletesessiondialog.h"

DeleteSessionDialog::DeleteSessionDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::DeleteSessionDialog)
{
    ui->setupUi(this);

    connect(ui->cancelButton, &QPushButton::clicked, this, &QDialog::reject);
    connect(ui->deleteButton, &QPushButton::clicked, this, &QDialog::accept);
}

DeleteSessionDialog::~DeleteSessionDialog()
{
    delete ui;
}

int DeleteSessionDialog::getSessionId() const {
    return ui->idEdit->text().toInt();
}
