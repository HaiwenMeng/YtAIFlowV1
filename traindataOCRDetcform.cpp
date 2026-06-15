#include "traindataOCRDetcform.h"
#include "ui_traindataOCRDetcform.h"
#include <QTextCodec>
#include <QFileDialog>
#include "yaml-cpp/yaml.h"
#include <iostream>
#include <fstream>

using namespace std;
traindataOCRDetcform::traindataOCRDetcform(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::traindataOCRDetcform)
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
    connect(this,&traindataOCRDetcform::toSigGetSucess,this,&traindataOCRDetcform::toGetSucess);
    toInitChartData();
    connect(&m_Temtimer,&QTimer::timeout,this,&traindataOCRDetcform::toSlotApendWait);
}

traindataOCRDetcform::~traindataOCRDetcform()
{
    if(m_SetProcess)
    {
        m_SetProcess->close();
        delete m_SetProcess;
        m_SetProcess=nullptr;
    }
    delete ui;
}

void traindataOCRDetcform::toSetProcessName(QString Setname)
{
    m_ProcessName=Setname;
    ui->LE_CurentProName->setText(Setname);
}

void traindataOCRDetcform::toInitShow()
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

void traindataOCRDetcform::toGetUidata()
{
    //
    m_ProTrainData.m_EpochNum=ui->SB_epoch->value();
    m_ProTrainData.toSaveData(YtYoloDefine::toGetDataPath()+"/"+m_ProcessName);
}

void traindataOCRDetcform::read_data()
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

void traindataOCRDetcform::finished_process()
{
    /* 接收数据 */
    int flag = m_SetProcess->exitCode();

    m_Temtimer.stop();
    /* 信息输出 */
    qDebug() << "Success:finishedProcess():" << flag <<m_ProTrainIndex<<ui->SB_epoch->value()<< endl;


}

void traindataOCRDetcform::error_process()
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

void traindataOCRDetcform::toInitChartData()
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

void traindataOCRDetcform::toGetSucess()
{

    m_Temtimer.stop();
    QMessageBox::about(0,u8"提示",u8"训练完成");

}

bool traindataOCRDetcform::isrunstate()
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

void traindataOCRDetcform::toSlotApendWait()
{
    ui->plainTextEdit_Log->append(QString(u8"wait do"));
    ui->plainTextEdit_Log->update();

}

void traindataOCRDetcform::toGenYamldata()
{

    QFile::remove(YtYoloDefine::toGetDataPath()+"/"+m_ProcessName+"/Sconfig.yaml");

    YAML::Node mSave;

    // 基本信息
    mSave["name"] = "DBNet";

    // arch
    mSave["arch"]["type"] = "Model";

    mSave["arch"]["backbone"]["type"] = "resnet18";
    mSave["arch"]["backbone"]["pretrained"] = true;
    mSave["arch"]["backbone"]["in_channels"] = 3;

    mSave["arch"]["neck"]["type"] = "FPN";
    mSave["arch"]["neck"]["inner_channels"] = 256;

    mSave["arch"]["head"]["type"] = "DBHead";
    mSave["arch"]["head"]["out_channels"] = 2;
    mSave["arch"]["head"]["k"] = 50;

    // post_processing
    mSave["post_processing"]["type"] = "SegDetectorRepresenter";
    mSave["post_processing"]["args"]["thresh"] = 0.2;
    mSave["post_processing"]["args"]["box_thresh"] = 0.5;
    mSave["post_processing"]["args"]["max_candidates"] = 1000;
    mSave["post_processing"]["args"]["unclip_ratio"] = 2;
    mSave["post_processing"]["args"]["min_size"] = 3;

    // metric
    mSave["metric"]["type"] = "QuadMetric";
    mSave["metric"]["args"]["is_output_polygon"] = false;

    // loss
    mSave["loss"]["type"] = "DBLoss";
    mSave["loss"]["alpha"] = 1;
    mSave["loss"]["beta"] = 10;
    mSave["loss"]["ohem_ratio"] = 3;

    // optimizer
    mSave["optimizer"]["type"] = "Adam";
    mSave["optimizer"]["args"]["lr"] = 0.001;
    mSave["optimizer"]["args"]["weight_decay"] = 0;
    mSave["optimizer"]["args"]["amsgrad"] = true;

    // lr_scheduler
    mSave["lr_scheduler"]["type"] = "WarmupPolyLR";
    mSave["lr_scheduler"]["args"]["warmup_epoch"] = 3;

    // trainer
    mSave["trainer"]["CUDA_VISIBLE_DEVICES"] = 0;
    mSave["trainer"]["seed"] = 2;
    mSave["trainer"]["epochs"] = ui->SB_epoch->value();
    mSave["trainer"]["log_interval"] = 5;
    mSave["trainer"]["resume_checkpoint"] = ui->LE_PrinterM->text().toUtf8().data();
    mSave["trainer"]["output_dir"] = QString(YtYoloDefine::toGetTrainPath()+"/"+m_ProcessName).toUtf8().data();

    // dataset.train
    auto train_dataset = mSave["dataset"]["train"]["dataset"]["args"];
    train_dataset["img_mode"] = "RGB";
    train_dataset["filter_keys"] = YAML::Load("[img_path, img_name, text_polys, texts, ignore_tags, shape]");
    train_dataset["ignore_tags"] = YAML::Load("[ '*', '###' ]");

    // data_path
    train_dataset["data_path"] = YAML::Load(QString("[ '%1' ]").arg(YtYoloDefine::toGetDataPath()+"/"+m_ProcessName+"/train.csv")
                                          .toUtf8().constData());
    //train_dataset["data_path"] = QString(YtYoloDefine::toGetDataPath()+"/"+m_ProcessName+"/train.csv").toLocal8Bit().constData();//YAML::Load("[ 'G:/YoloV8ProDo/DataSheet/Textt/train.csv' ]");

    // pre_processes 数组
    YAML::Node pre_processes = YAML::Node(YAML::NodeType::Sequence);

    // IaaAugment
    YAML::Node iaa;
    iaa["type"] = "IaaAugment";
    iaa["args"] = YAML::Load(R"(
          - { type: Fliplr, args: { p: 0.5 } }
          - { type: Affine, args: { rotate: [ -10, 10 ] } }
          - { type: Resize, args: { size: [ 0.5, 3 ] } }
        )");
    pre_processes.push_back(iaa);

    // EastRandomCropData
    YAML::Node crop;
    crop["type"] = "EastRandomCropData";
    crop["args"]["size"] = YAML::Load("[640, 640]");
    crop["args"]["max_tries"] = 50;
    crop["args"]["keep_ratio"] = true;
    pre_processes.push_back(crop);

    // MakeBorderMap
    YAML::Node border;
    border["type"] = "MakeBorderMap";
    border["args"]["shrink_ratio"] = 0.4;
    border["args"]["thresh_min"] = 0.3;
    border["args"]["thresh_max"] = 0.7;
    pre_processes.push_back(border);

    // MakeShrinkMap
    YAML::Node shrink;
    shrink["type"] = "MakeShrinkMap";
    shrink["args"]["shrink_ratio"] = 0.4;
    shrink["args"]["min_text_size"] = 8;
    pre_processes.push_back(shrink);

    train_dataset["pre_processes"] = pre_processes;

    // transforms
    YAML::Node transforms = YAML::Node(YAML::NodeType::Sequence);
    YAML::Node toTensor, normalize;

    toTensor["type"] = "ToTensor";
    toTensor["args"] = YAML::Node(YAML::NodeType::Map); // 空 map

    normalize["type"] = "Normalize";
    normalize["args"]["mean"] = YAML::Load("[0.462, 0.450, 0.440]");
    normalize["args"]["std"] = YAML::Load("[0.271, 0.270, 0.274]");

    transforms.push_back(toTensor);
    transforms.push_back(normalize);
    train_dataset["transforms"] = transforms;

    // loader
    mSave["dataset"]["train"]["loader"]["batch_size"] = 4;
    mSave["dataset"]["train"]["loader"]["shuffle"] = true;
    mSave["dataset"]["train"]["loader"]["pin_memory"] = true;
    mSave["dataset"]["train"]["loader"]["num_workers"] = 6;
    mSave["dataset"]["train"]["loader"]["collate_fn"] = "";

    // validate
    auto val_dataset = mSave["dataset"]["validate"]["dataset"]["args"];
    val_dataset["data_path"] = YAML::Load(QString("[ '%1' ]").arg(YtYoloDefine::toGetDataPath()+"/"+m_ProcessName+"/val.csv")
                                          .toUtf8().constData());//QString(YtYoloDefine::toGetDataPath()+"/"+m_ProcessName+"/val.csv").toLocal8Bit().constData();

    YAML::Node val_transforms = YAML::Node(YAML::NodeType::Sequence);
    val_transforms.push_back(toTensor); // 复用 ToTensor
    val_transforms.push_back(normalize); // 复用 Normalize
    val_dataset["transforms"] = val_transforms;

    YAML::Node val_pre_processes = YAML::Node(YAML::NodeType::Sequence);
    YAML::Node resize;
    resize["type"] = "ResizeShortSize";
    resize["args"]["short_size"] = 736;
    resize["args"]["resize_text_polys"] = false;
    val_pre_processes.push_back(resize);
    val_dataset["pre_processes"] = val_pre_processes;

    val_dataset["img_mode"] = "RGB";
    val_dataset["filter_keys"] = YAML::Node(YAML::NodeType::Sequence); // 空数组
    val_dataset["ignore_tags"] = YAML::Load("[ '*', '###' ]");

    mSave["dataset"]["validate"]["loader"]["batch_size"] = 1;
    mSave["dataset"]["validate"]["loader"]["shuffle"] = true;
    mSave["dataset"]["validate"]["loader"]["pin_memory"] = false;
    mSave["dataset"]["validate"]["loader"]["num_workers"] = 4;
    mSave["dataset"]["validate"]["loader"]["collate_fn"] = "ICDARCollectFN";

    ofstream fout(QString(YtYoloDefine::toGetDataPath()+"/"+m_ProcessName+"/Sconfig.yaml").toLocal8Bit(),
                  std::ios::binary);

    fout << YAML::Dump(mSave);
    fout.close();



}

void traindataOCRDetcform::on_PB_RunTrain_clicked()
{

    QDir temdirs;
    QFile file(QString("%1%2").arg(QStandardPaths::writableLocation(QStandardPaths::RuntimeLocation)).arg("/.cache/torch/hub/checkpoints/resnet18-5c106cde.pth"));
    if(!file.exists())
    {
        QFileInfo temfff(file.fileName());
        temdirs.setPath(temfff.filePath());
        temdirs.mkpath(temfff.path());
        QFile::copy(YtYoloDefine::toGetPythonPath()+"/DBNet/resnet18.pth",file.fileName());
    }

    temdirs.setPath(YtYoloDefine::toGetPythonPath()+"/DBNet/output");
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


    cmdDir=QString("cd %1/DBNet \r\n").arg(YtYoloDefine::toGetPythonPath());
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


void traindataOCRDetcform::on_PB_StopRun_clicked()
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



void traindataOCRDetcform::on_PB_OnnxOut_clicked()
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

void traindataOCRDetcform::on_PB_ModeCopy_clicked()
{
    toGenYamldata();
}

void traindataOCRDetcform::on_PB_SelPreMode_clicked()
{
    QString temlis=QFileDialog::getOpenFileName(this,u8"选择模型文件","",u8"模型文件( *.pth)");
    if(temlis.isEmpty())
    {
        ui->LE_PrinterM->setText("");
        return;
    }
    ui->LE_PrinterM->setText(temlis);
}

void traindataOCRDetcform::on_PB_ViewPos_clicked()
{
    QDesktopServices::openUrl(QUrl::fromLocalFile(YtYoloDefine::toGetTrainPath()+"/"+m_ProcessName));

}
