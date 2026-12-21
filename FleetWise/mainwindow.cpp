
#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QStackedWidget>
#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QLineEdit>
#include <QTableWidget>
#include <QHeaderView>
#include <QAbstractItemView>
#include <QInputDialog>
#include <QMessageBox>
#include <QLayout>
#include <QLayoutItem>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , pageStack(nullptr)
{
    ui->setupUi(this);

    // Get the existing content layout
    QLayout *contentLayout = ui->contentArea->layout();

    // Remove existing layout items without deleting Dashboard widgets
    while (QLayoutItem *item = contentLayout->takeAt(0)) {
        if (item->widget()) {
            item->widget()->setParent(nullptr);
        }
        delete item;
    }

    // Create the stacked page container
    pageStack = new QStackedWidget(ui->contentArea);

    // ---------------- DASHBOARD PAGE ----------------

    QWidget *dashboardPage = new QWidget;
    QVBoxLayout *dashboardLayout = new QVBoxLayout(dashboardPage);

    dashboardLayout->addWidget(ui->label_2);
    dashboardLayout->addWidget(ui->dashboardCardsContainer);
    dashboardLayout->addStretch();

    pageStack->addWidget(dashboardPage);

    // ---------------- VEHICLES PAGE ----------------

    QWidget *vehiclesPage = new QWidget;
    QVBoxLayout *vehiclesLayout = new QVBoxLayout(vehiclesPage);

    QLabel *vehiclesTitle = new QLabel("Vehicles");
    vehiclesTitle->setStyleSheet(
        "font-size: 28px;"
        "font-weight: bold;"
        "color: #1E293B;"
        );

    vehiclesLayout->addWidget(vehiclesTitle);

    // Search field and Add button
    QHBoxLayout *toolbarLayout = new QHBoxLayout;

    QLineEdit *searchInput = new QLineEdit;
    searchInput->setPlaceholderText("Search by ID, brand, model or registration...");

    QPushButton *addButton = new QPushButton("Add Vehicle");

    addButton->setStyleSheet(
        "background-color: #2563EB;"
        "color: white;"
        "padding: 10px 18px;"
        "border-radius: 6px;"
        );

    toolbarLayout->addWidget(searchInput);
    toolbarLayout->addWidget(addButton);

    vehiclesLayout->addLayout(toolbarLayout);

    // Vehicles table
    QTableWidget *vehicleTable = new QTableWidget(0, 5);

    vehicleTable->setHorizontalHeaderLabels({
        "Vehicle ID",
        "Brand",
        "Model",
        "Registration",
        "Availability"
    });

    vehicleTable->horizontalHeader()->setSectionResizeMode(
        QHeaderView::Stretch
        );

    vehicleTable->setSelectionBehavior(
        QAbstractItemView::SelectRows
        );

    vehicleTable->setSelectionMode(
        QAbstractItemView::SingleSelection
        );

    vehicleTable->setEditTriggers(
        QAbstractItemView::NoEditTriggers
        );

    vehiclesLayout->addWidget(vehicleTable);

    // Edit and Delete buttons
    QHBoxLayout *actionLayout = new QHBoxLayout;

    QPushButton *editButton = new QPushButton("Edit Selected");
    QPushButton *deleteButton = new QPushButton("Delete Selected");

    actionLayout->addWidget(editButton);
    actionLayout->addWidget(deleteButton);
    actionLayout->addStretch();

    vehiclesLayout->addLayout(actionLayout);

    pageStack->addWidget(vehiclesPage);

    // Put the page container into the existing content area
    contentLayout->addWidget(pageStack);

    // ---------------- SEARCH FUNCTIONALITY ----------------

    connect(searchInput, &QLineEdit::textChanged,
            this, [vehicleTable](const QString &searchText)
            {
                for (int row = 0; row < vehicleTable->rowCount(); ++row) {
                    bool matches = false;

                    for (int column = 0; column < vehicleTable->columnCount(); ++column) {
                        QTableWidgetItem *item = vehicleTable->item(row, column);

                        if (item && item->text().contains(
                                searchText, Qt::CaseInsensitive)) {
                            matches = true;
                        }
                    }

                    vehicleTable->setRowHidden(row, !matches);
                }
            });

    // ---------------- ADD VEHICLE FUNCTIONALITY ----------------

    connect(addButton, &QPushButton::clicked, this,
            [this, vehicleTable]()
            {
                QStringList values;
                QStringList prompts = {
                    "Vehicle ID",
                    "Brand",
                    "Model",
                    "Registration"
                };

                for (const QString &prompt : prompts) {
                    bool ok;

                    QString value = QInputDialog::getText(
                        this, "Add Vehicle", prompt,
                        QLineEdit::Normal, "", &ok
                        );

                    if (!ok)
                        return;

                    if (value.trimmed().isEmpty()) {
                        QMessageBox::warning(
                            this, "Missing information",
                            "Please complete all vehicle fields."
                            );
                        return;
                    }

                    values.append(value.trimmed());
                }

                bool ok;

                QString availability = QInputDialog::getItem(
                    this, "Add Vehicle", "Availability",
                    {"Available", "In Use", "Under Maintenance"},
                    0, false, &ok
                    );

                if (!ok)
                    return;

                values.append(availability);

                int row = vehicleTable->rowCount();
                vehicleTable->insertRow(row);

                for (int column = 0; column < values.size(); ++column) {
                    vehicleTable->setItem(
                        row, column,
                        new QTableWidgetItem(values[column])
                        );
                }
            });

    // ---------------- EDIT VEHICLE FUNCTIONALITY ----------------

    connect(editButton, &QPushButton::clicked, this,
            [this, vehicleTable]()
            {
                int row = vehicleTable->currentRow();

                if (row < 0) {
                    QMessageBox::information(
                        this, "Edit Vehicle",
                        "Please select a vehicle first."
                        );
                    return;
                }

                QStringList prompts = {
                    "Vehicle ID",
                    "Brand",
                    "Model",
                    "Registration"
                };

                for (int column = 0; column < 4; ++column) {
                    bool ok;

                    QString current = vehicleTable->item(row, column)->text();

                    QString value = QInputDialog::getText(
                        this, "Edit Vehicle", prompts[column],
                        QLineEdit::Normal, current, &ok
                        );

                    if (!ok)
                        return;

                    if (value.trimmed().isEmpty()) {
                        QMessageBox::warning(
                            this, "Missing information",
                            "Please complete all vehicle fields."
                            );
                        return;
                    }

                    vehicleTable->item(row, column)->setText(value.trimmed());
                }

                bool ok;

                QString availability = QInputDialog::getItem(
                    this, "Edit Vehicle", "Availability",
                    {"Available", "In Use", "Under Maintenance"},
                    0, false, &ok
                    );

                if (ok)
                    vehicleTable->item(row, 4)->setText(availability);
            });

    // ---------------- DELETE VEHICLE FUNCTIONALITY ----------------

    connect(deleteButton, &QPushButton::clicked, this,
            [this, vehicleTable]()
            {
                int row = vehicleTable->currentRow();

                if (row < 0) {
                    QMessageBox::information(
                        this, "Delete Vehicle",
                        "Please select a vehicle first."
                        );
                    return;
                }

                QMessageBox::StandardButton answer =
                    QMessageBox::question(
                        this, "Delete Vehicle",
                        "Are you sure you want to delete this vehicle?"
                        );

                if (answer == QMessageBox::Yes)
                    vehicleTable->removeRow(row);
            });

    // ---------------- SIDEBAR NAVIGATION ----------------

    connect(ui->btnDashboard, &QPushButton::clicked,
            this, &MainWindow::showDashboardPage);

    connect(ui->btnVehicles, &QPushButton::clicked,
            this, &MainWindow::showVehiclesPage);
}

void MainWindow::showDashboardPage()
{
    pageStack->setCurrentIndex(0);
}

void MainWindow::showVehiclesPage()
{
    pageStack->setCurrentIndex(1);
}

MainWindow::~MainWindow()
{
    delete ui;
}
