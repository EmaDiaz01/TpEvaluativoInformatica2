#pragma once
#include <QMainWindow>
#include <QTimer>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

public slots:
    void updateQinIndicator(int value);
    void updateOutIndicator(int value);
    void updateOutAIndicator(int value);
    void updateOutBIndicator(int value);
    void updateTankLevel();

private:
    Ui::MainWindow *ui;
    QTimer timer;
    QString rutaGuardada = "";




private slots:
    void guardarEstado();
    void guardarEstadoComo();
    void cargarEstado();
};


