#include "traindataMlsdform.h"
#include "ui_traindataMlsdform.h"
#include "mlsdprocesser.h"
#include <QTextCodec>
#include <QFileDialog>
#include "yaml-cpp/yaml.h"
#include <iostream>
#include <fstream>
using namespace std;
TraindataMlsdform::TraindataMlsdform(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::TraindataMlsdform)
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
    connect(this,&TraindataMlsdform::toSigGetSucess,this,&TraindataMlsdform::toGetSucess);
    toInitChartData();
    connect(&m_Temtimer,&QTimer::timeout,this,&TraindataMlsdform::toSlotApendWait);
}

TraindataMlsdform::~TraindataMlsdform()
{
    if(m_SetProcess)
    {
        m_SetProcess->close();
        delete m_SetProcess;
        m_SetProcess=nullptr;
    }
    delete ui;
}

void TraindataMlsdform::toSetProcessName(QString Setname)
{
    m_ProcessName=Setname;
    ui->LE_CurentProName->setText(Setname);
}

void TraindataMlsdform::toInitShow()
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

void TraindataMlsdform::toGetUidata()
{
    //
    m_ProTrainData.m_EpochNum=ui->SB_epoch->value();
    m_ProTrainData.toSaveData(YtYoloDefine::toGetDataPath()+"/"+m_ProcessName);
}

void TraindataMlsdform::read_data()
{
    //控制台分多次返回打印信息，每次都会发送readready并触发read_data
    //且最后会打印一次空字符，所以不能清空，不然plainTextEdit_Log就是空的。
    //ui->plainTextEdit_Log->clear();

    /* 接收数据 */
    QByteArray bytes = m_SetProcess->readAll();

    QString msg = QString::fromLocal8Bit(bytes.data());
    ui->plainTextEdit_Log->append(msg);
    ui->plainTextEdit_Log->update();

    int epoch=0;
    double precision=0.0;
    int getindex=msg.indexOf("epo:");
    if(getindex>=0)
    {

        if(extractEpoAndPrecisionSimple(msg, epoch, precision))
        {

        }
        QString GetMsg=msg.mid(getindex,-1);
        QStringList temlis=GetMsg.split(",");


        if(temlis.size()>6)
        {

            int xPos = epoch;
            float Acc =  (float) precision;
//            float Loss = QString(temlis[3]).toDouble();



            ui->plainTextEdit_Log->append(QString(u8"--------迭代轮数: %1----精度: %2-------").arg(xPos).arg(Acc));
            ui->plainTextEdit_Log->update();
            if(xPos >= 0 && xPos < ui->SB_epoch->value())
            {
                ui->ChartWidget->toInsertData(0, xPos, Acc);
//                ui->ChartWidget->toInsertData(1, xPos, Loss);
            }

        }

    }

    if(epoch >= (ui->SB_epoch->value() -1) )
    {
//        if(msg.contains("model.onnx"))
//        {
            emit toSigGetSucess();
            ui->PB_RunTrain->setEnabled(true);
            ui->PB_StopRun->setEnabled(false);
//        }
//        return;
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

void TraindataMlsdform::finished_process()
{
    /* 接收数据 */
    int flag = m_SetProcess->exitCode();

    m_Temtimer.stop();
    /* 信息输出 */
    qDebug() << "Success:finishedProcess():" << flag <<m_ProTrainIndex<<ui->SB_epoch->value()<< endl;


}

void TraindataMlsdform::error_process()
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

void TraindataMlsdform::toInitChartData()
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

void TraindataMlsdform::toGetSucess()
{

    m_Temtimer.stop();
    QMessageBox::about(0,u8"提示",u8"训练完成");

}

bool TraindataMlsdform::isrunstate()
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

void TraindataMlsdform::toSlotApendWait()
{
    ui->plainTextEdit_Log->append(QString(u8"wait do"));
    ui->plainTextEdit_Log->update();

}

//void TraindataMlsdform::toGenYamldata()
//{

//    QFile::remove(YtYoloDefine::toGetDataPath()+"/"+m_ProcessName+"/OWN_config.yaml");

//    YAML::Node mSave;
//    ofstream fout(QString(YtYoloDefine::toGetDataPath()+"/"+m_ProcessName+"/OWN_config.yaml").toLocal8Bit());

//    mSave["GPUID"]=0;
//    mSave["WORKERS"]=8;
//    mSave["PRINT_FREQ"]=10;
//    mSave["SAVE_FREQ"]=100;
//    mSave["PIN_MEMORY"]=false;
//    mSave["OUTPUT_DIR"]="output";
//    /////////////////
//    mSave["CUDNN"]["BENCHMARK"]=true;
//    mSave["CUDNN"]["DETERMINISTIC"]=false;
//    mSave["CUDNN"]["ENABLED"]=true;
//    ///
//    mSave["DATASET"]["DATASET"]="OWN";
//    //mSave["DATASET"]["JSON_FILE"]=QString("{'train': 'train.csv', 'val': 'val.csv'}").toLocal8Bit().constData();
//    mSave["DATASET"]["JSON_FILE"]["train"]=QString(YtYoloDefine::toGetDataPath()+"/"+m_ProcessName+"/train.csv").toLocal8Bit().constData();
//    mSave["DATASET"]["JSON_FILE"]["val"]=QString(YtYoloDefine::toGetDataPath()+"/"+m_ProcessName+"/val.csv").toLocal8Bit().constData();

//    mSave["DATASET"]["STD"]=0.5;
//    mSave["DATASET"]["MEAN"]=0.5;
//    //读取一下keys
//    QString getkeys;
//    QFile temsfile(YtYoloDefine::toGetDataPath()+"/"+m_ProcessName+"/Keys.txt");
//    if (temsfile.open(QIODevice::ReadOnly | QIODevice::Text))
//    {
//        QTextStream in(&temsfile);
//        while (!in.atEnd())
//        {
//            QString line = in.readLine();
//            // 处理每一行数据
//            getkeys.append(line);
//        }
//    }
//    mSave["DATASET"]["ALPHABETS"]=getkeys.toLocal8Bit().constData();
//    //
//    mSave["TRAIN"]["BATCH_SIZE_PER_GPU"]=ui->SB_Batch->value();
//    mSave["TRAIN"]["SHUFFLE"]=true;
//    mSave["TRAIN"]["BEGIN_EPOCH"]=0;
//    mSave["TRAIN"]["END_EPOCH"]=ui->SB_epoch->value();
//    QString pthfilename=ui->LE_PretrainedPath->text();
//    if(pthfilename.isEmpty() || !QFile::exists(pthfilename))
//    {
//        mSave["TRAIN"]["RESUME"]["IS_RESUME"]=false;
//        mSave["TRAIN"]["RESUME"]["FILE"]="";
//    }
//    else
//    {
//        mSave["TRAIN"]["RESUME"]["IS_RESUME"]=true;
//        mSave["TRAIN"]["RESUME"]["FILE"]=pthfilename.toLocal8Bit().constData();
//    }

//    mSave["TRAIN"]["OPTIMIZER"]="adam";
//    mSave["TRAIN"]["LR"]=0.001;
//    mSave["TRAIN"]["Beta"]=0.5;
//    mSave["TRAIN"]["WD"]=1e-4;
//    mSave["TRAIN"]["LR_STEP"]=1;
//    mSave["TRAIN"]["LR_FACTOR"]=0.99;
//    mSave["TRAIN"]["MOMENTUM"]=0.9;
//    mSave["TRAIN"]["NESTEROV"]=false;
//    //

//    mSave["TRAIN"]["FINETUNE"]["IS_FINETUNE"]=false;
//    mSave["TRAIN"]["FINETUNE"]["FINETUNE_CHECKPOINIT"]="";
//    mSave["TRAIN"]["FINETUNE"]["FREEZE"]=true;
//    //
//    mSave["TEST"]["BATCH_SIZE_PER_GPU"]=8;
//    mSave["TEST"]["SHUFFLE"]=true;
//    mSave["TEST"]["PRINT_FREQ_TEST"]=10;
//    mSave["TEST"]["NUM_TEST_DISP"]=1;
//    //
//    mSave["MODEL"]["NAME"]="crnn";
//    mSave["MODEL"]["IMAGE_SIZE"]["H"]=ui->SB_TrianH->value();
//    mSave["MODEL"]["IMAGE_SIZE"]["W"]=600;
//    mSave["MODEL"]["NUM_CLASSES"]=getkeys.length();
//    mSave["MODEL"]["NUM_HIDDEN"]=256;

//    fout << mSave;
//    fout.close();



//}

bool TraindataMlsdform::extractEpoAndPrecisionSimple(const QString &mesString, int &epo, double &precision)
{
    bool epoFound = false;
    bool precisionFound = false;

    // 分割字符串
    QStringList parts = mesString.split(',');

    for (const QString& part : parts) {
        QString trimmed = part.trimmed();

        // 提取epo
        if (trimmed.contains("epo:")) {
            QStringList epoParts = trimmed.split("po:");
            if (epoParts.size() >= 2)
            {
//                qDebug()<<"epoParts[1].trimmed(): "<<epoParts[1].trimmed();
                epo = epoParts[1].trimmed().toInt(&epoFound);
            }
        }

        // 提取precision
        if (trimmed.contains("precision")) {
            // 查找括号内的数值
            int start = trimmed.indexOf('(');
            int end = trimmed.indexOf(')');
            if (start != -1 && end != -1 && end > start) {
                QString valueStr = trimmed.mid(start + 1, end - start - 1);
                precision = valueStr.toDouble(&precisionFound);
            }
        }
    }

    return epoFound && precisionFound;
}

void TraindataMlsdform::on_PB_RunTrain_clicked()
{
    QDir temdirs;
    temdirs.setPath(YtYoloDefine::toGetPythonPath()+"/OCRScrept/output");
    temdirs.removeRecursively();
//    toGenYamldata();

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
//        connect(m_SetProcess,SIGNAL(finished(int)),this,SLOT(finished_process()));                           //命令行结束处理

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


    MlsdYaml tYamlHander;
    tYamlHander.setBatchSize(ui->SB_Batch->value());
    tYamlHander.setEpochNum(ui->SB_epoch->value());
    tYamlHander.setImgDir(QString("%1/%2/1/").arg(YtYoloDefine::toGetLabelPath()).arg(m_ProcessName));
    tYamlHander.setInputSize(ui->SB_TrianH->value());
    tYamlHander.setOutputDir(QString("%1/%2/").arg(YtYoloDefine::toGetTrainPath()).arg(m_ProcessName));
    //
//    tYamlHander.setPretrainedPath(QString("%1/mlsd_pytorch/pretrained/best.pth").arg(YtYoloDefine::toGetPythonPath()));
    tYamlHander.setPretrainedPath(ui->LE_PretrainedPath->text());
    tYamlHander.setTrainJsonPath(QString("%1/%2/train.json").arg(YtYoloDefine::toGetDataPath()).arg(m_ProcessName));
    tYamlHander.setValidJsonPath(QString("%1/%2/val.json").arg(YtYoloDefine::toGetDataPath()).arg(m_ProcessName));
    QString ConfigPath = QString("%1/%2/train.yaml").arg(YtYoloDefine::toGetDataPath()).arg(m_ProcessName);
    tYamlHander.SaveMlsdYaml(ConfigPath);
    YtSleeP(1000);

    //切换至训练路经
//    cmdDir=QString("cd %1/mlsd_pytorch \r\n").arg(YtYoloDefine::toGetPythonPath());
//    m_SetProcess->write(cmdDir.toLocal8Bit().data(), qint64(cmdDir.toLocal8Bit().size()));


    //执行训练
    cmdDir = QString("%1/python.exe %2/mlsd_pytorch/train.py --config %3 \r\n")
            .arg(YtYoloDefine::toGetPythonPath())//1 运行目录
            .arg(YtYoloDefine::toGetPythonPath())//2 运行目录
            .arg(ConfigPath)//3 训练config
            ;

    //执行训练
//    cmdDir = QString("%1/python.exe F:/mlsd_pytorch-main/mlsd_pytorch/train.py --config %2 \r\n")
//            .arg(YtYoloDefine::toGetPythonPath())//1 运行目录
//            .arg(ConfigPath)//3 训练config
//            ;

    qDebug()<<"train cmdDir: "<<cmdDir;
    m_SetProcess->write(cmdDir.toLocal8Bit().data(), qint64(cmdDir.toLocal8Bit().size()));


    ui->PB_RunTrain->setEnabled(false);
    ui->PB_StopRun->setEnabled(true);
    m_Temtimer.start(1000);


}


void TraindataMlsdform::on_PB_StopRun_clicked()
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



void TraindataMlsdform::on_PB_OnnxOut_clicked()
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
    temfile.setFileName(YtYoloDefine::toGetTrainPath()+"/"+m_ProcessName+"/model_best.pth");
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


    cmdDir=QString("cd %1/OCRScrept \r\n").arg(YtYoloDefine::toGetPythonPath());
    m_SetProcess->write(cmdDir.toLocal8Bit().data(), qint64(cmdDir.toLocal8Bit().size()));

    //    //执行运行目录设置
    cmdDir = QString("%1/python.exe net2onnx.py --cfg %2/OWN_config.yaml --checkpoint %3 --Save_dir %4\r\n")
            .arg(YtYoloDefine::toGetPythonPath())
            .arg(YtYoloDefine::toGetDataPath()+"/"+m_ProcessName)
            .arg(YtYoloDefine::toGetTrainPath()+"/"+m_ProcessName+"/model_best.pth")
            .arg(YtYoloDefine::toGetTrainPath()+"/"+m_ProcessName);

    m_SetProcess->write(cmdDir.toLocal8Bit().data(), qint64(cmdDir.toLocal8Bit().size()));


}

void TraindataMlsdform::on_PB_ModeCopy_clicked()
{
//    toGenYamldata();
}

void TraindataMlsdform::on_PB_SelPreMode_clicked()
{
    QString temlis=QFileDialog::getOpenFileName(this,u8"选择模型文件","",u8"模型文件( *.pth)");
    if(temlis.isEmpty())
    {
        ui->LE_PretrainedPath->setText("");
        return;
    }
    ui->LE_PretrainedPath->setText(temlis);
}

void TraindataMlsdform::on_PB_ViewPos_clicked()
{
    QDesktopServices::openUrl(QUrl::fromLocalFile(YtYoloDefine::toGetTrainPath()+"/"+m_ProcessName));

}
