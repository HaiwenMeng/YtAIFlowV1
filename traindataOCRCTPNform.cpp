#include "traindataOCRCTPNform.h"
#include "ui_traindataOCRCTPNform.h"
#include <QTextCodec>
#include <QFileDialog>
#include "yaml-cpp/yaml.h"
#include <iostream>
#include <fstream>

using namespace std;
traindataOCRCTPNform::traindataOCRCTPNform(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::traindataOCRCTPNform)
{
    ui->setupUi(this);
    ui->plainTextEdit_Log->document()->setMaximumBlockCount(300);
    ui->TW_LabeSet->verticalHeader()->setVisible(false);   //隐藏垂直表头
    ui->TW_LabeSet->horizontalHeader()->setStretchLastSection(true);
    ui->TW_LabeSet->setEditTriggers(QAbstractItemView::NoEditTriggers);  //不可编辑
    ui->TW_LabeSet->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->TW_LabeSet->setSelectionBehavior(QAbstractItemView::SelectRows);   //选择一行
    ui->TW_LabeSet->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    //
    connect(this,&traindataOCRCTPNform::toSigGetSucess,this,&traindataOCRCTPNform::toGetSucess);
    toInitChartData();
    connect(&m_Temtimer,&QTimer::timeout,this,&traindataOCRCTPNform::toSlotApendWait);
}

traindataOCRCTPNform::~traindataOCRCTPNform()
{
    if(m_SetProcess)
    {
        m_SetProcess->close();
        delete m_SetProcess;
        m_SetProcess=nullptr;
    }
    delete ui;
}

void traindataOCRCTPNform::toSetProcessName(QString Setname)
{
    m_ProcessName=Setname;
    ui->LE_CurentProName->setText(Setname);
}

void traindataOCRCTPNform::toInitShow()
{
    //开始构造表格
    ui->TW_LabeSet->setRowCount(1);

    ui->TW_LabeSet->setItem(0,0,new QTableWidgetItem(QString::number(1)));
    //
    ui->TW_LabeSet->setItem(0,1,new QTableWidgetItem(u8"数据"));


    if(m_DataSetForm->m_TrainLabelSetfilename.size()>0)
    {
        ui->TW_LabeSet->setItem(0,2,new QTableWidgetItem(QString::number(m_DataSetForm->m_TrainLabelSetfilename[0].size())));
    }
    else
    {
        ui->TW_LabeSet->setItem(0,2,new QTableWidgetItem(QString::number(0)));
    }
    if(m_DataSetForm->m_ValLabelSetfilename.size()>0)
    {
        ui->TW_LabeSet->setItem(0,3,new QTableWidgetItem(QString::number(m_DataSetForm->m_ValLabelSetfilename[0].size())));
    }
    else
    {
        ui->TW_LabeSet->setItem(0,3,new QTableWidgetItem(QString::number(0)));
    }

    ui->TW_LabeSet->setItem(0,4,new QTableWidgetItem(QString::number(0)));


    for(int i=0;i<1;i++)
    {
        for(int j=0;j<5;j++)
        {
            if(ui->TW_LabeSet->item(i,j))
            {
                ui->TW_LabeSet->item(i,j)->setTextAlignment(Qt::AlignCenter);
            }
        }
    }


    ui->LE_ModeType->setText(m_DataSetForm->toGetRunType());
    m_ProTrainData.toLoadData(YtYoloDefine::toGetDataPath()+"/"+m_ProcessName);
    m_ProTrainData.m_TaskType=m_DataSetForm->toGetRunIndex();
    //
    ui->SB_epoch->setValue(m_ProTrainData.m_EpochNum);

}

void traindataOCRCTPNform::toGetUidata()
{
    //
    m_ProTrainData.m_EpochNum=ui->SB_epoch->value();
    m_ProTrainData.toSaveData(YtYoloDefine::toGetDataPath()+"/"+m_ProcessName);
}

void traindataOCRCTPNform::read_data()
{
    //控制台分多次返回打印信息，每次都会发送readready并触发read_data
    //且最后会打印一次空字符，所以不能清空，不然plainTextEdit_Log就是空的。
    //ui->plainTextEdit_Log->clear();

    /* 接收数据 */
    QByteArray bytes = m_SetProcess->readAll();

    QString msg = QString::fromLocal8Bit(bytes.data());
    ui->plainTextEdit_Log->append(msg);
    ui->plainTextEdit_Log->update();
    int getindex=msg.indexOf("No ");
    if(getindex>=0)
    {

        QString GetMsg=msg.mid(getindex,-1);
        QStringList temlis=GetMsg.split(" ");


        if(temlis.size()>5)
        {

            int xPos = QString(temlis[1]).toInt()-1;
            float Acc =  QString(temlis[5]).toDouble();
            float Loss = QString(temlis[3]).toDouble();

            ui->plainTextEdit_Log->append(QString(temlis[1]) +" " + QString(temlis[5]) +" "+QString(temlis[3]) );
            ui->plainTextEdit_Log->update();


            ui->plainTextEdit_Log->append(QString(u8"--------迭代轮数: %1----精度: %2-------损失:%3-----").arg(xPos).arg(Acc).arg(Loss));
            ui->plainTextEdit_Log->update();
            qDebug() << u8"----------------迭代轮数----------------" << xPos << Acc << Loss;
            if(xPos >= 0)
            {
                ui->ChartWidget->toInsertData(0, xPos, Acc);
                ui->ChartWidget->toInsertData(1, xPos, Loss);
            }

        }

    }

    if(m_ProTrainData.m_TaskType>3)
    {
        if(msg.contains("model.onnx"))
        {
            emit toSigGetSucess();
            ui->PB_RunTrain->setEnabled(true);
            ui->PB_StopRun->setEnabled(false);
        }
        return;
    }
    ////在这里，对msg做str数据解析或者读csv
    if(msg.contains("loss nan"))
    {
        ui->PB_RunTrain->setEnabled(true);
        ui->PB_StopRun->setEnabled(true);
        m_Temtimer.stop();

        return;
    }
    if(msg.contains("Finish Train"))
    {
        m_Temtimer.stop();
        return;
    }


}

void traindataOCRCTPNform::finished_process()
{
    /* 接收数据 */
    int flag = m_SetProcess->exitCode();

    m_Temtimer.stop();
    /* 信息输出 */
    qDebug() << "Success:finishedProcess():" << flag <<m_ProTrainIndex<<ui->SB_epoch->value()<< endl;


}

void traindataOCRCTPNform::error_process()
{
    /* 接收数据 */
    int err_code  = m_SetProcess->exitCode();
    QString err = m_SetProcess->errorString();

    /* 显示 */
    ui->plainTextEdit_Log->append(QString("error coed:%1").arg(err_code));
    ui->plainTextEdit_Log->append(err);
    ui->plainTextEdit_Log->update();

    /* 信息输出 */
    qDebug() << "Success:error_process():" << err << endl;
    ui->PB_RunTrain->setEnabled(true);
    ui->PB_StopRun->setEnabled(true);
    m_Temtimer.stop();

    //QMessageBox::warning(0,u8"警告",u8"发生错误",u8"确定");
}

void traindataOCRCTPNform::toInitChartData()
{
    //    ChartData data;
    //    data.title = u8"精度";
    //    data.color = QColor("#6495ED");
    //    data.xMin = 0;
    //    data.yMin = 0;
    //    data.xMax = 1;
    //    data.yMax = 100;

    //    ui->ChartWidget->addLine(data);

    //    data.title = u8"损失率";
    //    data.color = Qt::red;
    //    data.xMin = 0;
    //    data.yMin = 0;
    //    data.xMax = 1;
    //    data.yMax = 100;
    //    ui->ChartWidget->addLine(data);

    //    ui->ChartWidget->setPointLineType(1);

    ui->ChartWidget->toAddLineSerices(Qt::green, u8"Acc", 0);
    ui->ChartWidget->toAddLineSerices(Qt::red, u8"loss", 1);
    ui->ChartWidget->toInitChart(u8"");
    ui->ChartWidget->toSetCrosshairVisible(true);
    ui->ChartWidget->toSetXAxis(0,ui->SB_epoch->value(), 1, 10);
    ui->ChartWidget->toSetYAxis(0, 1, 4, u8"精度");
    ui->ChartWidget->toSetOtherAxis(0, 1, 4, u8"损失");

}

void traindataOCRCTPNform::toGetSucess()
{

    m_Temtimer.stop();
    QMessageBox::about(0,u8"提示",u8"训练完成");

}

bool traindataOCRCTPNform::isrunstate()
{
    if(ui->PB_RunTrain->isEnabled())
    {
        return true;
    }
    else
    {
        return false;
    }
}

void traindataOCRCTPNform::toSlotApendWait()
{
    ui->plainTextEdit_Log->append(QString(u8"wait do"));
    ui->plainTextEdit_Log->update();

}

void traindataOCRCTPNform::toGenYamldata()
{

    QFile::remove(YtYoloDefine::toGetDataPath()+"/"+m_ProcessName+"/Sconfig.yaml");

    YAML::Node config;

    // --- train config ---
    config["gpu_id"] = "1";
    config["workers"] = 4;
    config["start_epoch"] = 0;
    config["epochs"] = ui->SB_epoch->value();
    config["train_batch_size"] = ui->SB_Batch->value();

    // --- learning_rate ---
    config["lr"] = 1e-5;
    config["end_lr"] = 1e-7;
    config["lr_gamma"] = 0.1;

    YAML::Node lr_decay_step = YAML::Node(YAML::NodeType::Sequence);
    lr_decay_step.push_back(200);
    lr_decay_step.push_back(400);
    config["lr_decay_step"] = lr_decay_step;

    // --- warm_up ---
    config["weight_decay"] = 5e-4;
    config["warm_up_epoch"] = 6;
    config["warm_up_lr"] = config["lr"].as<double>() * config["lr_gamma"].as<double>();

    // --- display ---
    config["display_interval"] = 20;
    config["pretrained"] = true;
    config["restart_training"] = true;
    config["checkpoint"] = "";

    // --- random seed ---
    config["seed"] = 2;

    // --- train root ---
    config["trainroot"] = QString("%1").arg(YtYoloDefine::toGetDataPath()+"/"+m_ProcessName+"/train.csv")
            .toUtf8().constData();
    config["output_dir"] = QString(YtYoloDefine::toGetTrainPath()+"/"+m_ProcessName).toUtf8().data();;

    // --- model ---
    config["Height"] = 600;
    config["Width"] = 1200;

    YAML::Node mean_vals = YAML::Node(YAML::NodeType::Sequence);
    mean_vals.push_back(0.471);
    mean_vals.push_back(0.448);
    mean_vals.push_back(0.408);
    config["mean_vals"] = mean_vals;

    YAML::Node std_vals = YAML::Node(YAML::NodeType::Sequence);
    std_vals.push_back(0.234);
    std_vals.push_back(0.239);
    std_vals.push_back(0.242);
    config["std_vals"] = std_vals;

    config["anchor_scale"] = 16;
    config["IOU_NEGATIVE"] = 0.3;
    config["IOU_POSITIVE"] = 0.7;
    config["IOU_SELECT"] = 0.7;

    config["RPN_POSITIVE_NUM"] = 128;
    config["RPN_TOTAL_NUM"] = 128 * 2;  // 自动计算

    ofstream fout(QString(YtYoloDefine::toGetDataPath()+"/"+m_ProcessName+"/Sconfig.yaml").toLocal8Bit(),
                  std::ios::binary);

    fout << YAML::Dump(config);
    fout.close();



}

void traindataOCRCTPNform::on_PB_RunTrain_clicked()
{

    QDir temdirs;
    QFile file(QString("%1%2").arg(QStandardPaths::writableLocation(QStandardPaths::RuntimeLocation)).arg("/.cache/torch/hub/checkpoints/vgg16-397923af.pth"));
    if(!file.exists())
    {
        QFileInfo temfff(file.fileName());
        temdirs.setPath(temfff.filePath());
        temdirs.mkpath(temfff.path());
        QFile::copy(YtYoloDefine::toGetPythonPath()+"/DBNet/vgg16-397923af.pth",file.fileName());
    }

    temdirs.setPath(YtYoloDefine::toGetPythonPath()+"/CTPN/output");
    temdirs.removeRecursively();
    toGenYamldata();

    if(!QFile::exists(YtYoloDefine::toGetPythonPath()+"/python.exe"))
    {
        QMessageBox::warning(0,u8"警告",u8"运行路径异常",u8"确定");
        return;
    }
    ui->ChartWidget->toSetMaxVal(0, ui->SB_epoch->value());
    ui->ChartWidget->removeAllPoints();
    //    return;
    if(m_SetProcess==nullptr)
    {
        m_SetProcess = new QProcess(this);                 //读命令行标准数据（兼容）
        //
        connect(m_SetProcess,SIGNAL(readyRead()),this,SLOT(read_data()));                                    //读命令行数据
        connect(m_SetProcess,SIGNAL(readyReadStandardOutput()),this,SLOT(read_data()));                      //读命令行标准数据（兼容）
        connect(m_SetProcess,SIGNAL(errorOccurred(QProcess::ProcessError)),this,SLOT(error_process()));      //命令行错误处理
        connect(m_SetProcess,SIGNAL(finished(int)),this,SLOT(finished_process()));                           //命令行结束处理

        m_SetProcess->setProcessChannelMode(QProcess::MergedChannels);
        m_SetProcess->start("cmd.exe -Verb runAs");
    }
    QDir temdir;
    temdir.setPath(YtYoloDefine::toGetTrainPath()+"/"+m_ProcessName);
    temdir.mkpath(YtYoloDefine::toGetTrainPath()+"/"+m_ProcessName);
    toGetUidata();

    QString cmdDir;

    cmdDir = YtYoloDefine::toGetPythonPath().left(1)+":"+ "\r\n";
    m_SetProcess->write(cmdDir.toLocal8Bit().data(), qint64(cmdDir.toLocal8Bit().size()));


    cmdDir=QString("cd %1/CTPN \r\n").arg(YtYoloDefine::toGetPythonPath());
    m_SetProcess->write(cmdDir.toLocal8Bit().data(), qint64(cmdDir.toLocal8Bit().size()));

    //    //执行运行目录设置
    cmdDir = QString("%1/python.exe train.py --cfg %2/Sconfig.yaml --savepath %3\r\n")
            .arg(YtYoloDefine::toGetPythonPath())
            .arg(YtYoloDefine::toGetDataPath()+"/"+m_ProcessName)
            .arg(YtYoloDefine::toGetTrainPath()+"/"+m_ProcessName);

    m_SetProcess->write(cmdDir.toLocal8Bit().data(), qint64(cmdDir.toLocal8Bit().size()));

    ui->PB_RunTrain->setEnabled(false);
    ui->PB_StopRun->setEnabled(true);
    m_Temtimer.start(1000);


}


void traindataOCRCTPNform::on_PB_StopRun_clicked()
{
    m_SetProcess->kill();
    m_SetProcess = new QProcess(this);
    m_SetProcess->setProcessChannelMode(QProcess::MergedChannels);//将子进程的标准输出和标准错误合并为一个通道。
    m_SetProcess->start("cmd.exe");
    /* 命令行相关 */
    connect(m_SetProcess,SIGNAL(readyRead()),this,SLOT(read_data()));                                    //读命令行数据
    connect(m_SetProcess,SIGNAL(readyReadStandardOutput()),this,SLOT(read_data()));                      //读命令行标准数据（兼容）
    connect(m_SetProcess,SIGNAL(errorOccurred(QProcess::ProcessError)),this,SLOT(error_process()));      //命令行错误处理
    connect(m_SetProcess,SIGNAL(finished(int)),this,SLOT(finished_process()));                           //命令行结束处理
    ui->PB_RunTrain->setEnabled(true);
    ui->PB_StopRun->setEnabled(false);
    m_Temtimer.stop();
}



void traindataOCRCTPNform::on_PB_OnnxOut_clicked()
{

    //    QFile file(u8"E:/PythonEnv/TrainSamle/OCRSample/train_own - 副本.txt");
    //    file.open(QIODevice::ReadOnly | QIODevice::Text);
    //    YtRoiLabelSet tYtRoiLabelSet;//标签数据
    //    LabelSet tLabelSet;
    //    CMvRect temrect;
    //    while(!file.atEnd())
    //    {
    //        QByteArray array = file.readLine();
    //        QString str = QString(array);
    //        QStringList getlist=str.split("\t");
    //        QString filename=getlist[0];
    //        QImage temim=QImage(getlist[0]).convertToFormat(QImage::Format_RGB888);
    //        tYtRoiLabelSet.m_SetLabeset.clear();
    //        tYtRoiLabelSet.m_imHight=temim.height();
    //        tYtRoiLabelSet.m_imWidth=temim.width();
    //        int getsetindex=filename.lastIndexOf("/");
    //        tYtRoiLabelSet.m_imagePath=filename.mid(getsetindex+1,-1);

    //        temrect=CMvRect(0,0,temim.width()-1,temim.height()-1);

    //        tLabelSet.toInitProData(QString(getlist[1]).remove("\n"),
    //                LabelSet::LrectangleROI,temrect.Data());
    //        tYtRoiLabelSet.m_SetLabeset.append(tLabelSet);
    //        tYtRoiLabelSet.toSaveJson(filename.mid(0,getsetindex));


    //    }
    //    file.close();
    //保存预训练模型
    QFile temfile;
    temfile.setFileName(YtYoloDefine::toGetTrainPath()+"/"+m_ProcessName+"/weights/model_best_recall.pth");
    if(!temfile.exists())
    {
        QMessageBox::about(0,u8"提示",u8"目标模型不存在");
        return;
    }
    if(!QFile::exists(YtYoloDefine::toGetPythonPath()+"/python.exe"))
    {
        QMessageBox::warning(0,u8"警告",u8"运行路径异常",u8"确定");
        return;
    }
    if(!ui->PB_RunTrain->isEnabled())
    {
        QMessageBox::warning(0,u8"警告",u8"无法使用对象",u8"确定");

        return;
    }
    if(m_SetProcess==nullptr)
    {
        m_SetProcess = new QProcess(this);                 //读命令行标准数据（兼容）
        //
        connect(m_SetProcess,SIGNAL(readyRead()),this,SLOT(read_data()));                                    //读命令行数据
        connect(m_SetProcess,SIGNAL(readyReadStandardOutput()),this,SLOT(read_data()));                      //读命令行标准数据（兼容）
        connect(m_SetProcess,SIGNAL(errorOccurred(QProcess::ProcessError)),this,SLOT(error_process()));      //命令行错误处理
        connect(m_SetProcess,SIGNAL(finished(int)),this,SLOT(finished_process()));                           //命令行结束处理

        m_SetProcess->setProcessChannelMode(QProcess::MergedChannels);
        m_SetProcess->start("cmd.exe");
    }
    QDir temdir;


    QString cmdDir = YtYoloDefine::toGetPythonPath().left(1)+":"+ "\r\n";


    m_SetProcess->write(cmdDir.toLocal8Bit().data(), qint64(cmdDir.toLocal8Bit().size()));


    cmdDir=QString("cd %1/DBNet \r\n").arg(YtYoloDefine::toGetPythonPath());
    m_SetProcess->write(cmdDir.toLocal8Bit().data(), qint64(cmdDir.toLocal8Bit().size()));

    //    //执行运行目录设置
    cmdDir = QString("%1/python.exe net2onnx.py --cfg %2/weights/model_best_recall.pth  --Save_dir %3\r\n")
            .arg(YtYoloDefine::toGetPythonPath())
            .arg(YtYoloDefine::toGetTrainPath()+"/"+m_ProcessName)
            .arg(YtYoloDefine::toGetTrainPath()+"/"+m_ProcessName+"/model_best.onnx");

    m_SetProcess->write(cmdDir.toLocal8Bit().data(), qint64(cmdDir.toLocal8Bit().size()));


}

void traindataOCRCTPNform::on_PB_ModeCopy_clicked()
{
    toGenYamldata();
}

void traindataOCRCTPNform::on_PB_SelPreMode_clicked()
{
    QString temlis=QFileDialog::getOpenFileName(this,u8"选择模型文件","",u8"模型文件( *.pth)");
    if(temlis.isEmpty())
    {
        ui->LE_PrinterM->setText("");
        return;
    }
    ui->LE_PrinterM->setText(temlis);
}

void traindataOCRCTPNform::on_PB_ViewPos_clicked()
{
    QDesktopServices::openUrl(QUrl::fromLocalFile(YtYoloDefine::toGetTrainPath()+"/"+m_ProcessName));

}
