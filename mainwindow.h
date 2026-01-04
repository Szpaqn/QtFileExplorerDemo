#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

class QLabel;
class QComboBox;
class QListView;
class QFileSystemModel;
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
    void UpdatePathLabel();
private:
    QComboBox *comboButton;
    QFileSystemModel *fileModel;
    QListView *listView;
    QVBoxLayout *boxLayout;
    QWidget *mainWidget;
    QLabel *currentPathLabel;

};
#endif // MAINWINDOW_H
