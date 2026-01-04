#include "mainwindow.h"
#include <QComboBox>
#include <QListView>
#include <QTreeView>
#include <QLabel>
#include <QFileSystemModel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QString>
#include <QDesktopServices>
#include <QUrl>
#include <QStorageInfo>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    this->InitializeView();

    connect(driveSelectCombo, &QComboBox::currentIndexChanged, this, &MainWindow::DriveChanged);
    connect(listView, &QListView::doubleClicked, this, &MainWindow::ListDoubleClicked);
    connect(treeView, &QTreeView::doubleClicked, this, &MainWindow::TreeDoubleClicked);
    connect(driveSelectCombo, &QComboBox::currentIndexChanged, this, &MainWindow::UpdatePathLabelDriveChange);
    connect(listView, &QListView::doubleClicked, this, &MainWindow::UpdatePathLabelPathChange);
    connect(treeView, &QListView::doubleClicked, this, &MainWindow::UpdatePathLabelTreeChange);
}

MainWindow::~MainWindow() {}

void MainWindow::InitializeView()
{
    this->resize(QSize(800,600));
    this->setWindowTitle("Simple File Explorer");

    driveSelectCombo = new QComboBox(this);
    for(auto &drive : QStorageInfo::mountedVolumes())
    {
        if (drive.isValid() && drive.isReady()) {
            if (!drive.isReadOnly()) {
                qDebug() << "Added drive: " << drive.displayName() << " | " << drive.device();
                driveSelectCombo->addItem(drive.displayName(), drive.device());
            }
        }
    }

    QString currentPath(QDir::currentPath());

    fileModel = new QFileSystemModel();
    fileModel->setRootPath(currentPath);

    listView = new QListView(this);
    listView->setModel(fileModel);
    listView->setRootIndex(fileModel->index(currentPath));

    treeView = new QTreeView(this);
    treeView->setModel(fileModel);
    treeView->setRootIndex(fileModel->index(driveSelectCombo->currentText()));
    treeView->setCurrentIndex(fileModel->index(currentPath));
    treeView->setColumnWidth(0,320);

    currentPathLabel = new QLabel(this);
    currentPathLabel->setText(currentPath);

    upperBoxLayout = new QVBoxLayout();
    upperBoxLayout->addWidget(driveSelectCombo);
    upperBoxLayout->addWidget(currentPathLabel);

    lowerBoxLayout = new QHBoxLayout();
    lowerBoxLayout->addWidget(treeView);
    lowerBoxLayout->addWidget(listView);

    mainBoxLayout = new QVBoxLayout();
    mainBoxLayout->addLayout(upperBoxLayout);
    mainBoxLayout->addLayout(lowerBoxLayout);

    mainWidget = new QWidget(this);

    mainWidget->setLayout(mainBoxLayout);

    this->setCentralWidget(mainWidget);
}

void MainWindow::TreeDoubleClicked()
{
    qDebug() << "List double clicked";
    auto currentIndex = treeView->currentIndex();
    if(fileModel->isDir(currentIndex))
    {
        listView->setRootIndex(currentIndex);
    }
    else
    {
        QDesktopServices::openUrl(QUrl::fromLocalFile(fileModel->filePath(currentIndex)));
    }
}

void MainWindow::ListDoubleClicked()
{
    qDebug() << "List double clicked";
    auto currentIndex = listView->currentIndex();
    if(fileModel->isDir(currentIndex))
    {
        listView->setRootIndex(currentIndex);
        treeView->setCurrentIndex(currentIndex);
    }
    else
    {
        QDesktopServices::openUrl(QUrl::fromLocalFile(fileModel->filePath(currentIndex)));
    }
}

void MainWindow::DriveChanged()
{
    listView->setRootIndex(fileModel->index(driveSelectCombo->currentText()));
    treeView->setRootIndex(fileModel->index(driveSelectCombo->currentText()));
    treeView->collapseAll();
}

void MainWindow::UpdatePathLabelDriveChange()
{
    currentPathLabel->setText(driveSelectCombo->currentText());
}

void MainWindow::UpdatePathLabelTreeChange()
{
    currentPathLabel->setText(fileModel->filePath(treeView->currentIndex()));
}

void MainWindow::UpdatePathLabelPathChange()
{
    currentPathLabel->setText(fileModel->filePath(listView->currentIndex()));
}

