#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    connect(ui->btnVehicles, &QPushButton::clicked,
            this, &MainWindow::showVehiclesPage);
}


void MainWindow::showVehiclesPage()
{
    ui->label_2->setText("Vehicles");
}

MainWindow::~MainWindow()
{
    delete ui;
}

