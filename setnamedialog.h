#ifndef SETNAMEDIALOG_H
#define SETNAMEDIALOG_H

#include <QDialog>

namespace Ui {
class SetNameDialog;
}

class SetNameDialog : public QDialog
{
    Q_OBJECT

public:
    explicit SetNameDialog(QWidget *parent = nullptr);
    ~SetNameDialog();

private slots:
    void on_PB_Confirm_clicked();

    void on_PB_Cancle_clicked();
public:
    QString toGetRest();
    QString toGetProJectInfo();
private:
    Ui::SetNameDialog *ui;
};

#endif // SETNAMEDIALOG_H
