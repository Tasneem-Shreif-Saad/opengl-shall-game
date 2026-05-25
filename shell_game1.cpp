#include <GL/freeglut.h>
#include <cmath>
#include <vector>
#include <ctime>
#include <cstdlib>
#include <string>


int W = 900, H = 700;
int ball = 1, sel = -1, score = 0, idx = 0;
float spd = 0.4f, timer = 0;
float timeAnim = 0; 

std::string state = "waiting";

struct Cup {
      float x, tx;
      float scale;
};

Cup cups[3] = { {-0.6f, -0.6f, 1}, {0.0f, 0.0f, 1}, {0.6f, 0.6f, 1} };
std::vector<std::pair<int, int>> seq;

void drawStar(float x, float y, float angle) {
      glPushMatrix();
      glTranslatef(x, y, 0);
      glRotatef(angle, 0, 0, 1);    //*+*

      glColor3f(1, 1, 0);
      glBegin(GL_TRIANGLES);
      for (int i = 0; i < 5; i++) {
          float a = i * 72 * 3.1416 / 180;
          float a2 = (i + 1) * 72 * 3.1416 / 180;
          glVertex2f(0, 0);
          glVertex2f(cos(a) * 0.05, sin(a) * 0.05);
          glVertex2f(cos(a2) * 0.05, sin(a2) * 0.05);
      }
      glEnd();
      glPopMatrix();
}

void drawBall(float x, float y) {
      float scale = 1 + 0.2 * sin(timeAnim * 5);   //*+

      glPushMatrix();
      glTranslatef(x, y, 0);
      glScalef(scale, scale, 1);

      glColor3f(0.6, 0, 0.8);
      glBegin(GL_TRIANGLE_FAN);
      glVertex2f(0, 0);
      for (int i = 0; i <= 50; i++) {
          float a = 2 * 3.1416 * i / 50;
          glVertex2f(cos(a) * 0.06, sin(a) * 0.06);
      }
      glEnd();
      glPopMatrix();
}

void drawCup(float x, float scale, bool correct, bool wrong) {
      float w = 0.12f * scale;
      float h = 0.3f * scale;

      if (correct) glColor3f(0, 1, 0);
      else if (wrong) glColor3f(1, 0, 0);
      else glColor3f(1, 0.4, 0.7);

      glBegin(GL_POLYGON);
      glVertex2f(x - w, 0);
      glVertex2f(x + w, 0);
      glVertex2f(x + 0.08f, h);
      glVertex2f(x - 0.08f, h);
      glEnd();

      drawStar(x, h + 0.1f, timeAnim * 100);
}

void drawShadow(float x) {
      glColor4f(0, 0, 0, 0.2);   //+*+*
      glBegin(GL_TRIANGLE_FAN);
      glVertex2f(x, -0.2f);
      for (int i = 0; i <= 40; i++) {
          float a = 2 * 3.1416 * i / 40;
          glVertex2f(x + cos(a) * 0.1f, -0.2f + sin(a) * 0.03f);
      }
      glEnd();
}

void drawText(float x, float y, std::string s) {
      glRasterPos2f(x, y);
      for (char c : s)
          glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, c);
}

void display() {
      glClear(GL_COLOR_BUFFER_BIT);

      glColor3f(0.1, 0.1, 0.1);
      glBegin(GL_QUADS);
      glVertex2f(-1, -0.2f); glVertex2f(1, -0.2f);
      glVertex2f(1, -1); glVertex2f(-1, -1);
      glEnd();

      for (int i = 0; i < 3; i++) drawShadow(cups[i].x);

      if (state == "waiting" || state == "revealed")
          drawBall(cups[ball].x, -0.05f);

      for (int i = 0; i < 3; i++) {
          bool correct = (state == "revealed" && i == ball);
          bool wrong = (state == "revealed" && i == sel && sel != ball);
          drawCup(cups[i].x, cups[i].scale, correct, wrong);
      }

      if (state == "revealed") {
          if (sel == ball) drawText(-0.1f, 0.6f, "You Win!");
          else drawText(-0.1f, 0.6f, "You Lose!");
      }
      drawText(-0.9f, 0.85f, "Score: " + std::to_string(score));
      
      glutSwapBuffers();
}

void update(int) {
      float dt = 0.016f;
      timeAnim += dt;

      if (state == "shuffling") {
          timer += dt;
          if (timer > spd && idx < seq.size()) {
              timer = 0;
              int a = seq[idx].first;
              int b = seq[idx].second;

              std::swap(cups[a].tx, cups[b].tx);
              std::swap(cups[a], cups[b]);

              idx++;
          }
          else if (idx >= seq.size()) {
              state = "choosing";
          }
      }

      for (int i = 0; i < 3; i++) {
          float dx = cups[i].tx - cups[i].x;
          cups[i].x += dx * 9* dt;   //*++
      }

      for (int i = 0; i < 3; i++) {
          if (cups[i].scale > 1) {
              cups[i].scale -= dt;
              if (cups[i].scale < 1) cups[i].scale = 1;
          }
      }

      glutPostRedisplay();
      glutTimerFunc(16, update, 0);
}

void mouse(int btn, int st, int x, int y) {
      if (btn == GLUT_LEFT_BUTTON && st == GLUT_DOWN) {
          float mx = (x / (float)W) * 2 - 1;

          if (state == "waiting") {
              ball = rand() % 3;
              seq.clear();
              for (int i = 0; i < 7; i++) {
                  int a = rand() % 3, b = rand() % 3;
                  while (a == b) b = rand() % 3;
                  seq.push_back({ a, b });
              }
              idx = 0; timer = 0;
              state = "shuffling";
          }
          else if (state == "choosing") {
              for (int i = 0; i < 3; i++) {
                  if (fabs(mx - cups[i].x) < 0.15f) {
                      sel = i;
                      cups[i].scale = 1.3f;       //*++
                      state = "revealed";
                      if (sel == ball) score++;
                  }
              }
          }
          else if (state == "revealed") {
              state = "waiting";
              sel = -1;
              float p[3] = { -0.6f, 0.0f, 0.6f };
              for (int i = 0; i < 3; i++) {
                  cups[i].x = cups[i].tx = p[i];
                  cups[i].scale = 1;
              }
          }
      }
}

int main(int argc, char** argv) {
      srand(time(0));
      glutInit(&argc, argv);
      glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
      glutInitWindowSize(W, H);
      glutCreateWindow("Cups & Ball - Transformations Game");

      glClearColor(0.05, 0.05, 0.08, 1);
      glEnable(GL_BLEND);
      glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

      glutDisplayFunc(display);
      glutMouseFunc(mouse);
      glutTimerFunc(16, update, 0);
      glutMainLoop();
      return 0;
}