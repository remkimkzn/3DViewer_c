#include "mainwindow.h"

#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow) {
  ui->setupUi(this);
  setFixedWidth(1411);
  setFixedHeight(814);
}

MainWindow::~MainWindow() {
  removeData(&data_obj);
  delete ui;
}

void MainWindow::on_pushButton_chooseFile_clicked() {
  QString fileName = QFileDialog::getOpenFileName(
      this, "Choose file", "../objFiles", ".obj files (*.obj)");

  if (!fileName.isEmpty()) {
    if ((data_obj.facet_array || data_obj.vertex_array) && needToFree) {
      removeData(&data_obj);
    }

    std::string expression = fileName.toStdString();
    const char *str = expression.c_str();

    int code = parserObj(str, &data_obj);
    if (code == RESULT_FILE_NOT_FOUND) {
      ui->label_FileName->setText("File not found");
      needToFree = false;
    } else if (code == RESULT_MALLOC_ERROR) {
      ui->label_FileName->setText("MALLOC ERROR");
      needToFree = false;
    } else if (code) {
      ui->label_FileName->setText("Error! Can't open file.");
      needToFree = false;
    } else {
      ui->label_FileName->setText(str);
      ui->label_NumberOfFacets->setText(QString::number(data_obj.facet_count));
      ui->label_NumberOfVertexes->setText(
          QString::number(data_obj.vertex_count));
      ui->openGLWidget->data_obj = data_obj;
      ui->openGLWidget->update();
      needToFree = true;
    }
  }
}

void MainWindow::on_pushButton_apply_clicked() {
  move_obj(&data_obj, ui->doubleSpinBox_move_x->value(),
           ui->doubleSpinBox_move_y->value(),
           ui->doubleSpinBox_move_z->value());
  rotate_obj(&data_obj, ui->doubleSpinBox_rotate_y->value(),
             ui->doubleSpinBox_rotate_x->value(),
             ui->doubleSpinBox_rotate_z->value());
  scale_obj(&data_obj, ui->doubleSpinBox_scale->value());
  ui->openGLWidget->update();
}
