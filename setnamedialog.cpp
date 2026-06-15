#include "setnamedialog.h"
#include "ui_setnamedialog.h"

SetNameDialog::SetNameDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::SetNameDialog)
{
    ui->setupUi(this);
}

SetNameDialog::~SetNameDialog()
{
    delete ui;
}

void SetNameDialog::on_PB_Confirm_clicked()
{
    accept();
}

void SetNameDialog::on_PB_Cancle_clicked()
{
    reject();
}

QString SetNameDialog::toGetRest()
{
    return ui->LE_ProJectName->text();
}

QString SetNameDialog::toGetProJectInfo()
{
    return ui->plainTextEdit->toPlainText();
}
