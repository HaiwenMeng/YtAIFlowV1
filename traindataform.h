#ifndef TRAINDATAFORM_H
#define TRAINDATAFORM_H

#include <QWidget>
#include "ytyolodefine.h"
#include "datasetform.h"
#include <QTimer>
namespace Ui {
class TrainDataForm;
}

class TrainDataForm : public QWidget
{
    Q_OBJECT

public:
    explicit TrainDataForm(QWidget *parent = nullptr);
    ~TrainDataForm();

private:
    Ui::TrainDataForm *ui;
public:
    QString m_ProcessName;//项目处理名称
public:
    DataSetForm *m_DataSetForm=nullptr;//数据页的访问指针
    QProcess        *m_SetProcess=nullptr;    //单独用于训练的进程
    ProTrainData m_ProTrainData;//训练参数
    int m_ProTrainIndex=0;
    int m_Svgf16ProcessStage=0;
    QString m_Svgf16CheckpointPath;
    QString m_Svgf16OnnxPath;
    QString m_Svgf16LastErrorMessage;
    QString m_Svgf16OutputBuffer;
public:
    void toSetProcessName(QString Setname);
    void toInitShow();
    void toGetUidata();
    bool toIsSvgf16Mode() const;
    QString toSvgf16ScriptPath(QString scriptName) const;
    void toCreateDirectProcess();
    bool toStartSvgf16Train();
    bool toStartSvgf16Export();
    void toAppendProcessError(QString errorMessage);
    void toParseSvgf16Output(QString msg);
    QImage m_Getimage;
private slots:
    void on_pushButton_clicked();
    void on_PB_RunTrain_clicked();

    void on_PB_ViewPos_clicked();
    void on_PB_StopRun_clicked();

    void on_PB_Batch0_clicked();

    void on_PB_Batch1_clicked();

    void on_PB_Batch2_clicked();

    void on_PB_Val0_clicked();

    void on_PB_Val1_clicked();

    void on_PB_ModeCopy_clicked();

    void on_PB_OnnxOut_clicked();

    void on_SB_ImSize_valueChanged(int arg1);

    void on_PB_OnnxMatch_clicked();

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
};

#endif // TRAINDATAFORM_H
