#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QFileDialog>
#include <QOpenGLWidget>
#include <QtOpenGL>
#include"glview.h"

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

    void setProjectionType();
    ObjData data_obj{0, 0, nullptr, nullptr, 0};
    bool needToFree = false;

private slots:
    void on_pushButton_chooseFile_clicked();
    void on_pushButton_apply_clicked();
private:
    Ui::MainWindow *ui;
};
#endif // MAINWINDOW_H
