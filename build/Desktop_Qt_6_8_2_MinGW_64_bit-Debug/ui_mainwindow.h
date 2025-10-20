/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.8.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtGui/QAction>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QDial>
#include <QtWidgets/QFrame>
#include <QtWidgets/QLCDNumber>
#include <QtWidgets/QLabel>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenu>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QProgressBar>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QAction *actionGuardar_estado;
    QAction *actionCargar_estado;
    QAction *actionGuardar_como;
    QWidget *centralwidget;
    QCheckBox *enableA;
    QProgressBar *Tanque;
    QProgressBar *tanque2;
    QProgressBar *tanque3;
    QDial *dial;
    QDial *dialOut;
    QLCDNumber *indicator;
    QCheckBox *enableB;
    QLCDNumber *indicator2;
    QLCDNumber *indicator3;
    QLCDNumber *indicator4;
    QDial *dialOut_2;
    QDial *dialOut_3;
    QFrame *line;
    QFrame *line_2;
    QFrame *line_3;
    QFrame *line_4;
    QFrame *line_5;
    QSpinBox *maxInSpinBox;
    QSpinBox *maxOutSpinBox;
    QSpinBox *maxOut2SpinBox;
    QSpinBox *maxOut3SpinBox;
    QSpinBox *capacidadCisternaSpinBox;
    QSpinBox *capacidadTanqueBSpinBox;
    QSpinBox *capacidadTanqueASpinBox;
    QLabel *label;
    QLabel *label_2;
    QLabel *label_3;
    QLabel *label_4;
    QLabel *label_5;
    QLabel *label_6;
    QLabel *label_7;
    QFrame *line_6;
    QFrame *line_7;
    QMenuBar *menubar;
    QMenu *menuSave;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(800, 600);
        MainWindow->setAnimated(true);
        actionGuardar_estado = new QAction(MainWindow);
        actionGuardar_estado->setObjectName("actionGuardar_estado");
        actionCargar_estado = new QAction(MainWindow);
        actionCargar_estado->setObjectName("actionCargar_estado");
        actionGuardar_como = new QAction(MainWindow);
        actionGuardar_como->setObjectName("actionGuardar_como");
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        enableA = new QCheckBox(centralwidget);
        enableA->setObjectName("enableA");
        enableA->setGeometry(QRect(550, 270, 91, 24));
        Tanque = new QProgressBar(centralwidget);
        Tanque->setObjectName("Tanque");
        Tanque->setGeometry(QRect(180, 370, 118, 91));
        Tanque->setMaximum(10000);
        Tanque->setValue(24);
        Tanque->setOrientation(Qt::Orientation::Vertical);
        tanque2 = new QProgressBar(centralwidget);
        tanque2->setObjectName("tanque2");
        tanque2->setGeometry(QRect(550, 110, 91, 91));
        tanque2->setMaximum(10000);
        tanque2->setValue(24);
        tanque2->setTextVisible(true);
        tanque2->setOrientation(Qt::Orientation::Vertical);
        tanque3 = new QProgressBar(centralwidget);
        tanque3->setObjectName("tanque3");
        tanque3->setGeometry(QRect(550, 320, 91, 81));
        tanque3->setMaximum(10000);
        tanque3->setValue(24);
        tanque3->setOrientation(Qt::Orientation::Vertical);
        dial = new QDial(centralwidget);
        dial->setObjectName("dial");
        dial->setGeometry(QRect(50, 400, 50, 64));
        dial->setAutoFillBackground(true);
        dial->setMaximum(1000);
        dialOut = new QDial(centralwidget);
        dialOut->setObjectName("dialOut");
        dialOut->setGeometry(QRect(330, 360, 50, 71));
        dialOut->setMaximum(1000);
        indicator = new QLCDNumber(centralwidget);
        indicator->setObjectName("indicator");
        indicator->setGeometry(QRect(110, 400, 64, 23));
        enableB = new QCheckBox(centralwidget);
        enableB->setObjectName("enableB");
        enableB->setGeometry(QRect(550, 470, 91, 24));
        indicator2 = new QLCDNumber(centralwidget);
        indicator2->setObjectName("indicator2");
        indicator2->setGeometry(QRect(393, 400, 81, 23));
        indicator3 = new QLCDNumber(centralwidget);
        indicator3->setObjectName("indicator3");
        indicator3->setGeometry(QRect(700, 120, 64, 23));
        indicator4 = new QLCDNumber(centralwidget);
        indicator4->setObjectName("indicator4");
        indicator4->setGeometry(QRect(700, 320, 64, 23));
        dialOut_2 = new QDial(centralwidget);
        dialOut_2->setObjectName("dialOut_2");
        dialOut_2->setGeometry(QRect(650, 130, 50, 64));
        dialOut_2->setMaximum(1000);
        dialOut_3 = new QDial(centralwidget);
        dialOut_3->setObjectName("dialOut_3");
        dialOut_3->setGeometry(QRect(650, 330, 50, 64));
        dialOut_3->setMaximum(1000);
        line = new QFrame(centralwidget);
        line->setObjectName("line");
        line->setGeometry(QRect(300, 440, 201, 20));
        line->setFrameShadow(QFrame::Shadow::Plain);
        line->setLineWidth(3);
        line->setFrameShape(QFrame::Shape::HLine);
        line_2 = new QFrame(centralwidget);
        line_2->setObjectName("line_2");
        line_2->setGeometry(QRect(490, 120, 20, 331));
        line_2->setFrameShadow(QFrame::Shadow::Plain);
        line_2->setLineWidth(3);
        line_2->setFrameShape(QFrame::Shape::VLine);
        line_3 = new QFrame(centralwidget);
        line_3->setObjectName("line_3");
        line_3->setGeometry(QRect(80, 370, 101, 20));
        line_3->setFrameShadow(QFrame::Shadow::Plain);
        line_3->setLineWidth(3);
        line_3->setFrameShape(QFrame::Shape::HLine);
        line_4 = new QFrame(centralwidget);
        line_4->setObjectName("line_4");
        line_4->setGeometry(QRect(500, 320, 51, 20));
        line_4->setFrameShadow(QFrame::Shadow::Plain);
        line_4->setLineWidth(3);
        line_4->setFrameShape(QFrame::Shape::HLine);
        line_5 = new QFrame(centralwidget);
        line_5->setObjectName("line_5");
        line_5->setGeometry(QRect(500, 110, 51, 20));
        line_5->setFrameShadow(QFrame::Shadow::Plain);
        line_5->setLineWidth(3);
        line_5->setFrameShape(QFrame::Shape::HLine);
        maxInSpinBox = new QSpinBox(centralwidget);
        maxInSpinBox->setObjectName("maxInSpinBox");
        maxInSpinBox->setGeometry(QRect(50, 350, 91, 29));
        maxInSpinBox->setMaximum(10000);
        maxOutSpinBox = new QSpinBox(centralwidget);
        maxOutSpinBox->setObjectName("maxOutSpinBox");
        maxOutSpinBox->setGeometry(QRect(390, 370, 91, 29));
        maxOutSpinBox->setMaximum(10000);
        maxOut2SpinBox = new QSpinBox(centralwidget);
        maxOut2SpinBox->setObjectName("maxOut2SpinBox");
        maxOut2SpinBox->setGeometry(QRect(690, 90, 81, 29));
        maxOut2SpinBox->setMaximum(10000);
        maxOut3SpinBox = new QSpinBox(centralwidget);
        maxOut3SpinBox->setObjectName("maxOut3SpinBox");
        maxOut3SpinBox->setGeometry(QRect(690, 290, 81, 29));
        maxOut3SpinBox->setMaximum(10000);
        capacidadCisternaSpinBox = new QSpinBox(centralwidget);
        capacidadCisternaSpinBox->setObjectName("capacidadCisternaSpinBox");
        capacidadCisternaSpinBox->setGeometry(QRect(193, 330, 91, 29));
        capacidadCisternaSpinBox->setMaximum(999999999);
        capacidadTanqueBSpinBox = new QSpinBox(centralwidget);
        capacidadTanqueBSpinBox->setObjectName("capacidadTanqueBSpinBox");
        capacidadTanqueBSpinBox->setGeometry(QRect(550, 430, 81, 29));
        capacidadTanqueBSpinBox->setMaximum(999999999);
        capacidadTanqueASpinBox = new QSpinBox(centralwidget);
        capacidadTanqueASpinBox->setObjectName("capacidadTanqueASpinBox");
        capacidadTanqueASpinBox->setGeometry(QRect(550, 230, 81, 29));
        capacidadTanqueASpinBox->setMaximum(999999999);
        label = new QLabel(centralwidget);
        label->setObjectName("label");
        label->setGeometry(QRect(190, 300, 101, 20));
        label_2 = new QLabel(centralwidget);
        label_2->setObjectName("label_2");
        label_2->setGeometry(QRect(50, 320, 91, 20));
        label_3 = new QLabel(centralwidget);
        label_3->setObjectName("label_3");
        label_3->setGeometry(QRect(390, 340, 81, 20));
        label_4 = new QLabel(centralwidget);
        label_4->setObjectName("label_4");
        label_4->setGeometry(QRect(692, 260, 81, 20));
        label_5 = new QLabel(centralwidget);
        label_5->setObjectName("label_5");
        label_5->setGeometry(QRect(692, 60, 81, 20));
        label_6 = new QLabel(centralwidget);
        label_6->setObjectName("label_6");
        label_6->setGeometry(QRect(550, 210, 101, 20));
        label_7 = new QLabel(centralwidget);
        label_7->setObjectName("label_7");
        label_7->setGeometry(QRect(550, 410, 91, 20));
        line_6 = new QFrame(centralwidget);
        line_6->setObjectName("line_6");
        line_6->setGeometry(QRect(640, 390, 151, 20));
        line_6->setFrameShadow(QFrame::Shadow::Plain);
        line_6->setLineWidth(3);
        line_6->setFrameShape(QFrame::Shape::HLine);
        line_7 = new QFrame(centralwidget);
        line_7->setObjectName("line_7");
        line_7->setGeometry(QRect(640, 190, 151, 20));
        line_7->setFrameShadow(QFrame::Shadow::Plain);
        line_7->setLineWidth(3);
        line_7->setFrameShape(QFrame::Shape::HLine);
        MainWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(MainWindow);
        menubar->setObjectName("menubar");
        menubar->setGeometry(QRect(0, 0, 800, 25));
        menuSave = new QMenu(menubar);
        menuSave->setObjectName("menuSave");
        MainWindow->setMenuBar(menubar);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName("statusbar");
        MainWindow->setStatusBar(statusbar);

        menubar->addAction(menuSave->menuAction());
        menuSave->addAction(actionGuardar_estado);
        menuSave->addAction(actionCargar_estado);
        menuSave->addAction(actionGuardar_como);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "MainWindow", nullptr));
        actionGuardar_estado->setText(QCoreApplication::translate("MainWindow", "Guardar estado", nullptr));
#if QT_CONFIG(shortcut)
        actionGuardar_estado->setShortcut(QCoreApplication::translate("MainWindow", "Ctrl+S", nullptr));
#endif // QT_CONFIG(shortcut)
        actionCargar_estado->setText(QCoreApplication::translate("MainWindow", "Cargar estado", nullptr));
#if QT_CONFIG(shortcut)
        actionCargar_estado->setShortcut(QCoreApplication::translate("MainWindow", "Ctrl+Shift+S", nullptr));
#endif // QT_CONFIG(shortcut)
        actionGuardar_como->setText(QCoreApplication::translate("MainWindow", "Guardar como", nullptr));
#if QT_CONFIG(shortcut)
        actionGuardar_como->setShortcut(QCoreApplication::translate("MainWindow", "Ctrl+O", nullptr));
#endif // QT_CONFIG(shortcut)
        enableA->setText(QCoreApplication::translate("MainWindow", "No llenar", nullptr));
        enableB->setText(QCoreApplication::translate("MainWindow", "No llenar", nullptr));
        label->setText(QCoreApplication::translate("MainWindow", " Capacidad [L]", nullptr));
        label_2->setText(QCoreApplication::translate("MainWindow", " Q Max [L/hr]", nullptr));
        label_3->setText(QCoreApplication::translate("MainWindow", "Q Max [L/hr]", nullptr));
        label_4->setText(QCoreApplication::translate("MainWindow", "Q Max [L/hr]", nullptr));
        label_5->setText(QCoreApplication::translate("MainWindow", "Q Max [L/hr]", nullptr));
        label_6->setText(QCoreApplication::translate("MainWindow", "Capacidad [L]", nullptr));
        label_7->setText(QCoreApplication::translate("MainWindow", "Capacidad [L]", nullptr));
        menuSave->setTitle(QCoreApplication::translate("MainWindow", "Archivo", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
