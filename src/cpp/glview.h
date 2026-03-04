#ifndef GLVIEW_H
#define GLVIEW_H

#include <QOpenGLWidget>
#include <QtOpenGL>

#ifdef __cplusplus
extern "C" {
#endif

#include "../viewer.h"

#ifdef __cplusplus
}
#endif

class glView : public QOpenGLWidget {
 public:
  glView(QWidget *parent);
  ObjData data_obj{0, 0, nullptr, nullptr, 0};

  void setGLProjection();
  void setGLEdgeType();
  void paintVertices();
  void drawFacets();
  int getdata_obj(const char *fileName);

 protected:
  void initializeGL() override;
  void resizeGL(int w, int h) override;
  void paintGL() override;
};

#endif  // GLVIEW_H
