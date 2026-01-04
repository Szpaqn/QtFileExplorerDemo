#include "mainwindow.h"
#include <QComboBox>
#include <QListView>
#include <QLabel>
#include <QFileSystemModel>
#include <QVBoxLayout>
#include <QString>
#include <QDesktopServices>
#include <QUrl>
#include <QStorageInfo>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    this->InitializeView();

    connect(listView, &QListView::doubleClicked, this, &MainWindow::ListDoubleClicked);
    connect(comboButton, &QComboBox::currentIndexChanged, this, &MainWindow::DriveChanged);
    connect(listView, &QListView::doubleClicked, this, &MainWindow::UpdatePathLabel);
    connect(comboButton, &QComboBox::currentIndexChanged, this, &MainWindow::UpdatePathLabel);
}

MainWindow::~MainWindow() {}

void MainWindow::InitializeView()
{
    this->resize(QSize(480,360));
    this->setWindowTitle("Simple File Explorer");

    comboButton = new QComboBox(this);
    for(auto &drive : QStorageInfo::mountedVolumes())
    {
        if (drive.isValid() && drive.isReady()) {
            if (!drive.isReadOnly()) {
                qDebug() << "Added drive: " << drive.displayName() << " | " << drive.device();
                comboButton->addItem(drive.displayName(), drive.device());
            }
        }
    }

    QString currentPath(QDir::currentPath());

    fileModel = new QFileSystemModel();
    fileModel->setRootPath(currentPath);

    listView = new QListView(this);
    listView->setModel(fileModel);
    listView->setRootIndex(fileModel->index(currentPath));

    currentPathLabel = new QLabel(this);
    currentPathLabel->setText(currentPath);

    boxLayout = new QVBoxLayout();
    boxLayout->addWidget(comboButton,1);
    boxLayout->addWidget(currentPathLabel,1);
    boxLayout->addWidget(listView,1);

    mainWidget = new QWidget(this);

    mainWidget->setLayout(boxLayout);

    this->setCentralWidget(mainWidget);
}

void MainWindow::ListDoubleClicked()
{
    qDebug() << "double clicked";
    auto currentIndex = listView->currentIndex();
    if(fileModel->isDir(currentIndex))
    {
        listView->setRootIndex(currentIndex);
    }
    else
    {
        QDesktopServices::openUrl(QUrl::fromLocalFile(fileModel->filePath(currentIndex)));
    }

}

void MainWindow::DriveChanged()
{
    listView->setRootIndex(fileModel->index(comboButton->currentText()));
}

void MainWindow::UpdatePathLabel()
{
    currentPathLabel->setText(fileModel->filePath(listView->currentIndex()));
}
