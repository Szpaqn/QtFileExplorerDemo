#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

class QLabel;
class QComboBox;
class QListView;
class QTreeView;
class QFileSystemModel;
class QVBoxLayout;
class QHBoxLayout;


class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    void InitializeView();

private slots:
    void TreeDoubleClicked();
    void ListDoubleClicked();
    void DriveChanged();
    void UpdatePathLabelDriveChange();
    void UpdatePathLabelTreeChange();
    void UpdatePathLabelPathChange();

private:
    QComboBox *driveSelectCombo;
    QFileSystemModel *fileModel;
    QListView *listView;
    QTreeView *treeView;
    QVBoxLayout *mainBoxLayout;
    QVBoxLayout *upperBoxLayout;
    QHBoxLayout *lowerBoxLayout;
    QWidget *mainWidget;
    QLabel *currentPathLabel;
};
#endif // MAINWINDOW_H
