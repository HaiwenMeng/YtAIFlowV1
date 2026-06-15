#ifndef MAINDLG_H
#define MAINDLG_H

#include <QWidget>
#include "systemform.h"
#include "CommonSetForm.h"
#include "datasetform.h"
#include "traindataform.h"
#include "projectform.h"
#include "valsetform.h"
#include "traindataOCRform.h"
#include "traindataOCRDetcform.h"
#include "traindataOCRCTPNform.h"
#include "traindataMlsdform.h"
#include "Sam2LabelForm.h"
class QPushButton;
class QShowEvent;
QT_BEGIN_NAMESPACE
namespace Ui { class MainDlg; }
QT_END_NAMESPACE

class MainDlg : public QWidget
{
    Q_OBJECT

public:
    MainDlg(QWidget *parent = nullptr);
    ~MainDlg();
private:
    Ui::MainDlg *ui;

public:
    QString m_ProcessName;
    ProJectForm *m_ProJectForm;
    SystemForm *m_SystemForm;
    CommonSetForm *m_LabelSetForm;
    DataSetForm *m_DataSetForm;
    TrainDataForm *m_TrainDataForm;
    traindataOCRform *m_traindataOCRform;
    traindataOCRDetcform *m_traindataOCRDetcform;
    TraindataMlsdform   *m_traindataMlsdform;
    Sam2LabelForm       *m_Sam2LabelForm=nullptr;

    ValSetForm *m_ValSetForm;


public slots:
    void toGetSlotProJectName(QString Name);


private slots:
    void on_PB_SystemSet_clicked();
    void on_PB_LabSet_clicked();
    void on_PB_SemiLabSet_clicked();
    void on_PB_DataSet_clicked();
    void on_PB_ValPro_clicked();
    void on_PB_TrainPro_clicked();
    void on_PB_ProJectMange_clicked();

private:
    void setupCommercialUi();
    void setCurrentNavButton(QPushButton *button);
    void applyDarkTitleBar();

protected:
    void showEvent(QShowEvent *event) override;
};
#endif // MAINDLG_H
