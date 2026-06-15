QT       += core gui charts

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    CommonSetForm.cpp \
    datasetform.cpp \
    filecopysetdlg.cpp \
    linechart.cpp \
    main.cpp \
    maindlg.cpp \
    mlsdprocesser.cpp \
    nameselectdlg.cpp \
    projectform.cpp \
    renamedlg.cpp \
    setlabelname.cpp \
    setnamedialog.cpp \
    showprocessform.cpp \
    systemform.cpp \
    traindataOCRCTPNform.cpp \
    traindataOCRDetcform.cpp \
    traindataOCRform.cpp \
    traindataform.cpp \
    valsetform.cpp \
    ytchartview.cpp \
    ytyolodefine.cpp\
    traindataMlsdform.cpp\
    Sam2LabelForm.cpp\
    sam2assist/Sam2LabelCanvasCompat.cpp\

HEADERS += \
    CommonSetForm.h \
    datasetform.h \
    filecopysetdlg.h \
    linechart.h \
    maindlg.h \
    mlsdprocesser.h \
    nameselectdlg.h \
    projectform.h \
    renamedlg.h \
    setlabelname.h \
    setnamedialog.h \
    showprocessform.h \
    singleinstance.h \
    systemform.h \
    traindataOCRCTPNform.h \
    traindataOCRDetcform.h \
    traindataOCRform.h \
    traindataform.h \
    valsetform.h \
    version.h \
    ytchartview.h \
    ytyolodefine.h\
    traindataMlsdform.h\
    Sam2LabelForm.h\
    sam2assist/Sam2LabelCanvasCompat.h\

FORMS += \
    CommonSetForm.ui \
    datasetform.ui \
    filecopysetdlg.ui \
    maindlg.ui \
    nameselectdlg.ui \
    projectform.ui \
    renamedlg.ui \
    setlabelname.ui \
    setnamedialog.ui \
    showprocessform.ui \
    systemform.ui \
    traindataOCRCTPNform.ui \
    traindataOCRDetcform.ui \
    traindataOCRform.ui \
    traindataform.ui \
    valsetform.ui\
    traindataMlsdform.ui\
    Sam2LabelForm.ui\

# Default rules for deployment.

win32{LIBS += -luser32}
# Default rules for deployment.
include(../../BaseLib.pri)
#DESTDIR=$${DESTPATH}
DESTDIR = ../../BINX64_YoloTraingrayV2


INCLUDEPATH +=\
             sam2assist\
             ../../BaseLibX64/SamAiLib/baselib/include\
             ../../BaseLibX64/SamAiLib/sam2/include\
#             $$(TENSORRT_PATH)/include\
#             $$(CUDA_PATH)/include
#            ../../YTBuildLib/YtInterFaceLib/include\
#             ../../YTBuildLib/YtInspectLib/include\
#            ../../YTBuildLib/YtBaseProLib/include\
#            ../../YTBuildLib/TaskPro/include\
#            ../../YTBuildLib/YtDriveLib/include\
#            ../../PublicClass\
#            ../../PublicWidClass \
#            ../../PublicClass/YtCustomControl\
#            $$PWD/../../YTBuildLib/SECSLib/include\
#            $$PWD/../../BaseLib$${BUILDPATH}/YtSecPro\include\
#            $$PWD/../../BaseLib$${BUILDPATH}/yml\include\
#            $$PWD/../../BaseLib$${BUILDPATH}/yml\include\yaml-cpp\

LIBS+=\
     $$PWD/../../BaseLibX64/SamAiLib/baselib/lib/SamBaseLib.lib\
    $$PWD/../../BaseLibX64/SamAiLib/sam2/lib/TrtSam2Lib.lib\
#    ../../YTBuildLib/YtBaseProLib/lib$${BUILDPATH}/YtFrameLessWidgetLib.lib\
#    ../../YTBuildLib/YtBaseProLib/lib$${BUILDPATH}/YtLogProLib.lib\
#    ../../YTBuildLib/YtBaseProLib/lib$${BUILDPATH}/YtParVarXLib.lib\
#    ../../YTBuildLib/YtBaseProLib/lib$${BUILDPATH}/ytroishowdispplugin.lib\
#    G:/YT/ytprojectv2alln/BINX64/YtLabelRoiShowplugin.lib\
##    ../../YTBuildLib/YtBaseProLib/lib$${BUILDPATH}/YtLabelRoiShowplugin.lib\
#    ../../YTBuildLib/YtBaseProLib/lib$${BUILDPATH}/YtVisionDefine.lib\
#    ../../YTBuildLib/YtInterFaceLib/lib$${BUILDPATH}/ytdraglistproplugin.lib\
#    ../../YTBuildLib/YtInterFaceLib/lib$${BUILDPATH}/ytvaruishowplugin.lib\
#    ../../YTBuildLib/YtInterFaceLib/lib$${BUILDPATH}/ytwidmangeproplugin.lib\
#    ../../YTBuildLib/TaskPro/lib$${BUILDPATH}/YtThreadToolPro.lib\
#    ../../YTBuildLib/YtDriveLib/lib$${BUILDPATH}/YtPlcDo.lib\
#    ../../YTBuildLib/YtDriveLib/lib$${BUILDPATH}/YtCameraDo.lib\
#    ../../YTBuildLib/YtInterFaceLib/lib$${BUILDPATH}/YtGlobSetProLib.lib\
#    $$PWD/../../YTBuildLib/SECSLib/lib$${BUILDPATH}/SECSProLib.lib\
#    $$PWD/../../YTBuildLib/YtBaseProLib/lib$${BUILDPATH}/YtHAlgoLib.lib\
#    $$PWD/../../BaseLib$${BUILDPATH}/YtSecPro/lib/YtSecPro.lib\
#    ../../YTBuildLib/YtInspectLib/lib$${BUILDPATH}/YtGSIInsePectDoPro.lib\
#     $$PWD/../../BaseLib$${BUILDPATH}/yml/lib/yaml-cpp.lib\
#    -L$$(TENSORRT_PATH)/lib -lnvinfer_10 -lnvinfer_plugin_10 -lnvonnxparser_10\
#    -L$$(CUDA_PATH)/lib/x64 -lcudart\



INCLUDEPATH+=../../YTBuildLib/YtInterFaceLib/include\
             ../../YTBuildLib/YtInspectLib/include\
            ../../YTBuildLib/YtBaseProLib/include\
            ../../YTBuildLib/TaskPro/include\
            ../../YTBuildLib/YtDriveLib/include\
            ../../PublicClass\
            ../../PublicWidClass \
            ../../PublicClass/YtCustomControl\
            $$PWD/../../YTBuildLib\SECSLib\include\
            $$PWD/../../BaseLib$${BUILDPATH}/YtSecPro\include\
            $$PWD/../../BaseLib$${BUILDPATH}/yml\include\
            $$PWD/../../BaseLib$${BUILDPATH}/yml\include\yaml-cpp



LIBS+=\
    ../../YTBuildLib/YtBaseProLib/lib$${BUILDPATH}/YtFrameLessWidgetLib.lib\
    ../../YTBuildLib/YtBaseProLib/lib$${BUILDPATH}/YtLogProLib.lib\
    ../../YTBuildLib/YtBaseProLib/lib$${BUILDPATH}/YtParVarXLib.lib\
    ../../YTBuildLib/YtBaseProLib/lib$${BUILDPATH}/ytroishowdispplugin.lib\
    ../../YTBuildLib/YtBaseProLib/lib$${BUILDPATH}/YtLabelRoiShowplugin.lib\
    ../../YTBuildLib/YtBaseProLib/lib$${BUILDPATH}/YtVisionDefine.lib\
    ../../YTBuildLib/YtInterFaceLib/lib$${BUILDPATH}/ytdraglistproplugin.lib\
    ../../YTBuildLib/YtInterFaceLib/lib$${BUILDPATH}/ytvaruishowplugin.lib\
    ../../YTBuildLib/YtInterFaceLib/lib$${BUILDPATH}/ytwidmangeproplugin.lib\
    ../../YTBuildLib/TaskPro/lib$${BUILDPATH}/YtThreadToolPro.lib\
    ../../YTBuildLib/YtDriveLib/lib$${BUILDPATH}/YtPlcDo.lib\
    ../../YTBuildLib/YtDriveLib/lib$${BUILDPATH}/YtCameraDo.lib\
    ../../YTBuildLib/YtInterFaceLib/lib$${BUILDPATH}/YtGlobSetProLib.lib\
    $$PWD/../../YTBuildLib\SECSLib\lib$${BUILDPATH}\SECSProLib.lib\
    $$PWD/../../YTBuildLib/YtBaseProLib/lib$${BUILDPATH}/YtHAlgoLib.lib\
    $$PWD/../../BaseLib$${BUILDPATH}/YtSecPro\lib\YtSecPro.lib\
    ../../YTBuildLib/YtInspectLib/lib$${BUILDPATH}/YtGSIInsePectDoPro.lib\
     $$PWD/../../BaseLib$${BUILDPATH}/yml\lib\yaml-cpp.lib\


RC_FILE  = SoftDfine.rc

RESOURCES += \
    YtSRes.qrc
CONFIG += resources_big
