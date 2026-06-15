#ifndef traindataOCRCTPNform_H
#define traindataOCRCTPNform_H

#include <QWidget>
#include "ytyolodefine.h"
#include "datasetform.h"
#include <QTimer>
namespace Ui {
class traindataOCRCTPNform;
}

class traindataOCRCTPNform : public QWidget
{
    Q_OBJECT

public:
    explicit traindataOCRCTPNform(QWidget *parent = nullptr);
    ~traindataOCRCTPNform();

private:
    Ui::traindataOCRCTPNform *ui;
public:
    QString m_ProcessName;//项目处理名称
public:
    DataSetForm *m_DataSetForm=nullptr;//数据页的访问指针
    QProcess        *m_SetProcess=nullptr;    //单独用于训练的进程
    ProTrainData m_ProTrainData;//训练参数
    int m_ProTrainIndex=0;
public:
    void toSetProcessName(QString Setname);
    void toInitShow();
    void toGetUidata();
    QImage m_Getimage;
private slots:
    void on_PB_RunTrain_clicked();
    void on_PB_StopRun_clicked();
    void on_PB_OnnxOut_clicked();

    void on_PB_ModeCopy_clicked();

    void on_PB_SelPreMode_clicked();

    void on_PB_ViewPos_clicked();

public slots:
    void            read_data();
    void            finished_process();
    void            error_process();
public:
    void toInitChartData();
signals:
    void toSigGetSucess();
public slots:
    void toGetSucess();
public:
    bool isrunstate();
public:
    QTimer m_Temtimer;
public slots:
    void toSlotApendWait();
public:
    void toGenYamldata();
};

#endif // traindataOCRCTPNform_H
