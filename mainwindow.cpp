#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QDebug>
#include <QStyleFactory>
#include <QFile>
#include <QDataStream>
#include <QFileDialog>
#include <QSettings>
#include <QMessageBox>
#include <QShowEvent>


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    //para rutas de guardar,etc


    QTimer::singleShot(100, this, [this]() {
        QMessageBox::information(this, "Aviso importante",
                                 "Antes de ingresar caudales, asegúrese de definir la capacidad de cada tanque.");
    });


    QSettings settings("MiSimulador", "Estado");
    QString rutaConfigurada = settings.value("ultimaRuta", "").toString();

    if (!rutaConfigurada.isEmpty()) {
        rutaGuardada = rutaConfigurada; //si la ruta no existe
    } else {
        rutaGuardada = QCoreApplication::applicationDirPath() + "/estado.sim"; //si existe
    }


    ui->Tanque->setValue(0);
    ui->tanque2->setValue(0);
    ui->tanque3->setValue(0);


    // Evitar que los tanques arranquen con máximo 0 ,que los deforma visualmente
    ui->Tanque->setRange(0, qMax(1, ui->capacidadCisternaSpinBox->value()));
    ui->tanque2->setRange(0, qMax(1, ui->capacidadTanqueASpinBox->value()));
    ui->tanque3->setRange(0, qMax(1, ui->capacidadTanqueBSpinBox->value()));


    // Configuración visual de tanques
    ui->Tanque->setOrientation(Qt::Vertical);
    ui->Tanque->setFormat("%v L (%p%)");
    ui->tanque2->setOrientation(Qt::Vertical);
    ui->tanque2->setFormat("%v L (%p%)");
    ui->tanque3->setOrientation(Qt::Vertical);
    ui->tanque3->setFormat("%v L (%p%)");

    // Displays de indicadores
    ui->indicator->setDigitCount(4);
    ui->indicator2->setDigitCount(4);
    ui->indicator3->setDigitCount(4);
    ui->indicator4->setDigitCount(4);

    ui->indicator->setSegmentStyle(QLCDNumber::Flat);
    ui->indicator2->setSegmentStyle(QLCDNumber::Flat);
    ui->indicator3->setSegmentStyle(QLCDNumber::Flat);
    ui->indicator4->setSegmentStyle(QLCDNumber::Flat);

    QPalette verde;
    verde.setColor(QPalette::WindowText, Qt::green);
    ui->indicator->setPalette(verde);
    ui->indicator2->setPalette(verde);
    ui->indicator3->setPalette(verde);
    ui->indicator4->setPalette(verde);

    // Estilo visual de los tanques
    ui->Tanque->setStyleSheet(
        "QProgressBar {"
        " border: 2px solid #333;"
        " border-radius: 3px;"
        " background-color: #f0f0f0;"
        " text-align: center;"
        "}"
        "QProgressBar::chunk {"
        " background-color: #00BFFF;"
        " margin: 1px;"
        "}"
        );

    ui->tanque2->setStyleSheet(
        "QProgressBar {"
        " border: 2px solid #333;"
        " border-radius: 3px;"
        " background-color: #f0f0f0;"
        " text-align: center;"
        "}"
        "QProgressBar::chunk {"
        " background-color: #32CD32;"  // verde para tanque A
        " margin: 1px;"
        "}"
        );

    ui->tanque3->setStyleSheet(
        "QProgressBar {"
        " border: 2px solid #333;"
        " border-radius: 3px;"
        " background-color: #f0f0f0;"
        " text-align: center;"
        "}"
        "QProgressBar::chunk {"
        " background-color: #FFA500;"  // naranja para tanque B
        " margin: 1px;"
        "}"
        );








    QApplication::setStyle(QStyleFactory::create("Fusion"));

    //  Sincronizar los máximos de los tanques con las capacidades, pero evitando máximo=0
    connect(ui->capacidadCisternaSpinBox, QOverload<int>::of(&QSpinBox::valueChanged),
            this, [this](int value){ ui->Tanque->setMaximum(value > 0 ? value : 1); });

    connect(ui->capacidadTanqueASpinBox, QOverload<int>::of(&QSpinBox::valueChanged),
            this, [this](int value){ ui->tanque2->setMaximum(value > 0 ? value : 1); });

    connect(ui->capacidadTanqueBSpinBox, QOverload<int>::of(&QSpinBox::valueChanged),
            this, [this](int value){ ui->tanque3->setMaximum(value > 0 ? value : 1); });


    // Conexiones de señales y slots
    connect(ui->dial, SIGNAL(valueChanged(int)), this, SLOT(updateQinIndicator(int)));
   // connect(ui->dial, SIGNAL(valueChanged(int)), this, SLOT(updateTankLevel()));
    connect(ui->dialOut, SIGNAL(valueChanged(int)), this, SLOT(updateOutIndicator(int)));
    connect(ui->dialOut_2, SIGNAL(valueChanged(int)), this, SLOT(updateOutAIndicator(int)));
    connect(ui->dialOut_3, SIGNAL(valueChanged(int)), this, SLOT(updateOutBIndicator(int)));

    // Timer para actualizar cada segundo
    connect(&timer, SIGNAL(timeout()), this, SLOT(updateTankLevel()));
        timer.start(1000);


    connect(ui->actionGuardar_estado, &QAction::triggered, this, &MainWindow::guardarEstado);
    connect(ui->actionGuardar_como, &QAction::triggered, this, &MainWindow::guardarEstadoComo);
    connect(ui->actionCargar_estado, &QAction::triggered, this, &MainWindow::cargarEstado);

}

MainWindow::~MainWindow()
{
    delete ui;
}

// ---------------- FUNCIONES DE INDICADORES ----------------


void MainWindow::updateQinIndicator(int value) {
    ui->indicator->display(value);
}

void MainWindow::updateOutIndicator(int value) {
    ui->indicator2->display(value);
}

void MainWindow::updateOutAIndicator(int value) {
    ui->indicator3->display(value);
}

void MainWindow::updateOutBIndicator(int value) {
    ui->indicator4->display(value);
}

void MainWindow::guardarEstado() {

      QString ruta = QCoreApplication::applicationDirPath() + "/estado.sim";

    QFile file(ruta);
    if (file.open(QIODevice::WriteOnly)) {
        QDataStream out(&file);
        out << ui->Tanque->value()
            << ui->tanque2->value()
            << ui->tanque3->value()
            << ui->dial->value()
            << ui->dialOut->value()
            << ui->dialOut_2->value()
            << ui->dialOut_3->value()
            <<ui->maxInSpinBox->value()
            <<ui->maxOut2SpinBox->value()
            <<ui->maxOut3SpinBox->value()
            <<ui->maxOutSpinBox->value()
            << ui->capacidadCisternaSpinBox->value()
            << ui->capacidadTanqueASpinBox->value()
            << ui->capacidadTanqueBSpinBox->value()
            << ui->enableA->isChecked()
            << ui->enableB->isChecked();
        file.close();
    }
}

void MainWindow::guardarEstadoComo() {
    QString ruta = QFileDialog::getSaveFileName(this, "Guardar estado como", "", "Simulación (*.sim)");
    if (!ruta.isEmpty()) {
        rutaGuardada = ruta;

        QSettings settings("MiSimulador", "Estado");
        settings.setValue("ultimaRuta", rutaGuardada);

        guardarEstado();
    }
}



void MainWindow::cargarEstado() {
    QString ruta = QCoreApplication::applicationDirPath() + "/estado.sim";
    QFile file(ruta);
    if (!file.exists()) return;

    if (file.open(QIODevice::ReadOnly)) {
        QDataStream in(&file);
        int nivelPrincipal, nivelA, nivelB;
        int dialIn, dialOut, dialOut2, dialOut3;
        int capPrincipal, capA, capB;
        int maxIn, maxOut2, maxOut3, maxOut;
        bool bloqueadoA, bloqueadoB;

        in >> nivelPrincipal >> nivelA >> nivelB
            >> dialIn >> dialOut >> dialOut2 >> dialOut3
            >> maxIn >> maxOut2 >> maxOut3 >> maxOut
            >> capPrincipal >> capA >> capB
            >> bloqueadoA >> bloqueadoB;

        ui->capacidadCisternaSpinBox->setValue(capPrincipal);
        ui->capacidadTanqueASpinBox->setValue(capA);
        ui->capacidadTanqueBSpinBox->setValue(capB);

        ui->Tanque->setValue(nivelPrincipal);
        ui->tanque2->setValue(nivelA);
        ui->tanque3->setValue(nivelB);

        ui->dial->setValue(dialIn);
        ui->dialOut->setValue(dialOut);
        ui->dialOut_2->setValue(dialOut2);
        ui->dialOut_3->setValue(dialOut3);

        ui->maxInSpinBox->setValue(maxIn);
        ui->maxOut2SpinBox->setValue(maxOut2);
        ui->maxOut3SpinBox->setValue(maxOut3);
        ui->maxOutSpinBox->setValue(maxOut);

        ui->enableA->setChecked(bloqueadoA);
        ui->enableB->setChecked(bloqueadoB);

        rutaGuardada = ruta;
        file.close();
    }
}


// ---------------- FUNCION PRINCIPAL DE SIMULACION ----------------

void MainWindow::updateTankLevel()
{


    double maxCapacidad = ui->capacidadCisternaSpinBox->value();
    double maxTanqueA = ui->capacidadTanqueASpinBox->value();
    double maxTanqueB = ui->capacidadTanqueBSpinBox->value();




    double dt = 1.0;
    double caudalIn = ui->dial->value();
    double caudalOut = ui->dialOut->value();
    double caudalOutA=ui->dialOut_2->value();
    double caudalOutB=ui->dialOut_3->value();
    double maxIn = ui->maxInSpinBox->value();
    double maxOut = ui->maxOutSpinBox->value();
    double maxOut2 = ui->maxOut2SpinBox->value();
    double maxOut3 = ui->maxOut3SpinBox->value();

    // Limitar caudales según sus máximos y actualizar diales
    if (caudalIn > maxIn) {
        caudalIn = maxIn;
        ui->dial->setValue(maxIn);
    }
    if (caudalOut > maxOut) {
        caudalOut = maxOut;
        ui->dialOut->setValue(maxOut);
    }
    if (caudalOutA > maxOut2) {
        caudalOutA = maxOut2;
        ui->dialOut_2->setValue(maxOut2);
    }
    if (caudalOutB > maxOut3) {
        caudalOutB = maxOut3;
        ui->dialOut_3->setValue(maxOut3);
    }

    // Actualizar displays
    ui->indicator->display(caudalIn);
    ui->indicator2->display(caudalOut);
    ui->indicator3->display(caudalOutA);
    ui->indicator4->display(caudalOutB);


    double nivelPrincipal = ui->Tanque->value();
    double nivelA = ui->tanque2->value();
    double nivelB = ui->tanque3->value();

    // Regla: si el tanque principal está por debajo del 10%, se corta salida
    bool tanquePrincipal_bajo = (nivelPrincipal <= 0.1 * maxCapacidad);
    bool tanqueA_bajo = (nivelA<=0.1*maxTanqueA);
    bool tanqueB_bajo = (nivelB<=0.1*maxTanqueB);

    if (tanquePrincipal_bajo) {
        ui->indicator2->display(0);
        ui->dialOut->setValue(0);
        ui->maxOutSpinBox->setValue(0);
        ui->dialOut->setEnabled(false);
    } else {
        ui->dialOut->setEnabled(true);
    }

    if (tanqueA_bajo) {
        ui->indicator3->display(0);
        ui->dialOut_2->setValue(0);
        ui->maxOut2SpinBox->setValue(0);
        ui->dialOut_2->setEnabled(false);
    } else {
        ui->dialOut_2->setEnabled(true);
    }

    if (tanqueB_bajo) {
        ui->indicator4->display(0);
        ui->dialOut_3->setValue(0);
        ui->maxOut3SpinBox->setValue(0);
        ui->dialOut_3->setEnabled(false);
    } else {
        ui->dialOut_3->setEnabled(true);
    }


    double factorSimulacion = 100;
    nivelPrincipal += (caudalIn / 3600.0) * dt*10 * factorSimulacion;

    // No sobrepasar capacidad
    if (nivelPrincipal >= maxCapacidad) {
        nivelPrincipal = maxCapacidad;
        ui->dial->setValue(0);
        caudalIn = 0;
        ui->indicator->display(0);
        ui->maxInSpinBox->setValue(0);
        ui->dial->setEnabled(false);
    }else{
          ui->dial->setEnabled(true);
    }

    bool puedeSalir = (nivelPrincipal >= 0.1 * maxCapacidad);
    if (puedeSalir && caudalOut > 0) {
        bool tanqueA_lleno = (ui->tanque2->value() >= maxTanqueA);
        bool tanqueB_lleno = (ui->tanque3->value() >= maxTanqueB);
        bool aBloqueado = ui->enableA->isChecked();
        bool bBloqueado = ui->enableB->isChecked();

        bool tanqueA_puedeRecibir = !aBloqueado && !tanqueA_lleno;
        bool tanqueB_puedeRecibir = !bBloqueado && !tanqueB_lleno;

        double flujoA = 0.0;
        double flujoB = 0.0;

        bool salidaBloqueada =
            (tanqueA_lleno && tanqueB_lleno) ||
            (aBloqueado && tanqueB_lleno) ||
            (bBloqueado && tanqueA_lleno) ||
            (aBloqueado && bBloqueado);

        if (salidaBloqueada) {
            caudalOut = 0;
            ui->dialOut->setValue(0);
            ui->indicator2->display(0);
            ui->maxOutSpinBox->setValue(0);
        }

        if (tanqueA_puedeRecibir && tanqueB_puedeRecibir) {
            flujoA = caudalOut / 2.0;
            flujoB = caudalOut / 2.0;
        } else if (tanqueA_puedeRecibir) {
            flujoA = caudalOut;
            flujoB = 0.0;
        } else if (tanqueB_puedeRecibir) {
            flujoA = 0.0;
            flujoB = caudalOut;
        }

        double consumoTotal = 0.0;
        if (tanqueA_puedeRecibir) consumoTotal += flujoA;
        if (tanqueB_puedeRecibir) consumoTotal += flujoB;

        double egresoPrincipal = (consumoTotal / 3600.0) *10* dt * factorSimulacion;
        double limitePrincipal = 0.1 * maxCapacidad;

        if (nivelPrincipal - egresoPrincipal >= limitePrincipal) {
            nivelPrincipal =nivelPrincipal- egresoPrincipal;
            ui->indicator2->display(caudalOut);
        } else {
            nivelPrincipal = limitePrincipal;
            ui->dialOut->setValue(0);
            ui->indicator2->display(0);
        }

        if (tanqueA_puedeRecibir)
            nivelA += (flujoA / 3600.0) * dt *10* factorSimulacion;
        if (tanqueB_puedeRecibir)
            nivelB += (flujoB / 3600.0) * dt*10  * factorSimulacion;

        //if (nivelA >= maxTanqueA) nivelA = maxTanqueA;
        //if (nivelB >= maxTanqueB) nivelB = maxTanqueB;

        //ui->tanque2->setValue(nivelA);
        //ui->tanque3->setValue(nivelB);

        if (nivelA >= maxTanqueA) {
            nivelA = maxTanqueA;
            ui->dialOut_2->setValue(0);        // apaga dial de salida A
            ui->indicator3->display(0);        // apaga display A
           // ui->maxOut2SpinBox->setValue(0);   //  pone SpinBox A en 0
        }

        if (nivelB >= maxTanqueB) {
            nivelB = maxTanqueB;
            ui->dialOut_3->setValue(0);        //  apaga dial de salida B
            ui->indicator4->display(0);        //  apaga display B
           // ui->maxOut3SpinBox->setValue(0);   //  pone SpinBox B en 0
        }

        ui->tanque2->setValue(nivelA);
        ui->tanque3->setValue(nivelB);


    }

    // -------- Egreso desde Tanque A --------
    nivelA = ui->tanque2->value();
    double caudalOut2 = ui->dialOut_2->value();
    double egresoA = (caudalOut2 / 3600.0) * dt* 10 * factorSimulacion;
    double limiteA = 0.1 * maxTanqueA;

    if (nivelA > limiteA && caudalOut2 > 0) {
        if (nivelA - egresoA >= limiteA) {
            nivelA -= egresoA;
            ui->tanque2->setValue(nivelA);
            ui->indicator3->display(caudalOut2);
        } else {
            nivelA = limiteA;
            ui->dialOut_2->setValue(0);
            ui->indicator3->display(0);
           ui->maxOut2SpinBox->setValue(0);
        }
    }






    // -------- Egreso desde Tanque B --------
    nivelB = ui->tanque3->value();
    double caudalOut3 = ui->dialOut_3->value();
    double egresoB = (caudalOut3 / 3600.0) * dt *10 * factorSimulacion;
    double limiteB = 0.1 * maxTanqueB;

    if (nivelB > limiteB && caudalOut3 > 0) {
        if (nivelB - egresoB >= limiteB) {
            nivelB -= egresoB;
            ui->tanque3->setValue(nivelB);
            ui->indicator4->display(caudalOut3);
        } else {
            nivelB = limiteB;
            ui->dialOut_3->setValue(0);
            ui->indicator4->display(0);
            ui->maxOut3SpinBox->setValue(0);
        }
    }












    // Habilitación según nivel
    ui->dialOut->setEnabled(nivelPrincipal > 0.1 * maxCapacidad);
    ui->dialOut_2->setEnabled(nivelA > 0.1 * maxTanqueA);
    ui->dialOut_3->setEnabled(nivelB > 0.1 * maxTanqueB);

    ui->Tanque->setValue(nivelPrincipal);

    qDebug() << "Tanque Principal:" << nivelPrincipal
             << "Caudal In:" << caudalIn
             << "Caudal Out:" << caudalOut
             << "enableA:" << ui->enableA->isChecked()
             << "enableB:" << ui->enableB->isChecked();
}

