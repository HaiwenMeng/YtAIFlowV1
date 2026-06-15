#ifndef VALSETFORM_H
#define VALSETFORM_H

#include <QWidget>
#include "ytyolodefine.h"
#include "datasetform.h"
namespace Ui {
class ValSetForm;
}

class ValSetForm : public QWidget
{
    Q_OBJECT

public:
    explicit ValSetForm(QWidget *parent = nullptr);
    ~ValSetForm();

private:
    Ui::ValSetForm *ui;
public:
    QString m_ProcessName;//项目处理名称
public:
    QProcess        *m_SetProcess=nullptr;    //单独用于训练的进程
    DataSetForm *m_DataSetForm=nullptr;//数据页的访问指针
    YtYoloSetPro m_YtYoloSetPro;//读取标签
    YtRoiLabelSet m_YtRoiLabelSet;//标签数据
    YtSetShowtObj m_OverPlayShow;
    YtSetShowtObj m_JsonOverPlayShow;
    YtRoiLabelSet m_YtRoiLabelSetJson;//标签数据
    ProTrainData m_ProTrainData;
    int m_Svgf16PredictStage=0;
    int m_Svgf16PredictIndex=0;
    QStringList m_Svgf16PredictImages;
    QString m_Svgf16PredictOutputDir;
    QString m_Svgf16PredictCheckpointPath;
    QString m_Svgf16PredictStdout;
    QString m_Svgf16PredictLastError;

public:
    void toSetProcessName(QString Setname);
    void toInitShow();
private slots:
    void on_PB_AddFiles_clicked();
    void on_PB_Clear_clicked();

    void on_listWidget_itemSelectionChanged();
    void on_PB_ProVal_clicked();

    void on_PB_RunReplace_clicked();

    void on_PB_OverJson_clicked();

    void on_PB_RunTset_clicked();

    void on_PB_RunOCR_clicked();

public:
    QString m_Getfilename;
    QImage m_GetImage;
    QString m_GetSavePath;
public:
    void toSaveCsv();
    void toLoadCsv();
    void toDoRunPP();
    void toDoRunOCR(QString savepth);//切割OCR图象
    bool toIsSvgf16SegMode();
    QString toSvgf16PredictScriptPath() const;
    void toCreateSvgf16Process();
    void toAppendSvgf16Error(QString errorMessage);
    bool toStartSvgf16Predict();
    bool toStartNextSvgf16Predict();
    bool toReadSvgf16ImageList(QString csvPath, QStringList &imageList, QString &errorMessage);
    bool toParseSvgf16Stdout(QString &errorMessage);
    bool toConvertSvgf16Result(QString imagePath, QString &errorMessage);
    QString toSvgf16OutputBaseName(QString imagePath) const;
    QString toSvgf16CompatTxtPath(QString imagePath) const;
    void toCleanupSvgf16ImageOutputs(QString imagePath);

public slots:
    void            read_data();
    void            finished_process();
    void            error_process();
};

#endif // VALSETFORM_H
