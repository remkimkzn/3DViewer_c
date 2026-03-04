#include "glview.h"

glView::glView(QWidget *parent) : QOpenGLWidget(parent) {}

void glView::initializeGL() { glEnable(GL_DEPTH_TEST); }
void glView::resizeGL(int w, int h) { glViewport(0, 0, w, h); }

void glView::paintGL() {
  // qDebug() << "Vertex count: " << data_obj.vertex_count;
  setGLProjection();
  glClearColor(1, 1, 1, 1);
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
  glMatrixMode(GL_MODELVIEW);
  glLoadIdentity();
  glTranslatef(0, 0, -4);

  glEnableClientState(GL_VERTEX_ARRAY);
  if (data_obj.vertex_count) {
    glVertexPointer(3, GL_DOUBLE, 0, data_obj.vertex_array);
  }

  paintVertices();
  setGLEdgeType();
  if (data_obj.vertex_count && data_obj.facet_count) {
    glBegin(GL_LINES);
    for (int i = 0; i < data_obj.facet_count; i++) {
      bool drawFacet = true;
      for (int j = 0; j < 3; j++) {
        int vertexIndex = 0;
        vertexIndex = data_obj.facet_array[i * 3 + j];
        if (vertexIndex < 0 || vertexIndex >= data_obj.vertex_count) {
          drawFacet = false;
          break;
        }
      }

      if (drawFacet) {
        for (int j = 0; j < 3; j++) {
          int vertexIndex = 0;
          vertexIndex = data_obj.facet_array[i * 3 + j];
          glVertex3dv(&data_obj.vertex_array[vertexIndex * 3]);
        }
      }
    }
    glEnd();
  }
  glDisableClientState(GL_VERTEX_ARRAY);
}

void glView::setGLProjection() {
  glMatrixMode(GL_PROJECTION);
  glLoadIdentity();
  glFrustum(-1, 1, -1, 1, 2, 1000);
  glTranslatef(0, 0, -2);
}

void glView::setGLEdgeType() {
  glLineStipple(1, 0x3333);
  glLineWidth(0);
  glColor3f(0, 0, 0);
}

void glView::paintVertices() {
  glPointSize(0);
  glColor3f(0, 0, 0);
  if (data_obj.vertex_count) {
    glDrawArrays(GL_POINTS, 0, data_obj.vertex_count);
  }
}
