#include "traindataform.h"
#include "ui_traindataform.h"
#include <QTextCodec>
#include <QFileDialog>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonParseError>
#include <QRegExp>
TrainDataForm::TrainDataForm(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::TrainDataForm)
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
    ui->ytRoiShowDisp->toSetBGColor(QColor(33,34,35));
    connect(this,&TrainDataForm::toSigGetSucess,this,&TrainDataForm::toGetSucess);
    toInitChartData();
    connect(&m_Temtimer,&QTimer::timeout,this,&TrainDataForm::toSlotApendWait);
}

TrainDataForm::~TrainDataForm()
{
    if(m_SetProcess)
    {
        m_SetProcess->close();
        delete m_SetProcess;
        m_SetProcess=nullptr;
    }
    delete ui;
}

void TrainDataForm::toSetProcessName(QString Setname)
{
    m_ProcessName=Setname;
    ui->LE_CurentProName->setText(Setname);
}

void TrainDataForm::toInitShow()
{
    //开始构造表格
    ui->TW_LabeSet->setRowCount(m_DataSetForm->m_YtYoloSetPro.m_NameList.size());
    for(int i=0;i<m_DataSetForm->m_YtYoloSetPro.m_NameList.size();i++)
    {
        qDebug()<<"init train form in row: "<<i;
        ui->TW_LabeSet->setItem(i,0,new QTableWidgetItem(QString::number(i+1)));
        //
        ui->TW_LabeSet->setItem(i,1,new QTableWidgetItem(m_DataSetForm->m_YtYoloSetPro.m_NameList.at(i)));

        if(i>=m_DataSetForm->m_TrainLabelSetfilename.size())
        {
            ui->TW_LabeSet->setItem(i,2,new QTableWidgetItem(QString::number(0)));
            ui->TW_LabeSet->setItem(i,3,new QTableWidgetItem(QString::number(0)));
            ui->TW_LabeSet->setItem(i,4,new QTableWidgetItem(QString::number(0)));
        }
        else
        {
            if(i<m_DataSetForm->m_TrainLabelSetfilename.size())
            {
                ui->TW_LabeSet->setItem(i,2,new QTableWidgetItem(QString::number(m_DataSetForm->m_TrainLabelSetfilename.at(i).size())));
            }
            if(i<m_DataSetForm->m_ValLabelSetfilename.size())
            {
                ui->TW_LabeSet->setItem(i,3,new QTableWidgetItem(QString::number(m_DataSetForm->m_ValLabelSetfilename.at(i).size())));
            }
            if(i<m_DataSetForm->m_BackGroundJsonfilename.size())
            {
                ui->TW_LabeSet->setItem(i,4,new QTableWidgetItem(QString::number(m_DataSetForm->m_BackGroundJsonfilename.at(i).size())));
            }
        }

    }

    for(int i=0;i<m_DataSetForm->m_YtYoloSetPro.m_NameList.size();i++)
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
    ui->SB_ImSize->setValue(m_ProTrainData.m_ImageSize);
    //
    ui->CB_Int8->setChecked(m_ProTrainData.m_Isint8);
    if(m_ProTrainData.m_ModelSize>=ui->CB_ModeSize->count())
    {
        m_ProTrainData.m_ModelSize=0;
    }
    ui->CB_ModeSize->setCurrentIndex(m_ProTrainData.m_ModelSize);
    ui->CB_Svgf16Rf->setCurrentText(QString::number(m_ProTrainData.m_Svgf16ReceptiveField));
    ui->CB_MultiScal->setChecked(m_ProTrainData.m_isMultiScal);
    //
    ui->CB_BachSize->setCurrentText(QString::number(m_ProTrainData.m_BathSize));
    ui->CB_Mocisk->setChecked(m_ProTrainData.m_isMosick);
    ui->CB_Works->setCurrentText(QString::number(m_ProTrainData.m_WorksThread));
    //
    if(m_ProTrainData.toGetChangle()==3)
    {
        ui->CB_Imagechange->setCurrentIndex(0);
    }
    else
    {
        ui->CB_Imagechange->setCurrentIndex(1);

    }


}

void TrainDataForm::toGetUidata()
{
    //
    m_ProTrainData.m_EpochNum=ui->SB_epoch->value();
    m_ProTrainData.m_ImageSize=ui->SB_ImSize->value();
    //
    m_ProTrainData.m_Isint8=ui->CB_Int8->isChecked();
    m_ProTrainData.m_ModelSize=ui->CB_ModeSize->currentIndex();
    m_ProTrainData.m_Svgf16ReceptiveField=ui->CB_Svgf16Rf->currentText().toInt();
    m_ProTrainData.m_isMultiScal=ui->CB_MultiScal->isChecked();
    //
    m_ProTrainData.m_BathSize=ui->CB_BachSize->currentText().toInt();
    m_ProTrainData.m_isMosick=(ui->CB_Mocisk->isChecked()==true ? 10 :0);
    m_ProTrainData.m_WorksThread=ui->CB_Works->currentText().toInt();
    //
    if(ui->CB_Imagechange->currentIndex()==0)
    {
        m_ProTrainData.m_SetImagechgle=3;
    }
    else
    {
        m_ProTrainData.m_SetImagechgle=1;
    }

    m_ProTrainData.toSaveData(YtYoloDefine::toGetDataPath()+"/"+m_ProcessName);

}
bool TrainDataForm::toIsSvgf16Mode() const
{
    if(m_DataSetForm==nullptr || ui==nullptr)
    {
        return false;
    }
    return m_DataSetForm->toGetRunIndex()==ProTrainData::YtSegment && ui->CB_ModeSize->currentText()=="SVGF16";
}

QString TrainDataForm::toSvgf16ScriptPath(QString scriptName) const
{
    return QString("E:/TruthEye/WorkDir/SegPyProject/%1").arg(scriptName);
}

void TrainDataForm::toCreateDirectProcess()
{
    if(m_SetProcess)
    {
        if(m_SetProcess->state()!=QProcess::NotRunning)
        {
            m_SetProcess->close();
            m_SetProcess->waitForFinished(1000);
        }
        delete m_SetProcess;
        m_SetProcess=nullptr;
    }
    m_SetProcess = new QProcess(this);
    connect(m_SetProcess,SIGNAL(readyRead()),this,SLOT(read_data()));
    connect(m_SetProcess,SIGNAL(readyReadStandardOutput()),this,SLOT(read_data()));
    connect(m_SetProcess,SIGNAL(errorOccurred(QProcess::ProcessError)),this,SLOT(error_process()));
    connect(m_SetProcess,SIGNAL(finished(int)),this,SLOT(finished_process()));
    m_SetProcess->setProcessChannelMode(QProcess::MergedChannels);
}

void TrainDataForm::toAppendProcessError(QString errorMessage)
{
    if(errorMessage.trimmed().isEmpty())
    {
        errorMessage="Unknown external process error.";
    }
    QString msg=QString("errorMessage: %1").arg(errorMessage);
    ui->plainTextEdit_Log->append(msg);
    ui->plainTextEdit_Log->update();
    qWarning()<<msg;
    QMessageBox::warning(this, QString("Error"), msg);
}

void TrainDataForm::toParseSvgf16Output(QString msg)
{
    m_Svgf16OutputBuffer+=msg;

    QRegExp lossExp("epoch=([0-9]+)/([0-9]+) loss=([0-9eE+\\-.]+)");
    int pos=0;
    while((pos=lossExp.indexIn(msg,pos))>=0)
    {
        int epoch=lossExp.cap(1).toInt();
        double loss=lossExp.cap(3).toDouble();
        if(epoch>0)
        {
            m_ProTrainIndex=epoch;
            ui->ChartWidget->toInsertData(1, epoch, static_cast<float>(loss));
        }
        pos+=qMax(1, lossExp.matchedLength());
    }

    int jsonStart=m_Svgf16OutputBuffer.indexOf("{");
    int jsonEnd=m_Svgf16OutputBuffer.lastIndexOf("}");
    if(jsonStart<0 || jsonEnd<=jsonStart)
    {
        return;
    }

    QByteArray jsonBytes=m_Svgf16OutputBuffer.mid(jsonStart,jsonEnd-jsonStart+1).toUtf8();
    QJsonParseError parseError;
    QJsonDocument doc=QJsonDocument::fromJson(jsonBytes,&parseError);
    if(parseError.error!=QJsonParseError::NoError || !doc.isObject())
    {
        return;
    }

    QJsonObject object=doc.object();
    if(object.contains("checkpoint"))
    {
        QString checkpoint=object.value("checkpoint").toString();
        if(!checkpoint.isEmpty())
        {
            m_Svgf16CheckpointPath=checkpoint;
        }
    }
    if(object.contains("onnx"))
    {
        QString onnxPath=object.value("onnx").toString();
        if(!onnxPath.isEmpty())
        {
            m_Svgf16OnnxPath=onnxPath;
        }
    }
    if(object.contains("ok") && object.value("ok").toBool()==false)
    {
        m_Svgf16LastErrorMessage=object.value("errorMessage").toString("External script returned ok=false.");
    }
}

bool TrainDataForm::toStartSvgf16Train()
{
    QString pythonExe=YtYoloDefine::toGetPythonPath()+"/python.exe";
    QString trainScript=toSvgf16ScriptPath("train.py");
    QString exportScript=toSvgf16ScriptPath("export_onnx.py");
    QString datasetYaml=YtYoloDefine::toGetDataPath()+"/"+m_ProcessName+"/Config.yaml";
    QString weightsDir=YtYoloDefine::toGetTrainPath()+"/"+m_ProcessName+"/segment/train/weights";
    m_Svgf16CheckpointPath=weightsDir+"/best.pt";
    m_Svgf16OnnxPath=weightsDir+"/best.onnx";

    if(!QFile::exists(pythonExe))
    {
        toAppendProcessError(QString("Python executable does not exist: %1").arg(pythonExe));
        return false;
    }
    if(!QFile::exists(trainScript))
    {
        toAppendProcessError(QString("SVGF16 train script does not exist: %1").arg(trainScript));
        return false;
    }
    if(!QFile::exists(exportScript))
    {
        toAppendProcessError(QString("SVGF16 export script does not exist: %1").arg(exportScript));
        return false;
    }
    if(!QFile::exists(datasetYaml))
    {
        toAppendProcessError(QString("Dataset yaml does not exist: %1").arg(datasetYaml));
        return false;
    }
    if(!QDir().mkpath(weightsDir))
    {
        toAppendProcessError(QString("Could not create weights directory: %1").arg(weightsDir));
        return false;
    }
    if(QFile::exists(m_Svgf16CheckpointPath) && !QFile::remove(m_Svgf16CheckpointPath))
    {
        toAppendProcessError(QString("Could not remove stale checkpoint: %1").arg(m_Svgf16CheckpointPath));
        return false;
    }

    if(m_SetProcess==nullptr || m_SetProcess->state()!=QProcess::NotRunning)
    {
        toCreateDirectProcess();
    }
    m_Svgf16ProcessStage=1;
    m_Svgf16LastErrorMessage.clear();
    m_Svgf16OutputBuffer.clear();
    m_ProTrainIndex=0;

    QStringList args;
    args<<trainScript
        <<"--dataset-type"<<"yolo"
        <<"--dataset-yaml"<<datasetYaml
        <<"--split"<<"train"
        <<"--receptive-field"<<QString::number(m_ProTrainData.m_Svgf16ReceptiveField)
        <<"--epochs"<<QString::number(m_ProTrainData.m_EpochNum)
        <<"--batch-size"<<QString::number(m_ProTrainData.m_BathSize)
        <<"--num-workers"<<QString::number(m_ProTrainData.m_WorksThread)
        <<"--output"<<m_Svgf16CheckpointPath;

    m_SetProcess->setWorkingDirectory(QFileInfo(trainScript).absolutePath());
    ui->plainTextEdit_Log->append(QString("Start SVGF16 train: %1 %2").arg(pythonExe).arg(args.join(" ")));
    m_SetProcess->start(pythonExe,args);
    if(!m_SetProcess->waitForStarted(3000))
    {
        QString err=m_SetProcess->errorString();
        m_Svgf16ProcessStage=0;
        toAppendProcessError(QString("Could not start SVGF16 train: %1").arg(err));
        return false;
    }

    ui->PB_RunTrain->setEnabled(false);
    ui->PB_StopRun->setEnabled(true);
    m_Temtimer.start(1000);
    return true;
}

bool TrainDataForm::toStartSvgf16Export()
{
    QString pythonExe=YtYoloDefine::toGetPythonPath()+"/python.exe";
    QString exportScript=toSvgf16ScriptPath("export_onnx.py");
    if(m_Svgf16CheckpointPath.isEmpty())
    {
        m_Svgf16CheckpointPath=YtYoloDefine::toGetTrainPath()+"/"+m_ProcessName+"/segment/train/weights/best.pt";
    }
    if(m_Svgf16OnnxPath.isEmpty())
    {
        m_Svgf16OnnxPath=YtYoloDefine::toGetTrainPath()+"/"+m_ProcessName+"/segment/train/weights/best.onnx";
    }

    if(!QFile::exists(pythonExe))
    {
        toAppendProcessError(QString("Python executable does not exist: %1").arg(pythonExe));
        m_Svgf16ProcessStage=0;
        return false;
    }
    if(!QFile::exists(exportScript))
    {
        toAppendProcessError(QString("SVGF16 export script does not exist: %1").arg(exportScript));
        m_Svgf16ProcessStage=0;
        return false;
    }
    if(!QFile::exists(m_Svgf16CheckpointPath))
    {
        toAppendProcessError(QString("Checkpoint does not exist: %1").arg(m_Svgf16CheckpointPath));
        m_Svgf16ProcessStage=0;
        return false;
    }
    if(QFile::exists(m_Svgf16OnnxPath) && !QFile::remove(m_Svgf16OnnxPath))
    {
        toAppendProcessError(QString("Could not remove stale onnx: %1").arg(m_Svgf16OnnxPath));
        m_Svgf16ProcessStage=0;
        return false;
    }

    if(m_SetProcess==nullptr || m_SetProcess->state()!=QProcess::NotRunning)
    {
        toCreateDirectProcess();
    }

    m_Svgf16ProcessStage=2;
    m_Svgf16LastErrorMessage.clear();
    m_Svgf16OutputBuffer.clear();

    QStringList args;
    args<<exportScript
        <<"--checkpoint"<<m_Svgf16CheckpointPath
        <<"--output"<<m_Svgf16OnnxPath
        <<"--input-size"<<QString::number(ui->SB_ImSize->value());

    m_SetProcess->setWorkingDirectory(QFileInfo(exportScript).absolutePath());
    ui->plainTextEdit_Log->append(QString("Start SVGF16 export: %1 %2").arg(pythonExe).arg(args.join(" ")));
    m_SetProcess->start(pythonExe,args);
    if(!m_SetProcess->waitForStarted(3000))
    {
        QString err=m_SetProcess->errorString();
        m_Svgf16ProcessStage=0;
        toAppendProcessError(QString("Could not start SVGF16 export: %1").arg(err));
        ui->PB_RunTrain->setEnabled(true);
        ui->PB_StopRun->setEnabled(false);
        m_Temtimer.stop();
        return false;
    }

    ui->PB_RunTrain->setEnabled(false);
    ui->PB_StopRun->setEnabled(true);
    m_Temtimer.start(1000);
    return true;
}
void TrainDataForm::read_data()
{
    //控制台分多次返回打印信息，每次都会发送readready并触发read_data
    //且最后会打印一次空字符，所以不能清空，不然plainTextEdit_Log就是空的。
    //ui->plainTextEdit_Log->clear();

    /* 接收数据 */
    QByteArray bytes = m_SetProcess->readAll();

    QString msg = (m_Svgf16ProcessStage!=0) ? QString::fromUtf8(bytes.constData(), bytes.size()) : QString::fromLocal8Bit(bytes.data());
    ui->plainTextEdit_Log->append(msg);
    ui->plainTextEdit_Log->update();
    if(m_Svgf16ProcessStage!=0)
    {
        toParseSvgf16Output(msg);
        return;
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
    if(msg.contains("Trace details"))
    {
        m_Temtimer.stop();
        return;
    }
    int getindex=msg.indexOf("No ");
    if(getindex>=0)
    {

        QString GetMsg=msg.mid(getindex,-1);
        QStringList temlis=GetMsg.split(" ");


        if(temlis.size()>5)
        {
            //            ui->ChartWidget->addPoint(0,QString(temlis[1]).toInt()-1,qMin(100.0,100*QString(temlis[5]).toDouble()));
            //            ui->ChartWidget->addPoint(1,QString(temlis[1]).toInt()-1,qMin(100.0,100*QString(temlis[3]).toDouble()));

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

                m_ProTrainIndex=QString(temlis[1]).toInt();
                if(m_ProTrainIndex==ui->SB_epoch->value())
                {
                    emit toSigGetSucess();
                    ui->PB_RunTrain->setEnabled(true);
                    ui->PB_StopRun->setEnabled(false);
                }
                else if(m_ProTrainIndex==1)
                {
                    QStringList temsi;
                    temsi<<"detect"<<"obb"<<"segment"<<"classify";
                    QString DestPath=YtYoloDefine::toGetTrainPath()+"/"+m_ProcessName+"/"+
                            temsi.at(m_DataSetForm->toGetRunIndex())+"/train/train_batch1.jpg";
                    if(QFile::exists(DestPath))
                    {
                        on_PB_Batch0_clicked();
                    }
                }
            }



        }
    }

}

void TrainDataForm::finished_process()
{
    int flag = m_SetProcess ? m_SetProcess->exitCode() : -1;

    if(m_Svgf16ProcessStage!=0)
    {
        int stage=m_Svgf16ProcessStage;
        m_Temtimer.stop();
        qDebug() << "SVGF16 finished:" << flag << stage << endl;

        if(stage==1)
        {
            if(flag!=0)
            {
                QString err=m_Svgf16LastErrorMessage.isEmpty() ? QString("SVGF16 train exited with code %1.").arg(flag) : m_Svgf16LastErrorMessage;
                m_Svgf16ProcessStage=0;
                ui->PB_RunTrain->setEnabled(true);
                ui->PB_StopRun->setEnabled(false);
                toAppendProcessError(err);
                return;
            }
            if(!m_Svgf16LastErrorMessage.isEmpty())
            {
                QString err=m_Svgf16LastErrorMessage;
                m_Svgf16ProcessStage=0;
                ui->PB_RunTrain->setEnabled(true);
                ui->PB_StopRun->setEnabled(false);
                toAppendProcessError(err);
                return;
            }
            if(!QFile::exists(m_Svgf16CheckpointPath))
            {
                m_Svgf16ProcessStage=0;
                ui->PB_RunTrain->setEnabled(true);
                ui->PB_StopRun->setEnabled(false);
                toAppendProcessError(QString("Checkpoint was not generated: %1").arg(m_Svgf16CheckpointPath));
                return;
            }
            toStartSvgf16Export();
            return;
        }

        if(stage==2)
        {
            bool ok=(flag==0 && m_Svgf16LastErrorMessage.isEmpty() && QFile::exists(m_Svgf16OnnxPath));
            QString err;
            if(flag!=0)
            {
                err=m_Svgf16LastErrorMessage.isEmpty() ? QString("SVGF16 export exited with code %1.").arg(flag) : m_Svgf16LastErrorMessage;
            }
            else if(!m_Svgf16LastErrorMessage.isEmpty())
            {
                err=m_Svgf16LastErrorMessage;
            }
            else if(!QFile::exists(m_Svgf16OnnxPath))
            {
                err=QString("ONNX was not generated: %1").arg(m_Svgf16OnnxPath);
            }

            m_Svgf16ProcessStage=0;
            ui->PB_RunTrain->setEnabled(true);
            ui->PB_StopRun->setEnabled(false);
            if(ok)
            {
                ui->plainTextEdit_Log->append(QString("SVGF16 export finished: %1").arg(m_Svgf16OnnxPath));
                emit toSigGetSucess();
            }
            else
            {
                toAppendProcessError(err);
            }
            return;
        }
    }

    m_Temtimer.stop();
    qDebug() << "Success:finishedProcess():" << flag <<m_ProTrainIndex<<ui->SB_epoch->value()<< endl;
}
void TrainDataForm::error_process()
{
    /* 接收数据 */
    int err_code  = m_SetProcess->exitCode();
    QString err = m_SetProcess->errorString();
    if(m_Svgf16ProcessStage!=0)
    {
        m_Svgf16ProcessStage=0;
        ui->PB_RunTrain->setEnabled(true);
        ui->PB_StopRun->setEnabled(false);
        m_Temtimer.stop();
        toAppendProcessError(QString("QProcess error: %1").arg(err));
        return;
    }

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

void TrainDataForm::toInitChartData()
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

void TrainDataForm::toGetSucess()
{

    m_Temtimer.stop();
    QMessageBox::about(0,u8"提示",u8"训练完成");

}

bool TrainDataForm::isrunstate()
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

void TrainDataForm::toSlotApendWait()
{
    ui->plainTextEdit_Log->append(QString(u8"wait do"));
    ui->plainTextEdit_Log->update();

}
void TrainDataForm::on_pushButton_clicked()
{

    if(!QFile::exists(YtYoloDefine::toGetPythonPath()+"/python.exe"))
    {
        QMessageBox::warning(0,u8"警告",u8"运行路径异常",u8"确定");
        return;
    }
    QDir temdir;
    temdir.setPath(YtYoloDefine::toGetTrainPath()+"/"+m_ProcessName);
    temdir.mkpath(YtYoloDefine::toGetTrainPath()+"/"+m_ProcessName);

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

    //D:\PythonEnv\python.exe  D:\PythonEnv\Scripts\yolo.exe settings runs_dir=D:/PythonEnv/runTest mlflow=false wandb=false datasets_dir=D:/PythonEnv/runTest/datasets

    //D:\PythonEnv\python.exe  D:\PythonEnv\Scripts\yolo.exe detect train data=G:/YoloV8ProDo/DataSheet/目标识别/Config.yaml model=D:/PythonEnv/model/yolo11s.pt epochs=30 imgsz=640 name=train exist_ok=true

    QString cmdDir = YtYoloDefine::toGetPythonPath().left(1)+":"+ "\r\n";
    m_SetProcess->write(cmdDir.toLocal8Bit().data(), qint64(cmdDir.toLocal8Bit().size()));


    cmdDir=QString("cd %1/model \r\n").arg(YtYoloDefine::toGetPythonPath());
    m_SetProcess->write(cmdDir.toLocal8Bit().data(), qint64(cmdDir.toLocal8Bit().size()));

    //    //执行运行目录设置
    cmdDir = QString("%1/python.exe %2/Scripts/yolo.exe settings runs_dir=%3 mlflow=false wandb=false\r\n")
            .arg(YtYoloDefine::toGetPythonPath())
            .arg(YtYoloDefine::toGetPythonPath())
            .arg(temdir.path().replace("/","\\\\"));

    //    qDebug()<<"Local8bit"<<cmdDir.toLocal8Bit().toHex(' ')<<cmdDir.toLocal8Bit().size();
    //    qDebug()<<"lantinbit"<<cmdDir.toLatin1().toHex(' ')<<cmdDir.toLatin1().size();

    m_SetProcess->write(cmdDir.toLocal8Bit().data(), qint64(cmdDir.toLocal8Bit().size()));

    //直接写json 文件
    //return;
    //    cmdDir=u8"D:/PythonEnv/python.exe  D:/PythonEnv/Scripts/yolo.exe detect train data=G:/YoloV8ProDo/DataSheet/目标识别/Config.yaml model=D:/PythonEnv/model/yolo11s.pt epochs=30 imgsz=640 name=train exist_ok=true\r\n";
    //     ui->plainTextEdit_Log->append(cmdDir);
    //    m_SetProcess->write(cmdDir.toLatin1().data(), qint64(cmdDir.length()));

    //执行训练设置
    cmdDir = QString("%1/python.exe %2/Scripts/yolo.exe %3 train data=%4 model=%5/model/%6 epochs=%7 imgsz=%8 name=train exist_ok=true \r\n")
            .arg(YtYoloDefine::toGetPythonPath())//1 运行目录
            .arg(YtYoloDefine::toGetPythonPath())//2 运行目录
            .arg("detect")//3 训练模式
            .arg(YtYoloDefine::toGetDataPath()+"/"+m_ProcessName+"/Config.yaml")//4 yml位置
            .arg(YtYoloDefine::toGetPythonPath())//5 运行目录
            .arg("yolo11n.pt")//6 pt文件名称
            .arg(30)//7 训练轮数
            .arg(640)//8 指定大小
            ;

    m_SetProcess->write(cmdDir.toLocal8Bit().data(), qint64(cmdDir.toLocal8Bit().size()));
}


void TrainDataForm::on_PB_RunTrain_clicked()
{
    if(!QFile::exists(YtYoloDefine::toGetPythonPath()+"/python.exe"))
    {
        QMessageBox::warning(0,u8"警告",u8"运行路径异常",u8"确定");
        return;
    }

    YtYoloDefine::toProFontData();
    //ui->ChartWidget->removeAll(0);
    //ui->ChartWidget->removeAll(1);
    //
    if(ui->CB_ModeSize->currentText().contains(u8"灰度"))
    {
        ui->CB_Imagechange->setCurrentText("1");
    }
    m_DataSetForm->toSaveData(ui->CB_Imagechange->currentText().toInt(),ui->CB_Mocisk->isChecked());
    ui->ChartWidget->toSetMaxVal(0, ui->SB_epoch->value());
    ui->ChartWidget->removeAllPoints();

    //    for(int i=0;i<ui->SB_epoch->value();i++)
    //    {
    //        ui->ChartWidget->toInsertData(0, i, i);
    //        ui->ChartWidget->toInsertData(1, i, 0.1*i);
    //    }


    //    return;
    toGetUidata();
    if(toIsSvgf16Mode())
    {
        toStartSvgf16Train();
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
        m_SetProcess->start("cmd.exe -Verb runAs");
    }
    QDir temdir;
    temdir.setPath(YtYoloDefine::toGetTrainPath()+"/"+m_ProcessName);
    temdir.mkpath(YtYoloDefine::toGetTrainPath()+"/"+m_ProcessName);
    //
    // qDebug()<<m_ProTrainData.toGetTrainCmd(m_ProcessName);
    QString cmdDir;
    QDir temdirS;
    {
        //是否启用继承训练
        QString PretrainModelPath = "";
        bool is_pretrian = QFile().exists(QString("%1/YtPretrained.pt").arg(YtYoloDefine::toGetTrainPath()+"/"+m_ProcessName));
        if(is_pretrian)
        {
            if(QDialog::Rejected==QMessageBox::question(0,u8"训练提示",u8"是否继承训练",u8"是",u8"否"))
            {
                PretrainModelPath = QString("%1/YtPretrained.pt").arg(YtYoloDefine::toGetTrainPath()+"/"+m_ProcessName);
            }
        }

        cmdDir = YtYoloDefine::toGetPythonPath().left(1)+":"+ "\r\n";
        m_SetProcess->write(cmdDir.toLocal8Bit().data(), qint64(cmdDir.toLocal8Bit().size()));


        cmdDir=QString("cd %1/model \r\n").arg(YtYoloDefine::toGetPythonPath());
        m_SetProcess->write(cmdDir.toLocal8Bit().data(), qint64(cmdDir.toLocal8Bit().size()));

        //    //执行运行目录设置
        cmdDir = QString("%1/python.exe %2/Scripts/yolo.exe settings runs_dir=%3 mlflow=false wandb=false\r\n")
                .arg(YtYoloDefine::toGetPythonPath())
                .arg(YtYoloDefine::toGetPythonPath())
                .arg(temdir.path().replace("/","\\\\"));

        m_SetProcess->write(cmdDir.toLocal8Bit().data(), qint64(cmdDir.toLocal8Bit().size()));

        //
        QStringList protask;
        protask<<"detect"<<"obb"<<"segment"<<"classify";
        temdirS.setPath(QString("%1/%2/%3").
                        arg(YtYoloDefine::toGetTrainPath()).
                        arg(m_ProcessName).
                        arg(protask.at(m_ProTrainData.m_TaskType))
                        );
        //

        cmdDir= m_ProTrainData.toGetTrainCmd(m_ProcessName, PretrainModelPath);
        qDebug()<<"train cmdDir: "<<cmdDir;
        m_SetProcess->write(cmdDir.toLocal8Bit().data(), qint64(cmdDir.toLocal8Bit().size()));
        //增加导出过程
        cmdDir= m_ProTrainData.toGeExportCmd(m_ProcessName);
        qDebug()<<cmdDir<<"PP";
        m_SetProcess->write(cmdDir.toLocal8Bit().data(), qint64(cmdDir.toLocal8Bit().size()));


    }
    //
    ui->PB_RunTrain->setEnabled(false);
    ui->PB_StopRun->setEnabled(true);
    m_Temtimer.start(1000);
}

void TrainDataForm::on_PB_ViewPos_clicked()
{
    QStringList temsi;
    temsi<<"detect"<<"obb"<<"segment"<<"classify";
    if(m_ProTrainData.m_TaskType>3)
    {
        QDesktopServices::openUrl(QUrl::fromLocalFile(YtYoloDefine::toGetDataPath()+"/"+m_ProcessName+"/results/weights/onnx"));

    }
    else
    {
        QDesktopServices::openUrl(QUrl::fromLocalFile(YtYoloDefine::toGetTrainPath()+"/"+m_ProcessName+"/"+temsi.at(m_DataSetForm->toGetRunIndex())+"/train/weights"));
    }
}

void TrainDataForm::on_PB_StopRun_clicked()
{
    m_SetProcess->kill();
    m_Svgf16ProcessStage=0;
    m_Svgf16LastErrorMessage.clear();
    m_Svgf16OutputBuffer.clear();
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

void TrainDataForm::on_PB_Batch0_clicked()
{

    QStringList temsi;
    temsi<<"detect"<<"obb"<<"segment"<<"classify"<<"Anii";
    QString DestPath=YtYoloDefine::toGetTrainPath()+"/"+m_ProcessName+"/"+temsi.at(m_DataSetForm->toGetRunIndex())+"/train/train_batch0.jpg";
    if(m_DataSetForm->toGetRunIndex()<4)
    {
        m_Getimage.load(DestPath);
    }
    else
    {
        DestPath=YtYoloDefine::toGetDataPath()+"/"+m_ProcessName+"/results/Patchcore/flat_enameled_wire/v0/images/DataSheet/"+m_ProcessName+"/train/error";
        QStringList tlis;
        tlis<<"*.png";
        QFileInfoList tget=YtYoloDefine::toGetPathFileInfo(DestPath,tlis);

        if(tget.size()>0)
        {
            m_Getimage.load(tget.at(0).absoluteFilePath());
        }
        //G:\YoloV8ProDo\DataSheet\anii\results\Patchcore\flat_enameled_wire\v0\images\DataSheet\anii\train\error
    }
    ui->ytRoiShowDisp->toSetImage(m_Getimage);


}

void TrainDataForm::on_PB_Batch1_clicked()
{
    QStringList temsi;
    temsi<<"detect"<<"obb"<<"segment"<<"classify"<<"Anii";
    QString DestPath=YtYoloDefine::toGetTrainPath()+"/"+m_ProcessName+"/"+
            temsi.at(m_DataSetForm->toGetRunIndex())+"/train/train_batch1.jpg";

    if(m_DataSetForm->toGetRunIndex()<4)
    {
        m_Getimage.load(DestPath);
    }
    else
    {
        DestPath=YtYoloDefine::toGetDataPath()+"/"+m_ProcessName+"/results/Patchcore/flat_enameled_wire/v0/images/DataSheet/"+m_ProcessName+"/train/error";
        QFileInfoList tget=YtYoloDefine::toGetPathFileInfo(DestPath,QStringList()<<"*.png");
        if(tget.size()>1)
        {
            m_Getimage.load(tget.at(1).absoluteFilePath());
        }
    }
    ui->ytRoiShowDisp->toSetImage(m_Getimage);
}

void TrainDataForm::on_PB_Batch2_clicked()
{
    QStringList temsi;
    temsi<<"detect"<<"obb"<<"segment"<<"classify"<<"Anii";
    QString DestPath=YtYoloDefine::toGetTrainPath()+"/"+m_ProcessName+"/"+
            temsi.at(m_DataSetForm->toGetRunIndex())+"/train/train_batch2.jpg";

    if(m_DataSetForm->toGetRunIndex()<4)
    {
        m_Getimage.load(DestPath);
    }
    else
    {
        DestPath=YtYoloDefine::toGetDataPath()+"/"+m_ProcessName+"/results/Patchcore/flat_enameled_wire/v0/images/DataSheet/"+m_ProcessName+"/train/error";
        QFileInfoList tget=YtYoloDefine::toGetPathFileInfo(DestPath,QStringList()<<"*.png");
        if(tget.size()>2)
        {
            m_Getimage.load(tget.at(2).absoluteFilePath());
        }
    }
    ui->ytRoiShowDisp->toSetImage(m_Getimage);
}

void TrainDataForm::on_PB_Val0_clicked()
{
    QStringList temsi;
    temsi<<"detect"<<"obb"<<"segment"<<"classify"<<"Anii";
    QString DestPath=YtYoloDefine::toGetTrainPath()+"/"+m_ProcessName+"/"+
            temsi.at(m_DataSetForm->toGetRunIndex())+"/train/val_batch0_labels.jpg";

    if(m_DataSetForm->toGetRunIndex()<4)
    {
        m_Getimage.load(DestPath);
    }
    else
    {
        DestPath=YtYoloDefine::toGetDataPath()+"/"+m_ProcessName+"/results/Patchcore/flat_enameled_wire/v0/images/DataSheet/"+m_ProcessName+"/train/error";
        QFileInfoList tget=YtYoloDefine::toGetPathFileInfo(DestPath,QStringList()<<"*.png");
        if(tget.size()>3)
        {
            m_Getimage.load(tget.at(3).absoluteFilePath());
        }
    }
    ui->ytRoiShowDisp->toSetImage(m_Getimage);
}

void TrainDataForm::on_PB_Val1_clicked()
{
    QStringList temsi;
    temsi<<"detect"<<"obb"<<"segment"<<"classify"<<"Anii";
    QString DestPath=YtYoloDefine::toGetTrainPath()+"/"+m_ProcessName+"/"+
            temsi.at(m_DataSetForm->toGetRunIndex())+"/train/val_batch0_pred.jpg";

    if(m_DataSetForm->toGetRunIndex()<4)
    {
        m_Getimage.load(DestPath);
    }
    else
    {
        DestPath=YtYoloDefine::toGetDataPath()+"/"+m_ProcessName+"/results/Patchcore/flat_enameled_wire/v0/images/DataSheet/"+m_ProcessName+"/train/error";
        QFileInfoList tget=YtYoloDefine::toGetPathFileInfo(DestPath,QStringList()<<"*.png");
        if(tget.size()>4)
        {
            m_Getimage.load(tget.at(4).absoluteFilePath());
        }
    }
    ui->ytRoiShowDisp->toSetImage(m_Getimage);
}

void TrainDataForm::on_PB_ModeCopy_clicked()
{
    QString getPtr=QFileDialog::getExistingDirectory();
    if(getPtr.isEmpty())
    {
        return;
    }
    //
    QStringList temsi;
    temsi<<"detect"<<"obb"<<"segment"<<"classify"<<"Anii";
    QFile temfile;
    temfile.setFileName(YtYoloDefine::toGetTrainPath()+"/"+m_ProcessName+"/"+temsi.at(m_DataSetForm->toGetRunIndex())+"/train/weights/best.onnx");
    if(!temfile.exists())
    {
        QMessageBox::about(0,u8"提示",u8"目标模型不存在");
        return;
    }
    QFile::copy(temfile.fileName(),QString("%1/Inference.onnx").arg(getPtr));
    //
    QFile file(QString("%1/labels.txt").arg(getPtr));
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text))
    {
        return;
    }
    QTextStream out(&file);
    out.setCodec("utf-8");
    for(int i=0;i<m_DataSetForm->m_YtYoloSetPro.m_NameList.size();i++)
    {
        out<<m_DataSetForm->m_YtYoloSetPro.m_NameList.at(i)<<"\n";
    }
    file.close();
}

void TrainDataForm::on_PB_OnnxOut_clicked()
{
    //保存预训练模型
    QStringList temsi;
    temsi<<"detect"<<"obb"<<"segment"<<"classify"<<"Anii";
    QFile temfile;
    temfile.setFileName(YtYoloDefine::toGetTrainPath()+"/"+m_ProcessName+"/"+temsi.at(m_DataSetForm->toGetRunIndex())+"/train/weights/best.pt");
    if(!temfile.exists())
    {
        QMessageBox::about(0,u8"提示",u8"目标模型不存在");
        return;
    }
    QFile::copy(temfile.fileName(),QString("%1/YtPretrained.pt").arg(YtYoloDefine::toGetTrainPath()+"/"+m_ProcessName));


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
    //ui->ChartWidget->removeAll(0);
    //ui->ChartWidget->removeAll(1);

    ui->ChartWidget->removeAllPoints();
    toGetUidata();
    if(toIsSvgf16Mode())
    {
        m_Svgf16CheckpointPath=temfile.fileName();
        m_Svgf16OnnxPath=YtYoloDefine::toGetTrainPath()+"/"+m_ProcessName+"/segment/train/weights/best.onnx";
        toStartSvgf16Export();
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
    temdir.setPath(YtYoloDefine::toGetTrainPath()+"/"+m_ProcessName);
    // qDebug()<<m_ProTrainData.toGetTrainCmd(m_ProcessName);

    QString cmdDir = YtYoloDefine::toGetPythonPath().left(1)+":"+ "\r\n";

    if(m_DataSetForm->toGetRunIndex()==4)
    {
        //异常检测单独处理
        cmdDir = YtYoloDefine::toGetDataPath().left(1)+":"+ "\r\n";
        m_SetProcess->write(cmdDir.toLocal8Bit().data(), qint64(cmdDir.toLocal8Bit().size()));


        cmdDir=QString("cd %1 \r\n").arg(YtYoloDefine::toGetDataPath()+"/"+m_ProcessName);
        m_SetProcess->write(cmdDir.toLocal8Bit().data(), qint64(cmdDir.toLocal8Bit().size()));

        cmdDir=QString("%1/python.exe %2/SetlProScrept/Anomalibonnx.py %3\r\n")
                .arg(YtYoloDefine::toGetPythonPath())
                .arg(YtYoloDefine::toGetPythonPath())
                .arg(ui->SB_ImSize->value());
        m_SetProcess->write(cmdDir.toUtf8().data(), qint64(cmdDir.toUtf8().size()));

    }
    else
    {
        //增加导出过程
        cmdDir= m_ProTrainData.toGeExportCmd(m_ProcessName);
        qDebug()<<cmdDir<<"PP";
        m_SetProcess->write(cmdDir.toLocal8Bit().data(), qint64(cmdDir.toLocal8Bit().size()));

        cmdDir= m_ProTrainData.toGeExportOpenVinoInt8Cmd(m_ProcessName);
        m_SetProcess->write(cmdDir.toLocal8Bit().data(), qint64(cmdDir.toLocal8Bit().size()));


    }


}

void TrainDataForm::on_SB_ImSize_valueChanged(int arg1)
{
    if(arg1%32!=0)
    {
        ui->SB_ImSize->setValue(arg1/32*32);
    }
}

void TrainDataForm::on_PB_OnnxMatch_clicked()
{
    //保存预训练模型
    QStringList temsi;
    temsi<<"detect"<<"obb"<<"segment"<<"classify"<<"Anii";
    QFile temfile;
    temfile.setFileName(YtYoloDefine::toGetTrainPath()+"/"+m_ProcessName+"/"+temsi.at(m_DataSetForm->toGetRunIndex())+"/train/weights/best.pt");
    if(!temfile.exists())
    {
        QMessageBox::about(0,u8"提示",u8"目标模型不存在");
        return;
    }
    QFile::copy(temfile.fileName(),QString("%1/YtPretrained.pt").arg(YtYoloDefine::toGetTrainPath()+"/"+m_ProcessName));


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
    //ui->ChartWidget->removeAll(0);
    //ui->ChartWidget->removeAll(1);

    ui->ChartWidget->removeAllPoints();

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
    temdir.setPath(YtYoloDefine::toGetTrainPath()+"/"+m_ProcessName);
    // qDebug()<<m_ProTrainData.toGetTrainCmd(m_ProcessName);

    QString cmdDir = YtYoloDefine::toGetPythonPath().left(1)+":"+ "\r\n";

    if(m_DataSetForm->toGetRunIndex()==4)
    {
        //异常检测单独处理
        cmdDir = YtYoloDefine::toGetDataPath().left(1)+":"+ "\r\n";
        m_SetProcess->write(cmdDir.toLocal8Bit().data(), qint64(cmdDir.toLocal8Bit().size()));


        cmdDir=QString("cd %1 \r\n").arg(YtYoloDefine::toGetDataPath()+"/"+m_ProcessName);
        m_SetProcess->write(cmdDir.toLocal8Bit().data(), qint64(cmdDir.toLocal8Bit().size()));

        cmdDir=QString("%1/python.exe %2/SetlProScrept/Anomalibonnx.py %3\r\n")
                .arg(YtYoloDefine::toGetPythonPath())
                .arg(YtYoloDefine::toGetPythonPath())
                .arg(ui->SB_ImSize->value());
        m_SetProcess->write(cmdDir.toUtf8().data(), qint64(cmdDir.toUtf8().size()));

    }
    else
    {
        //增加导出过程
        cmdDir= m_ProTrainData.toGeExportCmdBatch(m_ProcessName);
        qDebug()<<cmdDir<<"PP";
        temfile.setFileName(YtYoloDefine::toGetTrainPath()+"/"+m_ProcessName+"/"+temsi.at(m_DataSetForm->toGetRunIndex())+"/train/weights/"+m_ProcessName+"Batchtransd.onnx");

        if(temfile.exists()==false)
        {
            temfile.setFileName(YtYoloDefine::toGetTrainPath()+"/"+m_ProcessName+"/"+temsi.at(m_DataSetForm->toGetRunIndex())+"/train/weights/"+m_ProcessName+"Batch.onnx");
        }
        QString curentPath=QDir::currentPath();
        cmdDir += curentPath.left(1)+":"+ "\r\n";
        cmdDir+=QString("cd %1 \r\n").arg(curentPath);


        cmdDir+=QString("trtexec.exe --onnx=%1 --minShapes=images:1x%2x%3x%3 --optShapes=images:8x%2x%3x%3 --maxShapes=images:16x%2x%3x%3 --saveEngine=%1.engine\r\n")
                .arg(temfile.fileName()).arg(ui->CB_Imagechange->currentText().toInt()).arg(ui->SB_ImSize->value());
        //

        m_SetProcess->write(cmdDir.toLocal8Bit().data(), qint64(cmdDir.toLocal8Bit().size()));


    }
    m_Temtimer.start(1000);

}
