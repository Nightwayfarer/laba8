#include "addsessiondialog.h"
#include "ui_addsessiondialog.h"

AddSessionDialog::AddSessionDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::AddSessionDialog)
{
    ui->setupUi(this);

    connect(ui->cancelButton, &QPushButton::clicked, this, &QDialog::reject);
    connect(ui->okButton, &QPushButton::clicked, this, &QDialog::accept);
}

AddSessionDialog::~AddSessionDialog()
{
    delete ui;
}

QString AddSessionDialog::filmTitle() const {
    return ui->filmTitleEdit->text().trimmed();
}

QDateTime AddSessionDialog::datetime() const {
    return ui->datetimeEdit->dateTime();
}

int AddSessionDialog::seatCount() const {
    return ui->seatsSpinBox->value();
}
