#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

class QComboBox;
class QFileSystemModel;
class QListView;
class QVBoxLayout;


class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    void InitializeView();

private slots:
    void ListDoubleClicked();
    void DriveChanged();
private:
    QComboBox *comboButton;
    QFileSystemModel *fileModel;
    QListView *listView;
    QVBoxLayout *boxLayout;
    QWidget *mainWidget;

};
#endif // MAINWINDOW_H
