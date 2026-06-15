#include "ProJectForm.h"
#include "ui_ProJectForm.h"
#include "setnamedialog.h"
#include <QDir>
#include "setlabelname.h"
#include "filecopysetdlg.h"
#include "renamedlg.h"
ProJectForm::ProJectForm(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::ProJectForm)
{
    ui->setupUi(this);
    ui->stackedWidget->setCurrentIndex(0);
    ui->TW_ListTask->verticalHeader()->setVisible(false);   //隐藏垂直表头
    ui->TW_ListTask->horizontalHeader()->setStretchLastSection(true);
    ui->TW_ListTask->setEditTriggers(QAbstractItemView::NoEditTriggers);  //不可编辑
    ui->TW_ListTask->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->TW_ListTask->setSelectionBehavior(QAbstractItemView::SelectRows);   //选择一行
    ui->TW_ListTask->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    //
    ui->TW_LabeSet->verticalHeader()->setVisible(false);   //隐藏垂直表头
    ui->TW_LabeSet->horizontalHeader()->setStretchLastSection(true);
    ui->TW_LabeSet->setEditTriggers(QAbstractItemView::NoEditTriggers);  //不可编辑
    ui->TW_LabeSet->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->TW_LabeSet->setSelectionBehavior(QAbstractItemView::SelectRows);   //选择一行
    ui->TW_LabeSet->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    //

}

ProJectForm::~ProJectForm()
{
    delete ui;
}

void ProJectForm::toInit()
{
    //每次的初始化其实都一样
    ui->TW_ListTask->setRowCount(0);
    //
    m_GetProJectList=YtYoloDefine::toGetPathDirInfo(YtYoloDefine::toGetLabelPath());
    //
    ui->TW_ListTask->setRowCount(m_GetProJectList.size());
    for(int i=0;i<m_GetProJectList.size();i++)
    {

        ui->TW_ListTask->setItem(i,0,new QTableWidgetItem(QString::number(i+1)));
        ui->TW_ListTask->setItem(i,1,new QTableWidgetItem(m_GetProJectList.at(i).fileName()));
        ui->TW_ListTask->setItem(i,2,new QTableWidgetItem(m_GetProJectList.at(i).birthTime().toString("yyyy-MM-dd hh:mm:ss")));

        for(int j=0;j<3;j++)
        {
            ui->TW_ListTask->item(i,j)->setTextAlignment(Qt::AlignCenter);
        }

    }
}

void ProJectForm::toUpShowSetProInfo(QString Name)
{
    ui->plainTextEdit->clear();
        //
        ui->plainTextEdit->appendPlainText(QString(u8"当前项目名称:\n%1").arg(Name));
        ui->plainTextEdit->appendPlainText(QString(u8"说明信息:"));
        //
        ui->plainTextEdit->appendPlainText(m_YtYoloSetPro.toGetInfoSet());
        //

        //m_YtYoloSetPro.toAppendLabelInfo("1",Qt::red);

        ui->TW_LabeSet->setRowCount(m_YtYoloSetPro.toGetLabelName().size());

        for(int i=0;i<m_YtYoloSetPro.toGetLabelName().size();i++)
        {
            ui->TW_LabeSet->setItem(i,0,new QTableWidgetItem(QString::number(i+1)));
            ui->TW_LabeSet->setItem(i,1,new QTableWidgetItem(m_YtYoloSetPro.toGetLabelName().at(i)));

            ui->TW_LabeSet->setItem(i,2,new QTableWidgetItem(""));
            for(int j=0;j<3;j++)
            {
                ui->TW_LabeSet->item(i,j)->setTextAlignment(Qt::AlignCenter);
                if(j==2)
                {
                    ui->TW_LabeSet->item(i,j)->setBackgroundColor(m_YtYoloSetPro.toGetColorDefine().at(i));
                }
            }
        }
        QFileInfoList tgetlis=YtYoloDefine::toGetPathDirInfo(YtYoloDefine::toGetLabelPath()+"/"+m_ProcessName);
        QFileIconProvider ticoset;
        ui->listWidget->clear();
        for(int i=0;i<tgetlis.size();i++)
        {
            ui->listWidget->addItem(tgetlis.at(i).fileName());
            ui->listWidget->item(i)->setIcon(ticoset.icon(QFileIconProvider::Folder));
        }


}


void ProJectForm::on_PB_Add_clicked()
{
    SetNameDialog tDlg;
    tDlg.setWindowFlags(Qt::SubWindow);
    if(QDialog::Accepted==tDlg.exec())
    {
        QDir temdir;
        temdir.setPath(QString("%1/%2").arg(YtYoloDefine::toGetLabelPath()).arg(tDlg.toGetRest()));
        if(temdir.exists())
        {
            QMessageBox::warning(0,u8"警告",u8"项目已存在",u8"确定");
            return;
        }
        else
        {
            temdir.mkpath(QString("%1/%2").arg(YtYoloDefine::toGetLabelPath()).arg(tDlg.toGetRest()));
            QFileInfo teminfo;
            teminfo.setFile(temdir.absolutePath());
            m_GetProJectList.insert(0,teminfo);
            ui->TW_ListTask->insertRow(0);
            ui->TW_ListTask->setItem(0,0,new QTableWidgetItem(QString::number(1)));
            ui->TW_ListTask->setItem(0,1,new QTableWidgetItem(m_GetProJectList.at(0).fileName()));
            ui->TW_ListTask->setItem(0,2,new QTableWidgetItem(m_GetProJectList.at(0).birthTime().toString("yyyy-MM-dd hh:mm:ss")));

            for(int j=0;j<3;j++)
            {
                ui->TW_ListTask->item(0,j)->setTextAlignment(Qt::AlignCenter);
            }
            for(int i=0;i<m_GetProJectList.size();i++)
            {
                ui->TW_ListTask->item(i,0)->setText(QString::number(i+1));
            }
            ui->TW_ListTask->setCurrentItem(ui->TW_ListTask->item(0,-1));
            //
            m_YtYoloSetPro.toLoadData(temdir.path());
            m_YtYoloSetPro.toSetInfoSet(tDlg.toGetProJectInfo());
            m_YtYoloSetPro.toSaveData(temdir.path());


        }
    }
}

void ProJectForm::on_PB_Remove_clicked()
{
    int index=ui->TW_ListTask->currentRow();
    if(index<0)
    {
        return;
    }
    //
    QDir temdir;
    temdir.setPath(m_GetProJectList.at(index).absoluteFilePath());
    if(1==QMessageBox::question(0,u8"警告",u8"确认删除，将不可恢复",u8"取消",u8"确认"))
    {

        if(true==temdir.removeRecursively())
        {
            //
            temdir.setPath(YtYoloDefine::toGetDataPath()+"/"+m_GetProJectList.at(index).fileName());
            if(temdir.exists())
            {
                temdir.removeRecursively();
            }

            temdir.setPath(YtYoloDefine::toGetTrainPath()+"/"+m_GetProJectList.at(index).fileName());
            if(temdir.exists())
            {
                temdir.removeRecursively();
            }
            temdir.setPath(YtYoloDefine::toGetValuePath()+"/"+m_GetProJectList.at(index).fileName());
            if(temdir.exists())
            {
                temdir.removeRecursively();
            }

            //
            QMessageBox::about(0,u8"提示",QString(u8"删除项目%1成功").arg(m_GetProJectList.at(index).fileName()));
            ui->TW_ListTask->removeRow(index);
            m_GetProJectList.removeAt(index);
            for(int i=0;i<m_GetProJectList.size();i++)
            {
                ui->TW_ListTask->item(i,0)->setText(QString::number(i+1));
            }
            ui->TW_ListTask->setCurrentItem(ui->TW_ListTask->item(0,-1));
        }
        else
        {
            QMessageBox::warning(0,u8"提示",QString(u8"删除项目%11失败").arg(m_GetProJectList.at(index).fileName()),u8"取消",u8"确认");

        }
    }

}

void ProJectForm::on_PB_ClearAll_clicked()
{
    if(1==QMessageBox::question(0,u8"警告",u8"确认删除，将不可恢复",u8"取消",u8"确认"))
    {

        for(int i=0;i<m_GetProJectList.size();i++)
        {
            QDir temdir;

            temdir.setPath(m_GetProJectList.at(i).absoluteFilePath());
            if(temdir.exists())
            {
                temdir.removeRecursively();
            }


            temdir.setPath(YtYoloDefine::toGetDataPath()+"/"+m_GetProJectList.at(i).fileName());
            if(temdir.exists())
            {
                temdir.removeRecursively();
            }

            temdir.setPath(YtYoloDefine::toGetTrainPath()+"/"+m_GetProJectList.at(i).fileName());
            if(temdir.exists())
            {
                temdir.removeRecursively();
            }
            temdir.setPath(YtYoloDefine::toGetValuePath()+"/"+m_GetProJectList.at(i).fileName());
            if(temdir.exists())
            {
                temdir.removeRecursively();
            }
        }
    }
    emit sigProcessName("");
}

void ProJectForm::on_PB_ReName_clicked()
{
    int index=ui->TW_ListTask->currentRow();
    if(index<0)
    {
        return;
    }
    //
    SetNameDialog tDlg;

    tDlg.setWindowFlags(Qt::SubWindow);
    if(QDialog::Accepted==tDlg.exec())
    {
        QDir temdir;
        temdir.setPath(QString("%1/%2").arg(YtYoloDefine::toGetLabelPath()).arg(tDlg.toGetRest()));
        if(temdir.exists())
        {
            QMessageBox::warning(0,u8"警告",u8"项目已存在",u8"确定");
            return;
        }
        else
        {
            //开始重命名
            QString OldName;
            QString newPatName;
            //

            temdir.setPath(YtYoloDefine::toGetDataPath()+"/"+m_GetProJectList.at(index).fileName());
            if(temdir.exists())
            {
                newPatName=YtYoloDefine::toGetDataPath()+"/"+tDlg.toGetRest();
                OldName=temdir.path();
                temdir.rename(OldName,newPatName);
            }

            temdir.setPath(YtYoloDefine::toGetTrainPath()+"/"+m_GetProJectList.at(index).fileName());
            if(temdir.exists())
            {
                newPatName=YtYoloDefine::toGetTrainPath()+"/"+tDlg.toGetRest();
                OldName=temdir.path();
                temdir.rename(OldName,newPatName);
            }
            temdir.setPath(YtYoloDefine::toGetValuePath()+"/"+m_GetProJectList.at(index).fileName());
            if(temdir.exists())
            {
                newPatName=YtYoloDefine::toGetValuePath()+"/"+tDlg.toGetRest();
                OldName=temdir.path();
                temdir.rename(OldName,newPatName);
            }
            ////////////
            OldName=m_GetProJectList.at(index).absoluteFilePath();
            newPatName=temdir.path();
            temdir.rename(OldName,newPatName);
            //
            m_GetProJectList[index].setFile(newPatName);

            ui->TW_ListTask->item(index,1)->setText(m_GetProJectList.at(index).fileName());
            //
        }
    }

}

void ProJectForm::on_PB_ViewPos_clicked()
{
    int index=ui->TW_ListTask->currentRow();
    if(index<0)
    {
        return;
    }
    qDebug()<<m_GetProJectList.at(index).absoluteFilePath()<<"zz";
    QDesktopServices::openUrl(QUrl::fromLocalFile(m_GetProJectList.at(index).absoluteFilePath()));
}

void ProJectForm::on_TW_ListTask_itemSelectionChanged()
{
    int index=ui->TW_ListTask->currentRow();
    if(index<0)
    {
        return;
    }

    m_YtYoloSetPro.toLoadData(m_GetProJectList.at(index).absoluteFilePath());
    m_ProcessName=m_GetProJectList.at(index).fileName();
    toUpShowSetProInfo(m_GetProJectList.at(index).fileName());

    emit sigProcessName(m_ProcessName);

}

