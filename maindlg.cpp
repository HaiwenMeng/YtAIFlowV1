#include "maindlg.h"
#include "ui_maindlg.h"

#include <QDebug>
#include <QStyle>
#include <QPushButton>
#include <QList>
#include <QSize>
#include <QIcon>
#include <QShowEvent>
#include <QTimer>

#ifdef Q_OS_WIN32
#include <windows.h>
#endif
#include "ytyolodefine.h"
#include "ytlogprolib.h"
#ifdef Q_OS_WIN32
typedef HRESULT (WINAPI *DwmSetWindowAttributeFn)(HWND, DWORD, LPCVOID, DWORD);
#endif

MainDlg::MainDlg(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::MainDlg)
{
    ui->setupUi(this);
    setupCommercialUi();
    //
    //初始化读取一下

    YtYoloDefine::toGetPythonPath();
    YtYoloDefine::toGetWorkPath();
    //
    m_SystemForm=new SystemForm;
    m_ProJectForm=new ProJectForm;
    m_LabelSetForm=new CommonSetForm;
    m_DataSetForm=new DataSetForm;
    m_TrainDataForm=new TrainDataForm;
    m_traindataOCRform=new traindataOCRform;
    m_traindataOCRDetcform=new traindataOCRDetcform;
    m_traindataMlsdform = new TraindataMlsdform;
    m_ValSetForm =new ValSetForm;
    //
    //
    ui->stackedWidget->addWidget(m_SystemForm);
    ui->stackedWidget->addWidget(m_LabelSetForm);
    ui->stackedWidget->addWidget(m_DataSetForm);
    ui->stackedWidget->addWidget(m_TrainDataForm);
    ui->stackedWidget->addWidget(m_ProJectForm);
    ui->stackedWidget->addWidget(m_ValSetForm);
    ui->stackedWidget->addWidget(m_traindataOCRform);
    ui->stackedWidget->addWidget(m_traindataOCRDetcform);
    ui->stackedWidget->addWidget(m_traindataMlsdform);


    //
    ui->stackedWidget->setCurrentWidget(m_ProJectForm);
    //
    connect(m_ProJectForm,&ProJectForm::sigProcessName,this,&MainDlg::toGetSlotProJectName);
    m_ProJectForm->toInit();

}

MainDlg::~MainDlg()
{
    delete ui;
}
void MainDlg::setupCommercialUi()
{
    ui->widget->setObjectName(QStringLiteral("mainNavPanel"));
    ui->stackedWidget->setObjectName(QStringLiteral("mainContentStack"));

    const QList<QPushButton *> navButtons = {
        ui->PB_ProJectMange,
        ui->PB_LabSet,
        ui->PB_SemiLabSet,
        ui->PB_DataSet,
        ui->PB_TrainPro,
        ui->PB_ValPro,
        ui->PB_SystemSet
    };

    for (QPushButton *button : navButtons)
    {
        if (!button)
        {
            continue;
        }
        button->setProperty("role", "nav");
        button->setCheckable(true);
        button->setIconSize(QSize(26, 26));
        button->setMinimumHeight(64);
    }

    ui->PB_TrainPro->setIcon(QIcon(QStringLiteral(":/ResourYolo/CommercialIcons/train.svg")));

    setCurrentNavButton(ui->PB_ProJectMange);
}


void MainDlg::applyDarkTitleBar()
{
#ifdef Q_OS_WIN32
    HWND hwnd = reinterpret_cast<HWND>(winId());
    if (!hwnd)
    {
        return;
    }

    HMODULE dwmApi = LoadLibraryW(L"dwmapi.dll");
    if (!dwmApi)
    {
        return;
    }

    DwmSetWindowAttributeFn setWindowAttribute = reinterpret_cast<DwmSetWindowAttributeFn>(GetProcAddress(dwmApi, "DwmSetWindowAttribute"));
    if (setWindowAttribute)
    {
        BOOL enabled = TRUE;
        HRESULT hr = setWindowAttribute(hwnd, 20, &enabled, sizeof(enabled));
        if (FAILED(hr))
        {
            setWindowAttribute(hwnd, 19, &enabled, sizeof(enabled));
        }
        SetWindowPos(hwnd, nullptr, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOOWNERZORDER | SWP_FRAMECHANGED);
        RedrawWindow(hwnd, nullptr, nullptr, RDW_INVALIDATE | RDW_FRAME | RDW_UPDATENOW);
    }

    FreeLibrary(dwmApi);
#endif
}

void MainDlg::showEvent(QShowEvent *event)
{
    QWidget::showEvent(event);
    applyDarkTitleBar();
    QTimer::singleShot(0, this, [this]() { applyDarkTitleBar(); });
    QTimer::singleShot(80, this, [this]() { applyDarkTitleBar(); });
    QTimer::singleShot(240, this, [this]() { applyDarkTitleBar(); });
}
void MainDlg::setCurrentNavButton(QPushButton *currentButton)
{
    const QList<QPushButton *> navButtons = {
        ui->PB_ProJectMange,
        ui->PB_LabSet,
        ui->PB_SemiLabSet,
        ui->PB_DataSet,
        ui->PB_TrainPro,
        ui->PB_ValPro,
        ui->PB_SystemSet
    };

    for (QPushButton *button : navButtons)
    {
        if (!button)
        {
            continue;
        }
        button->setChecked(button == currentButton);
        button->style()->unpolish(button);
        button->style()->polish(button);
        button->update();
    }
}

void MainDlg::toGetSlotProJectName(QString Name)
{
    setWindowTitle(QString("%1-%2").arg(u8"颖图AI训练软件V2.0").arg(Name));
    //
    m_ProcessName=Name;
    m_LabelSetForm->m_ProcessName=m_ProcessName;
    m_DataSetForm->m_ProcessName=m_ProcessName;
    m_TrainDataForm->m_ProcessName=m_ProcessName;
    m_ValSetForm->m_ProcessName=m_ProcessName;
    m_traindataOCRform->m_ProcessName=m_ProcessName;
    m_traindataOCRDetcform->m_ProcessName=m_ProcessName;
    m_traindataMlsdform->m_ProcessName=m_ProcessName;
//    m_Sam2LabelForm->m_ProcessName = m_ProcessName;

}


void MainDlg::on_PB_SystemSet_clicked()
{
    ui->stackedWidget->setCurrentWidget(m_SystemForm);
    setCurrentNavButton(ui->PB_SystemSet);
}

void MainDlg::on_PB_LabSet_clicked()
{
    if(m_ProcessName.isEmpty())
    {
        QMessageBox::warning(0,u8"警告",u8"未选择项目",u8"确定");
        return;
    }
    m_LabelSetForm->m_ProcessName=m_ProcessName;
    m_LabelSetForm->toInitProShowLabel();

    //

    ui->stackedWidget->setCurrentWidget(m_LabelSetForm);
    setCurrentNavButton(ui->PB_LabSet);

}

void MainDlg::on_PB_SemiLabSet_clicked()
{
    if(m_ProcessName.isEmpty())
    {
        QMessageBox::warning(0,u8"警告",u8"未选择项目",u8"确定");
        return;
    }

    if(m_Sam2LabelForm==nullptr)
    {
        m_Sam2LabelForm = new Sam2LabelForm;
        ui->stackedWidget->addWidget(m_Sam2LabelForm);
    }

    m_Sam2LabelForm->m_ProcessName = m_ProcessName;
    m_Sam2LabelForm->m_DataSetForm = m_DataSetForm;
    m_Sam2LabelForm->toInitProShowLabel();
    ui->stackedWidget->setCurrentWidget(m_Sam2LabelForm);
    setCurrentNavButton(ui->PB_SemiLabSet);
}

void MainDlg::on_PB_DataSet_clicked()
{

    if(m_ProcessName.isEmpty())
    {
        QMessageBox::warning(0,u8"警告",u8"未选择项目",u8"确定");
        return;
    }
    m_DataSetForm->toSetProcessName(m_ProcessName);
    m_DataSetForm->toInitShow();
    ui->stackedWidget->setCurrentWidget(m_DataSetForm);
    setCurrentNavButton(ui->PB_DataSet);

}

void MainDlg::on_PB_ValPro_clicked()
{

    if(m_ProcessName.isEmpty())
    {
        QMessageBox::warning(0,u8"警告",u8"未选择项目",u8"确定");
        return;
    }
    int getruntype= m_DataSetForm->toGetRunIndex();
    if(getruntype<0)
    {
        QMessageBox::warning(0,u8"警告",u8"数据未准备好",u8"确定");
        return;
    }
    m_ValSetForm->m_DataSetForm=m_DataSetForm;
    m_ValSetForm->toSetProcessName(m_ProcessName);
    m_ValSetForm->toInitShow();
    ui->stackedWidget->setCurrentWidget(m_ValSetForm);
    setCurrentNavButton(ui->PB_ValPro);

    //    YtRoiLabelSet temdata;

    //    temdata.toSetImSize(QSize(640,640));
    //    temdata.toSetFileName("MaxIm.bmp");
    //    //
    //    ui->YtLabelRoi->toSetImage(QImage("C:/Users/LJY/Desktop/testLabe/MaxIm.bmp"));
    //    temdata.toLoadJson("C:/Users/LJY/Desktop/testLabe");
    //    //
    //    QVector<QColor> temcolor;
    //    temcolor<<Qt::red;
    //    QStringList Names;
    //    Names<<"1";
    //    ui->YtLabelRoi->toSetLabelNames(Names,temcolor);
    //    QVector<int> SetRoiType;
    //    SetRoiType<<LrectangleROI<<LrotaterectangleROI<<LcircleROI<<LpolygonROI<<LellipseROI<<LpointROI;
    //    ui->YtLabelRoi->toSetRoiDefaltType(SetRoiType.at(0));
    //    ui->YtLabelRoi->toSetRoiDefaltName("1");
    //    ui->YtLabelRoi->toRemoveAllRoi();
    //    for(int i=0;i<temdata.m_SetLabeset.size();i++)
    //    {

    //        QVector<double> getdata=temdata.m_SetLabeset[i].toGetRoiData();
    //        qDebug()<<i<<getdata<<temdata.m_SetLabeset[i].toGetName()<<temdata.m_SetLabeset[i].shape_type;
    //        ui->YtLabelRoi->toAppItemLabel(temdata.m_SetLabeset[i].toGetName(),temdata.m_SetLabeset[i].toGetRoiType(),
    //                               getdata);

    //      //  ui->YtLabelRoi->addROI(temdata.m_SetLabeset[i].toGetRoiType(),getdata,QString::number(i+1));


    //    }
    //    //尝试保存看 xlabel 能不能读取
    //    temdata.toSaveJson("C:/Users/LJY/Desktop/testLabe");





}

void MainDlg::on_PB_TrainPro_clicked()
{
    if(m_ProcessName.isEmpty() )
    {
        QMessageBox::warning(0,u8"警告",u8"未选择项目",u8"确定");
        return;
    }
    int getruntype= m_DataSetForm->toGetRunIndex();
    if(getruntype<0)
    {
        QMessageBox::warning(0,u8"警告",u8"数据未准备好",u8"确定");
        return;
    }
    if(getruntype==4)
    {
        m_traindataOCRform->toSetProcessName(m_ProcessName);
        m_traindataOCRform->m_DataSetForm=m_DataSetForm;
        m_traindataOCRform->toInitShow();
        ui->stackedWidget->setCurrentWidget(m_traindataOCRform);
        setCurrentNavButton(ui->PB_TrainPro);
        return;
    }
    if(getruntype==5)
    {
        m_traindataOCRDetcform->toSetProcessName(m_ProcessName);
        m_traindataOCRDetcform->m_DataSetForm=m_DataSetForm;
        m_traindataOCRDetcform->toInitShow();
        ui->stackedWidget->setCurrentWidget(m_traindataOCRDetcform);
        setCurrentNavButton(ui->PB_TrainPro);
        return;
    }
    if(getruntype==6)
    {
        m_traindataMlsdform->toSetProcessName(m_ProcessName);
        m_traindataMlsdform->m_DataSetForm=m_DataSetForm;
        m_traindataMlsdform->toInitShow();
        ui->stackedWidget->setCurrentWidget(m_traindataMlsdform);
        setCurrentNavButton(ui->PB_TrainPro);
        return;
    }
    //
    m_TrainDataForm->toSetProcessName(m_ProcessName);
    m_TrainDataForm->m_DataSetForm=m_DataSetForm;
    m_TrainDataForm->toInitShow();

    ui->stackedWidget->setCurrentWidget(m_TrainDataForm);
    setCurrentNavButton(ui->PB_TrainPro);
}

void MainDlg::on_PB_ProJectMange_clicked()
{
    if(m_TrainDataForm->isrunstate())
    {
        ui->stackedWidget->setCurrentWidget(m_ProJectForm);
        setCurrentNavButton(ui->PB_ProJectMange);

    }
    else
    {
        QMessageBox::warning(0,u8"警告",u8"正在训练,无法切换项目",u8"确定");

    }

}

