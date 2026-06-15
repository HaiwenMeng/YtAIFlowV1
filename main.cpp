#include "maindlg.h"
#include <QApplication>
#include "ytframelesswidgetlib.h"
#include "ytlogprolib.h"
#include "singleinstance.h"
#include "ytglobcorlib.h"
#include <QTranslator>
#include "YtProSecsss.h"
#include "ytyolodefine.h"
#include <QColor>
#include <QDebug>
#include <QFile>
#include <QFont>
#include <QIcon>
#include <QIODevice>
#include <QPalette>
#include <QTimer>

#ifdef Q_OS_WIN32
#include <windows.h>
#endif
namespace
{
void applyCommercialTheme(QApplication *app)
{
    if (!app)
    {
        return;
    }

    QFont font = app->font();
    font.setFamily(QStringLiteral("Microsoft YaHei UI"));
    font.setPointSize(10);
    app->setFont(font);

    QPalette palette;
    palette.setColor(QPalette::Window, QColor(16, 20, 27));
    palette.setColor(QPalette::WindowText, QColor(230, 237, 247));
    palette.setColor(QPalette::Base, QColor(14, 20, 30));
    palette.setColor(QPalette::AlternateBase, QColor(21, 28, 40));
    palette.setColor(QPalette::Text, QColor(230, 237, 247));
    palette.setColor(QPalette::Button, QColor(32, 40, 56));
    palette.setColor(QPalette::ButtonText, QColor(230, 237, 247));
    palette.setColor(QPalette::Highlight, QColor(46, 111, 175));
    palette.setColor(QPalette::HighlightedText, QColor(255, 255, 255));
    palette.setColor(QPalette::ToolTipBase, QColor(32, 40, 56));
    palette.setColor(QPalette::ToolTipText, QColor(230, 237, 247));
    app->setPalette(palette);

    QFile styleFile(QStringLiteral(":/styles/dark.qss"));
    if (!styleFile.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        qWarning() << "Failed to load commercial theme qss:" << styleFile.errorString();
        return;
    }
    app->setStyleSheet(QString::fromUtf8(styleFile.readAll()));
}

#ifdef Q_OS_WIN32
typedef HRESULT (WINAPI *DwmSetWindowAttributeFn)(HWND, DWORD, LPCVOID, DWORD);
#endif

void applyDarkTitleBar(QWidget *widget)
{
    if (!widget)
    {
        return;
    }

#ifdef Q_OS_WIN32
    HWND hwnd = reinterpret_cast<HWND>(widget->winId());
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
        RedrawWindow(hwnd, nullptr, nullptr, RDW_INVALIDATE | RDW_FRAME);
    }

    FreeLibrary(dwmApi);
#else
    Q_UNUSED(widget);
#endif
}
}
int main(int argc, char *argv[])
{
#ifdef Q_OS_WIN32
    QCoreApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
    QCoreApplication::setAttribute(Qt::AA_UseHighDpiPixmaps);
    QGuiApplication::setHighDpiScaleFactorRoundingPolicy(Qt::HighDpiScaleFactorRoundingPolicy::PassThrough);
#endif
    QApplication a(argc, argv);
    a.setWindowIcon(QIcon(QStringLiteral(":/ResourYolo/Soft.ico")));
    applyCommercialTheme(&a);
    QGuiApplication::setAttribute(Qt::AA_DontCreateNativeWidgetSiblings);
    toInitTranlateData();
    //
//    if(toInitIdPro()<10)
//    {
//        YtMessageBox::YtShowError(u8"警告",u8"无授权");
//        toCloseIdPro();
//        //a.exec();
//        return 0;
//    }

//    toSetCurentAuthor(toGetCurrentSet());

    QTranslator Protan;
    Protan.load(":/Resource/qt_zh_CN.qm");

    QSharedMemory sharedMemory;
    if (!CSingleInstance::isSingleInstance(sharedMemory, u8"颖图深度学习软件")) {
        return 0;
    }


    MainDlg w;
    w.setWindowIcon(QIcon(QStringLiteral(":/ResourYolo/Soft.ico")));
    a.installTranslator(&Protan);
    w.show();
    applyDarkTitleBar(&w);
    QTimer::singleShot(0, &w, [&w]() { applyDarkTitleBar(&w); });
    QTimer::singleShot(120, &w, [&w]() { applyDarkTitleBar(&w); });
    toTranslateControls(&w);
    a.exec();
    //YtFrameLessWidgetLib::YtSetShowForm(&w, YtStGetBuildTime);
    toCloseIdPro();
    toSaveDataCapter();
    return 0;
}
