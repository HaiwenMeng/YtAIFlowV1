#ifndef ProJectForm_H
#define ProJectForm_H

#include <QWidget>
#include "ytyolodefine.h"

namespace Ui {
class ProJectForm;
}

class ProJectForm : public QWidget
{
    Q_OBJECT

public:
    explicit ProJectForm(QWidget *parent = nullptr);
    ~ProJectForm();
private:
    Ui::ProJectForm *ui;
public:
    QFileInfoList m_GetProJectList;//项目列表
    YtYoloSetPro m_YtYoloSetPro;//读取标签
public:
    void toInit();
    void toUpShowSetProInfo(QString Name);
public:
    QString m_ProcessName;
signals:
    void sigProcessName(QString Name);
private slots:
    void on_PB_ViewPos_clicked();
    void on_PB_Add_clicked();
    void on_PB_Remove_clicked();
    void on_PB_ClearAll_clicked();
    void on_PB_ReName_clicked();
    void on_TW_ListTask_itemSelectionChanged();
};

#endif // ProJectForm_H
