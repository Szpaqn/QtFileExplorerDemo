#include "mainwindow.h"
#include <QComboBox>
#include <QListView>
#include <QFileSystemModel>
#include <QVBoxLayout>
#include <QString>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    this->InitializeView();
}

MainWindow::~MainWindow() {}

void MainWindow::InitializeView()
{
    this->resize(QSize(480,360));
    this->setWindowTitle("Main Window for this test");

    auto comboButton = new QComboBox(this);
    comboButton->addItem("one");
    comboButton->addItem("two");
    comboButton->addItem("three");

    auto fileModel = new QFileSystemModel();
    fileModel->setRootPath(QDir::currentPath());

    auto listView = new QListView(this);
    listView->setModel(fileModel);
    listView->setRootIndex(fileModel->index(QString(QDir::currentPath() + QString("/../.."))));

    auto boxLayout = new QVBoxLayout();
    boxLayout->addWidget(comboButton,1);
    boxLayout->addWidget(listView,1);

    auto mainWidget = new QWidget(this);

    mainWidget->setLayout(boxLayout);

    this->setCentralWidget(mainWidget);
}
