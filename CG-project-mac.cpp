#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string>
#include <unistd.h>

#ifdef __APPLE__
#include <GLUT/glut.h>
// Mac replacement for Windows PlaySound() using afplay
#define SND_FILENAME 0
#define SND_ASYNC 0
#define SND_LOOP 0
static void PlaySound(const char *file, void *, int) {
  // stop any previous sound
  system("pkill -f '[w]hile afplay' >/dev/null 2>&1; pkill afplay >/dev/null "
         "2>&1");
  if (file) {
    FILE *f = fopen(file, "r");
    if (!f) {
      char cwd[1024];
      getcwd(cwd, sizeof(cwd));
      fprintf(stderr, "Sound file not found: %s (running from: %s)\n", file,
              cwd);
      return;
    }
    fclose(f);
    // loop forever; stops by itself if afplay fails
    std::string cmd = std::string("sh -c 'while afplay \"") + file +
                      "\"; do :; done' >/dev/null 2>&1 &";
    system(cmd.c_str());
  }
}
#else
#include <GL/glut.h>
#include <mmsystem.h>
#include <windows.h>
#endif

#define PI 3.1416

// ============================================================================
// SHARED GLOBAL STATE (USED BY MULTIPLE MEMBERS)
// ============================================================================

// Shared scene switch: 1 = Day Mode, 2 = Night Mode
int scene = 1;

// Shared light switch (controls Pranjoy's house windows + Rayeen's lanterns
// & tent)
bool lightOn = true;

// ============================================================================
// SHARED BASIC HELPERS (USED BY MULTIPLE MEMBERS)
// ============================================================================

void drawCircle(float x, float y, float r, int red, int green, int blue) {
  int triangles = 100;
  float twicePi = 2.0f * PI;
  glBegin(GL_TRIANGLE_FAN);
  glColor3ub(red, green, blue);
  glVertex2f(x, y);
  for (int i = 0; i <= triangles; i++) {
    glVertex2f(x + (r * cos(i * twicePi / triangles)),
               y + (r * sin(i * twicePi / triangles)));
  }
  glEnd();
}

void drawTransparentCircle(GLfloat x, GLfloat y, GLfloat r, GLfloat alpha,
                           int red, int green, int blue) {
  int triangles = 100;
  float twicePi = 2.0f * PI;
  glEnable(GL_BLEND);
  glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
  glBegin(GL_TRIANGLE_FAN);
  glColor4ub(red, green, blue, alpha);
  glVertex2f(x, y);
  for (int i = 0; i <= triangles; i++) {
    glVertex2f(x + (r * cos(i * twicePi / triangles)),
               y + (r * sin(i * twicePi / triangles)));
  }
  glEnd();
  glDisable(GL_BLEND);
}

void setColor(bool isNight, int rN, int gN, int bN, int rD, int gD, int bD) {
  if (isNight)
    glColor3ub(rN, gN, bN);
  else
    glColor3ub(rD, gD, bD);
}

// ============================================================================
// MEMBER 2 (Mahin): MOUNTAIN & BACK HILLS ZONE
// Parts: Central Snow Mountain, Midground Green/Blue Hills,
//        Waterfall Mountain & Shading, Side Hills, 4 Background Pine Trees
// ============================================================================

void drawBackTree(GLfloat tx, GLfloat ty, bool isNight) {
  glPushMatrix();
  glTranslatef(tx, ty, 0);

  setColor(isNight, 15, 45, 47, 39, 67, 48);

  glBegin(GL_TRIANGLES); // top, middle, bottom foliage
  glVertex2f(0.5f, 5.73f);
  glVertex2f(0.37f, 5.45f);
  glVertex2f(0.63f, 5.45f);

  glVertex2f(0.5f, 5.6f);
  glVertex2f(0.31f, 5.2f);
  glVertex2f(0.68f, 5.2f);

  glVertex2f(0.5f, 5.38f);
  glVertex2f(0.28f, 4.95f);
  glVertex2f(0.71f, 4.94f);
  glEnd();

  glBegin(GL_QUADS); // trunk
  setColor(isNight, 38, 29, 22, 69, 45, 10);
  glVertex2f(0.45f, 4.94f);
  glVertex2f(0.45f, 4.81f);
  glVertex2f(0.54f, 4.77f);
  glVertex2f(0.55f, 4.94f);
  glEnd();

  glPopMatrix();
}

void drawBackTrees(bool isNight) {
  drawBackTree(0.0f, 0.1f, isNight);
  drawBackTree(0.5f, 0.05f, isNight);
  drawBackTree(1.0f, -0.16f, isNight);
  drawBackTree(1.5f, -0.38f, isNight);
}

void drawMountainsAndBackHills(bool isNight) {
  // 1. Main central mountain & snow/shading details
  glBegin(GL_POLYGON);
  setColor(isNight, 52, 89, 131, 36, 105, 168);
  glVertex2f(4.1f, 4.3f);
  glVertex2f(4.6f, 4.1f);
  glVertex2f(5.9f, 4.7f);
  glVertex2f(7.0f, 4.2f);
  glVertex2f(7.2f, 4.2f);
  glVertex2f(8.4f, 4.8f);
  glVertex2f(9.9f, 4.2f);
  glVertex2f(10.6f, 4.3f);
  glVertex2f(11.2f, 4.2f);
  glVertex2f(10.3f, 4.9f);
  glVertex2f(9.2f, 6.1f);
  glVertex2f(8.6f, 5.4f);
  glVertex2f(7.3f, 7.2f);
  glVertex2f(6.6f, 6.3f);
  glVertex2f(5.6f, 4.9f);
  glVertex2f(4.8f, 5.6f);
  glVertex2f(4.1f, 4.6f);
  glVertex2f(3.8f, 4.2f);
  glEnd();

  glBegin(GL_POLYGON);
  setColor(isNight, 12, 30, 70, 49, 110, 165);
  glVertex2f(9.4f, 4.4f);
  glVertex2f(8.6f, 5.4f);
  glVertex2f(8.2f, 6.0f);
  glVertex2f(7.7f, 6.3f);
  glVertex2f(7.8f, 5.6f);
  glVertex2f(7.2f, 6.2f);
  glVertex2f(7.1f, 5.4f);
  glVertex2f(7.7f, 4.5f);
  glVertex2f(8.4f, 4.8f);
  glEnd();

  // 2. Lower green/blue midground hills
  glBegin(GL_QUADS);
  setColor(isNight, 24, 53, 87, 70, 116, 48);
  glVertex2f(4.6f, 4.1f);
  glVertex2f(5.8f, 3.6f);
  glVertex2f(7.0f, 4.2f);
  glVertex2f(5.9f, 4.7f);
  glVertex2f(7.2f, 4.2f);
  glVertex2f(8.4f, 4.8f);
  glVertex2f(9.9f, 4.2f);
  glVertex2f(8.5f, 3.7f);
  glEnd();

  glBegin(GL_POLYGON);
  setColor(isNight, 24, 53, 87, 70, 116, 48);
  glVertex2f(5.8f, 3.6f);
  glVertex2f(7.0f, 3.0f);
  glVertex2f(8.5f, 3.7f);
  glVertex2f(7.2f, 4.2f);
  glVertex2f(7.0f, 4.2f);
  glEnd();

  // 3. Waterfall mountain & side hills
  glBegin(GL_POLYGON);
  setColor(isNight, 23, 47, 73, 58, 58, 58);
  glVertex2f(0.0f, 2.2f);
  glVertex2f(2.4f, 2.3f);
  glVertex2f(3.6f, 2.4f);
  glVertex2f(3.7f, 2.3f);
  glVertex2f(4.1f, 2.3f);
  glVertex2f(4.0f, 2.4f);
  glVertex2f(4.5f, 2.4f);
  glVertex2f(4.4f, 2.5f);
  glVertex2f(5.1f, 2.5f);
  glVertex2f(5.5f, 2.6f);
  glVertex2f(5.3f, 2.8f);
  glVertex2f(4.8f, 2.9f);
  glVertex2f(4.8f, 3.1f);
  glVertex2f(4.3f, 3.3f);
  glVertex2f(4.1f, 3.6f);
  glVertex2f(3.7f, 3.8f);
  glVertex2f(3.6f, 3.9f);
  glVertex2f(3.2f, 4.1f);
  glVertex2f(2.8f, 4.2f);
  glVertex2f(2.4f, 4.3f);
  glVertex2f(2.0f, 4.4f);
  glVertex2f(1.6f, 4.6f);
  glVertex2f(1.1f, 4.8f);
  glVertex2f(0.8f, 4.9f);
  glVertex2f(0.5f, 4.9f);
  glVertex2f(0.0f, 5.0f);
  glEnd();

  glBegin(GL_POLYGON); // leftmost backside hill
  setColor(isNight, 36, 83, 125, 63, 143, 210);
  glVertex2f(4.1f, 4.6f);
  glVertex2f(3.8f, 4.8f);
  glVertex2f(3.1f, 4.4f);
  glVertex2f(2.8f, 4.5f);
  glVertex2f(2.3f, 4.3f);
  glVertex2f(2.8f, 4.2f);
  glVertex2f(3.3f, 4.0f);
  glVertex2f(3.8f, 4.2f);
  glEnd();

  glBegin(GL_POLYGON); // left hill with river
  setColor(isNight, 23, 57, 92, 65, 122, 50);
  glVertex2f(6.7f, 2.9f);
  glVertex2f(7.0f, 3.0f);
  glVertex2f(5.8f, 3.6f);
  glVertex2f(4.6f, 4.1f);
  glVertex2f(4.1f, 4.35f);
  glVertex2f(3.3f, 4.0f);
  glVertex2f(3.6f, 3.9f);
  glVertex2f(3.7f, 3.8f);
  glVertex2f(4.1f, 3.6f);
  glVertex2f(4.3f, 3.3f);
  glVertex2f(4.8f, 3.1f);
  glVertex2f(4.8f, 2.9f);
  glVertex2f(5.3f, 2.8f);
  glVertex2f(5.4f, 2.7f);
  glVertex2f(6.0f, 2.7f);
  glVertex2f(5.65f, 2.9f);
  glEnd();

  glBegin(GL_POLYGON); // rightmost hill
  setColor(isNight, 32, 69, 113, 102, 155, 179);
  glVertex2f(10.3f, 4.9f);
  glVertex2f(11.2f, 4.2f);
  glVertex2f(11.9f, 4.0f);
  glVertex2f(12.7f, 4.2f);
  glVertex2f(14.0f, 4.3f);
  glVertex2f(14.0f, 4.6f);
  glVertex2f(13.7f, 4.6f);
  glVertex2f(13.2f, 4.9f);
  glVertex2f(13.1f, 4.8f);
  glVertex2f(12.7f, 5.0f);
  glVertex2f(12.4f, 4.8f);
  glVertex2f(12.1f, 4.8f);
  glVertex2f(11.7f, 4.7f);
  glVertex2f(11.3f, 5.0f);
  glVertex2f(11.2f, 4.9f);
  glVertex2f(10.8f, 5.0f);
  glEnd();

  glBegin(GL_POLYGON); // right hill with river
  setColor(isNight, 30, 79, 111, 65, 122, 50);
  glVertex2f(11.9f, 4.0f);
  glVertex2f(11.2f, 4.2f);
  glVertex2f(10.6f, 4.3f);
  glVertex2f(9.9f, 4.2f);
  glVertex2f(8.5f, 3.7f);
  glVertex2f(7.4f, 3.2f);
  glVertex2f(6.7f, 2.9f);
  glVertex2f(6.4f, 2.7f);
  glVertex2f(7.2f, 2.6f);
  glVertex2f(7.7f, 2.6f);
  glVertex2f(10.0f, 3.5f);
  glEnd();

  glBegin(GL_POLYGON); // rightmost back hill
  setColor(isNight, 20, 54, 79, 76, 118, 50);
  glVertex2f(14.0f, 2.7f);
  glVertex2f(14.0f, 4.3f);
  glVertex2f(13.7f, 4.3f);
  glVertex2f(13.1f, 4.3f);
  glVertex2f(12.7f, 4.2f);
  glVertex2f(12.3f, 4.1f);
  glVertex2f(12.2f, 4.1f);
  glVertex2f(11.6f, 4.0f);
  glVertex2f(11.4f, 3.9f);
  glVertex2f(11.0f, 3.8f);
  glVertex2f(10.6f, 3.7f);
  glVertex2f(10.5f, 3.6f);
  glVertex2f(10.0f, 3.5f);
  glVertex2f(9.6f, 3.4f);
  glVertex2f(9.0f, 3.2f);
  glVertex2f(8.8f, 3.1f);
  glVertex2f(8.5f, 3.0f);
  glVertex2f(8.0f, 2.7f);
  glVertex2f(7.9f, 2.7f);
  glVertex2f(7.3f, 2.4f);
  glVertex2f(8.5f, 2.3f);
  glVertex2f(14.0f, 2.3f);
  glEnd();
}

// ============================================================================
// MEMBER 1 (Sarita): SKY ZONE (DAY SKY & NIGHT SKY)
// Parts: Rainbow, Sun, Day Clouds, Birds, Kites, Blinking Moon,
//        Stars, Shooting Stars, Dark Cloud, Passing Rocket
// ============================================================================

// Sarita variables
GLfloat sunX = 0.0f;
int sunFlag = 1;
GLfloat dayCloudX1 = 0.0f, dayCloudX2 = 0.0f;
int dayCloudFlag = 1;
GLfloat kiteY1 = 0.0f, kiteY2 = 0.0f;
int kiteFlag = 1;
GLfloat nightCloudX = 0.0f;
bool nightCloudFlag = true;
GLfloat rocketX = 0.0f;
int rocketAngle = 0;
bool rocketForward = true, rocketBackward = false;

void drawCloud(float x, float y, float scale) {
  glPushMatrix();
  glTranslatef(x, y, 0.0f);
  glScalef(scale, scale, 1.0f);

  glColor3ub(251, 236, 215);
  glBegin(GL_QUADS);
  glVertex2f(0.0f, 0.0f);
  glVertex2f(3.0f, 0.0f);
  glVertex2f(3.0f, 0.5f);
  glVertex2f(0.0f, 0.5f);
  glEnd();

  drawCircle(0.5f, 0.5f, 0.5f, 251, 236, 215);
  drawCircle(1.0f, 0.7f, 0.7f, 251, 236, 215);
  drawCircle(1.7f, 0.8f, 0.9f, 251, 236, 215);
  drawCircle(2.4f, 0.65f, 0.7f, 251, 236, 215);
  drawCircle(2.9f, 0.5f, 0.5f, 251, 236, 215);
  glPopMatrix();
}

void drawRainbow(float x, float y, float scale) {
  glLineWidth(6.0);

  glColor3ub(220, 90, 90); // red
  glBegin(GL_LINE_STRIP);
  for (int i = 0; i <= 180; i++) {
    float a = i * 3.14159f / 180.0f;
    float r = 2.5f * scale;
    glVertex2f(x + r * cos(a), y + r * sin(a));
  }
  glEnd();

  glColor3ub(235, 145, 75); // orange
  glBegin(GL_LINE_STRIP);
  for (int i = 0; i <= 180; i++) {
    float a = i * 3.14159f / 180.0f;
    float r = 2.36f * scale;
    glVertex2f(x + r * cos(a), y + r * sin(a));
  }
  glEnd();

  glColor3ub(240, 210, 90); // yellow
  glBegin(GL_LINE_STRIP);
  for (int i = 0; i <= 180; i++) {
    float a = i * 3.14159f / 180.0f;
    float r = 2.22f * scale;
    glVertex2f(x + r * cos(a), y + r * sin(a));
  }
  glEnd();

  glColor3ub(100, 180, 80); // green
  glBegin(GL_LINE_STRIP);
  for (int i = 0; i <= 180; i++) {
    float a = i * 3.14159f / 180.0f;
    float r = 2.08f * scale;
    glVertex2f(x + r * cos(a), y + r * sin(a));
  }
  glEnd();

  glColor3ub(70, 150, 210); // blue
  glBegin(GL_LINE_STRIP);
  for (int i = 0; i <= 180; i++) {
    float a = i * 3.14159f / 180.0f;
    float r = 1.94f * scale;
    glVertex2f(x + r * cos(a), y + r * sin(a));
  }
  glEnd();

  glColor3ub(145, 110, 185); // violet
  glBegin(GL_LINE_STRIP);
  for (int i = 0; i <= 180; i++) {
    float a = i * 3.14159f / 180.0f;
    float r = 1.80f * scale;
    glVertex2f(x + r * cos(a), y + r * sin(a));
  }
  glEnd();

  glLineWidth(1.0);
}

void drawBird(float x, float y) {
  glColor3ub(30, 30, 30);
  glBegin(GL_LINE_STRIP);
  glVertex2f(x, y);
  glVertex2f(x + 0.15f, y + 0.1f);
  glVertex2f(x + 0.30f, y);
  glEnd();
}

void drawKite(float x, float y, float scale, float angle) {
  glPushMatrix();
  glTranslatef(x, y, 0);
  glRotatef(angle, 0, 0, 1);
  glScalef(scale, scale, 1);

  glBegin(GL_QUADS);
  glColor3f(1.0f, 0.2f, 0.2f);
  glVertex2f(0.0f, 0.8f);
  glVertex2f(-0.6f, 0.0f);
  glVertex2f(0.0f, 0.0f);
  glVertex2f(0.0f, 0.8f);

  glColor3f(0.2f, 0.5f, 1.0f);
  glVertex2f(0.0f, 0.8f);
  glVertex2f(0.6f, 0.0f);
  glVertex2f(0.0f, 0.0f);
  glVertex2f(0.0f, 0.8f);

  glColor3f(1.0f, 0.8f, 0.1f);
  glVertex2f(-0.6f, 0.0f);
  glVertex2f(0.0f, -0.7f);
  glVertex2f(0.0f, 0.0f);
  glVertex2f(-0.6f, 0.0f);

  glColor3f(0.3f, 0.9f, 0.3f);
  glVertex2f(0.6f, 0.0f);
  glVertex2f(0.0f, -0.7f);
  glVertex2f(0.0f, 0.0f);
  glVertex2f(0.6f, 0.0f);
  glEnd();

  glColor3f(0.0f, 0.0f, 0.0f);
  glBegin(GL_LINE_LOOP);
  glVertex2f(0.0f, 0.8f);
  glVertex2f(0.6f, 0.0f);
  glVertex2f(0.0f, -0.7f);
  glVertex2f(-0.6f, 0.0f);
  glEnd();

  glBegin(GL_LINES);
  glVertex2f(0.0f, -0.7f);
  glVertex2f(0.0f, -2.5f);
  glVertex2f(0.0f, -1.1f);
  glVertex2f(-0.2f, -1.3f);
  glVertex2f(-0.2f, -1.3f);
  glVertex2f(0.1f, -1.5f);
  glVertex2f(0.1f, -1.5f);
  glVertex2f(-0.2f, -1.7f);
  glEnd();

  glPopMatrix();
}

void drawStarLarge(GLfloat tx, GLfloat ty, GLfloat scale) {
  glPushMatrix();
  glTranslatef(tx, ty, 0);
  glScalef(scale, scale, 1);
  glBegin(GL_TRIANGLES);
  glColor3ub(254, 245, 40);
  glVertex2f(3.0f, 5.49f);
  glColor3ub(254, 255, 244);
  glVertex2f(2.96f, 5.34f);
  glVertex2f(3.05f, 5.34f);
  glEnd();

  glBegin(GL_POLYGON);
  glColor3ub(254, 255, 244);
  glVertex2f(2.9817f, 5.3474f);
  glColor3ub(254, 245, 40);
  glVertex2f(2.8346f, 5.347f);
  glColor3ub(254, 255, 244);
  glVertex2f(2.9368f, 5.2706f);
  glColor3ub(254, 245, 40);
  glVertex2f(2.8978f, 5.1505f);
  glColor3ub(254, 255, 244);
  glVertex2f(3.0015f, 5.2246f);
  glColor3ub(254, 245, 40);
  glVertex2f(3.1039f, 5.1497f);
  glColor3ub(254, 255, 244);
  glVertex2f(3.0659f, 5.2722f);
  glColor3ub(254, 245, 40);
  glVertex2f(3.1687f, 5.3465f);
  glColor3ub(254, 255, 244);
  glVertex2f(3.0415f, 5.3468f);
  glEnd();
  glPopMatrix();
}

void drawStarSmall(GLfloat tx, GLfloat ty, GLfloat scale) {
  glPushMatrix();
  glTranslatef(tx, ty, 0);
  glScalef(scale, scale, 1);
  glTranslatef(2.0f, 5.7f, 0);
  glScalef(0.55f, 0.55f, 1);
  glTranslatef(-3.0f, -5.3f, 0);

  glBegin(GL_TRIANGLES);
  glColor3ub(254, 245, 40);
  glVertex2f(3.0f, 5.49f);
  glColor3ub(254, 255, 244);
  glVertex2f(2.96f, 5.34f);
  glVertex2f(3.05f, 5.34f);
  glEnd();

  glBegin(GL_POLYGON);
  glColor3ub(254, 255, 244);
  glVertex2f(2.9817f, 5.3474f);
  glColor3ub(254, 245, 40);
  glVertex2f(2.8346f, 5.347f);
  glColor3ub(254, 255, 244);
  glVertex2f(2.9368f, 5.2706f);
  glColor3ub(254, 245, 40);
  glVertex2f(2.8978f, 5.1505f);
  glColor3ub(254, 255, 244);
  glVertex2f(3.0015f, 5.2246f);
  glColor3ub(254, 245, 40);
  glVertex2f(3.1039f, 5.1497f);
  glColor3ub(254, 255, 244);
  glVertex2f(3.0659f, 5.2722f);
  glColor3ub(254, 245, 40);
  glVertex2f(3.1687f, 5.3465f);
  glColor3ub(254, 255, 244);
  glVertex2f(3.0415f, 5.3468f);
  glEnd();
  glPopMatrix();
}

void drawDaySky() {
  // Bright blue sky background
  glBegin(GL_QUADS);
  glColor3f(0.502f, 0.628f, 0.749f);
  glVertex2f(0.0f, 0.0f);
  glVertex2f(14.0f, 0.0f);
  glVertex2f(14.0f, 7.87f);
  glVertex2f(0.0f, 7.87f);
  glEnd();

  // Rainbow
  drawRainbow(1.0f, 1.5f, 2.0f);

  // Moving clouds
  glPushMatrix();
  glTranslatef(dayCloudX1, 0.0f, 0.0f);
  drawCloud(3.0f, 7.0f, 0.4f);
  glPopMatrix();

  glPushMatrix();
  glTranslatef(dayCloudX2, 0.0f, 0.0f);
  drawCloud(4.5f, 6.0f, 0.4f);
  glPopMatrix();

  // Moving sun
  glPushMatrix();
  glTranslatef(sunX, 0.0f, 0.0f);
  drawCircle(6.24f, 6.64f, 0.5f, 255, 223, 34);
  glPopMatrix();

  // Birds
  drawBird(5.0f, 7.0f);
  drawBird(6.0f, 7.0f);

  // Flying kites
  glPushMatrix();
  glTranslatef(0.0f, kiteY1, 0.0f);
  drawKite(3.0f, 5.5f, 0.2f, 10.0f);
  glPopMatrix();

  glPushMatrix();
  glTranslatef(0.0f, kiteY2, 0.0f);
  drawKite(3.5f, 6.5f, 0.2f, 10.0f);
  glPopMatrix();
}

void drawNightSky() {
  // Dark night sky background
  glBegin(GL_QUADS);
  glColor3f(0.0f, 0.0329f, 0.1608f);
  glVertex2f(0.0f, 0.0f);
  glVertex2f(14.0f, 0.0f);
  glVertex2f(14.0f, 7.87f);
  glVertex2f(0.0f, 7.87f);
  glEnd();

  // Twinkling stars
  drawStarLarge(0.0f, 0.0f, 1.0f);
  drawStarLarge(0.3f, 1.0f, 0.7f);
  drawStarLarge(-0.5f, 4.0f, 0.7f);
  drawStarLarge(-0.8f, 3.0f, 0.7f);
  drawStarLarge(4.0f, 4.0f, 0.5f);
  drawStarLarge(3.5f, 4.0f, 0.2f);
  drawStarLarge(4.0f, 4.5f, 0.3f);
  drawStarLarge(3.4f, 5.0f, 0.4f);
  drawStarLarge(5.0f, 4.0f, 0.5f);
  drawStarLarge(6.0f, 4.8f, 0.5f);
  drawStarLarge(8.0f, 3.6f, 0.5f);
  drawStarLarge(7.2f, 4.6f, 0.5f);
  drawStarLarge(8.5f, 5.0f, 0.5f);

  drawStarSmall(0.0f, 0.0f, 1.0f);
  drawStarSmall(1.0f, 3.0f, 1.0f);
  drawStarSmall(3.5f, 1.6f, 1.0f);
  drawStarSmall(0.0f, 0.0f, 1.5f);
  drawStarSmall(2.1f, 1.3f, 0.6f);
  drawStarSmall(2.2f, 3.2f, 0.8f);
  drawStarSmall(6.0f, 3.8f, 0.6f);
  drawStarSmall(1.1f, 4.5f, 0.1f);
  drawStarSmall(7.0f, 1.7f, 0.8f);
  drawStarSmall(7.6f, 1.9f, 0.9f);
  drawStarSmall(-1.1f, 2.0f, 0.7f);
  drawStarSmall(1.1f, 3.0f, 0.5f);
  drawStarSmall(-1.0f, 3.2f, 0.7f);

  // Glowing moon
  drawTransparentCircle(2.6f, 6.8f, 1.1f, 20, 255, 255, 255);
  drawTransparentCircle(2.6f, 6.8f, 0.8f, 255, 233, 240, 247);

  // Dark night cloud
  glPushMatrix();
  glTranslatef(nightCloudX - 1.0f, 0.3f, 0);
  glColor3ub(128, 151, 168);
  glBegin(GL_POLYGON);
  glVertex2f(1.6f, 6.7f);
  glVertex2f(4.2f, 6.7f);
  glVertex2f(3.8f, 6.8f);
  glVertex2f(3.6f, 6.8f);
  glVertex2f(3.4f, 7.1f);
  glVertex2f(3.2f, 7.1f);
  glVertex2f(3.0f, 7.4f);
  glVertex2f(2.7f, 7.6f);
  glVertex2f(2.0f, 7.3f);
  glVertex2f(1.6f, 6.9f);
  glEnd();
  glBegin(GL_QUADS);
  glVertex2f(0.6f, 6.7f);
  glVertex2f(1.6f, 6.7f);
  glVertex2f(1.6f, 6.9f);
  glVertex2f(1.2f, 7.0f);
  glEnd();
  glPopMatrix();

  // Passing rocket
  glPushMatrix();
  glTranslatef(rocketX, 0, 0);
  glTranslatef(5.41f, 6.35f, 0);
  glRotatef(rocketAngle, 0, 0, 1);
  glTranslatef(-5.41f, -6.35f, 0);

  glBegin(GL_TRIANGLES);
  glColor3ub(78, 154, 78);
  glVertex2f(4.96f, 6.6f);
  glVertex2f(4.96f, 6.11f);
  glVertex2f(4.64f, 6.34f);

  glColor3ub(255, 10, 10);
  glVertex2f(5.48f, 6.6f);
  glVertex2f(5.86f, 6.89f);
  glVertex2f(5.86f, 6.6f);

  glVertex2f(5.5f, 6.11f);
  glVertex2f(5.86f, 6.11f);
  glVertex2f(5.88f, 5.79f);
  glEnd();

  glBegin(GL_QUADS);
  glColor3ub(10, 10, 255);
  glVertex2f(5.86f, 6.6f);
  glVertex2f(4.96f, 6.6f);
  glVertex2f(4.96f, 6.11f);
  glVertex2f(5.86f, 6.11f);
  glEnd();

  drawCircle(5.28f, 6.35f, 0.15f, 210, 204, 204);

  glBegin(GL_POLYGON); // thrust flame
  glColor3ub(244, 143, 4);
  glVertex2f(5.86f, 6.44f);
  glColor3ub(250, 239, 88);
  glVertex2f(5.93f, 6.47f);
  glVertex2f(6.05f, 6.53f);
  glVertex2f(6.22f, 6.56f);
  glVertex2f(6.3f, 6.55f);
  glVertex2f(6.18f, 6.47f);
  glVertex2f(6.12f, 6.43f);
  glVertex2f(6.22f, 6.42f);
  glVertex2f(6.33f, 6.37f);
  glVertex2f(6.41f, 6.28f);
  glVertex2f(6.32f, 6.25f);
  glVertex2f(6.18f, 6.24f);
  glVertex2f(6.08f, 6.23f);
  glVertex2f(6.17f, 6.18f);
  glVertex2f(6.27f, 6.16f);
  glVertex2f(6.21f, 6.13f);
  glVertex2f(6.13f, 6.12f);
  glColor3ub(244, 143, 4);
  glVertex2f(6.01f, 6.12f);
  glVertex2f(5.86f, 6.22f);
  glEnd();
  glPopMatrix();
}

// ============================================================================
// MEMBER 3 (Pranjoy): BOTTOM-LEFT - VILLAGE, WATER & BOATS
// Parts: Waterfall & Bubbles, Left Shore, 2 Houses, Wind Turbine,
//        River, 2 Ships with Reflections
// ============================================================================

// Pranjoy variables
GLfloat windowR = 250.0f, windowG = 240.0f, windowB = 40.0f;
GLfloat waterfallY = 0.0f;
int waterfallFlag = 1;
GLfloat bubbleY = 0.0f;
bool bubbleUp = true;
GLfloat turbineAngle = 0.0f;
bool turbineRotating = true;
GLfloat shipX = 0.0f, shipY = 0.0f, shipScale = 1.5f;
int shipFlag = 1;

void drawWindTurbine(float x, float y) {
  glPushMatrix();
  glTranslatef(x, y, 0.0f);

  // Tower body
  glColor3ub(51, 25, 0);
  glBegin(GL_POLYGON);
  glVertex2f(-0.15f, -0.8f);
  glVertex2f(0.15f, -0.8f);
  glVertex2f(0.10f, 0.0f);
  glVertex2f(-0.10f, 0.0f);
  glEnd();

  // Rotating blades
  glPushMatrix();
  glRotatef(turbineAngle, 0.0f, 0.0f, 1.0f);
  glColor3ub(204, 102, 0);

  glBegin(GL_TRIANGLES);
  glVertex2f(0.0f, 0.0f);
  glVertex2f(0.12f, 0.55f);
  glVertex2f(0.25f, 0.15f);

  glVertex2f(0.0f, 0.0f);
  glVertex2f(-0.55f, 0.12f);
  glVertex2f(-0.15f, 0.25f);

  glVertex2f(0.0f, 0.0f);
  glVertex2f(-0.12f, -0.55f);
  glVertex2f(-0.25f, -0.15f);

  glVertex2f(0.0f, 0.0f);
  glVertex2f(0.55f, -0.12f);
  glVertex2f(0.15f, -0.25f);
  glEnd();

  glPopMatrix();
  glPopMatrix();
}

void drawHouse(GLfloat tx, GLfloat ty, bool isNight) {
  glPushMatrix();
  glTranslatef(tx, ty, 0);

  // Roof
  glBegin(GL_POLYGON);
  setColor(isNight, 6, 20, 46, 145, 58, 36);
  glVertex2f(0.26f, 2.47f);
  glVertex2f(0.4f, 2.7f);
  glVertex2f(1.0f, 2.7f);
  glVertex2f(1.2f, 2.4f);
  glVertex2f(0.6f, 2.4f);
  glEnd();

  // Left wall
  glBegin(GL_POLYGON);
  setColor(isNight, 60, 68, 78, 212, 182, 148);
  glVertex2f(0.26f, 2.4f);
  glVertex2f(0.4f, 2.6f);
  glVertex2f(0.6f, 2.4f);
  glVertex2f(0.6f, 2.0f);
  glVertex2f(0.26f, 2.1f);
  glEnd();

  // Right wall
  glBegin(GL_QUADS);
  setColor(isNight, 60, 68, 78, 186, 152, 118);
  glVertex2f(0.6f, 2.4f);
  glVertex2f(0.6f, 2.0f);
  glVertex2f(1.19f, 2.1f);
  glVertex2f(1.19f, 2.4f);
  glEnd();

  // Windows & lights (glowing warm yellow at night when lightOn is true)
  glEnable(GL_BLEND);
  glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

  if (isNight)
    glColor4ub(windowR, windowG, windowB, 140);
  else
    glColor4ub(135, 190, 225, 220);

  glBegin(GL_QUADS);
  glVertex2f(0.426f, 2.498f);
  glVertex2f(0.362f, 2.498f);
  glVertex2f(0.36f, 2.416f);
  glVertex2f(0.426f, 2.416f);

  glVertex2f(0.35f, 2.35f);
  glVertex2f(0.442f, 2.348f);
  glVertex2f(0.444f, 2.22f);
  glVertex2f(0.35f, 2.219f);

  glVertex2f(0.9f, 2.6f);
  glVertex2f(0.899f, 2.475f);
  glVertex2f(1.001f, 2.481f);
  glVertex2f(1.0f, 2.6f);

  glVertex2f(0.959f, 2.342f);
  glVertex2f(0.961f, 2.198f);
  glVertex2f(1.075f, 2.205f);
  glVertex2f(1.074f, 2.346f);

  glVertex2f(0.784f, 2.198f);
  glVertex2f(0.784f, 2.332f);
  glVertex2f(0.693f, 2.329f);
  glVertex2f(0.693f, 2.194f);
  glEnd();

  // Ground light spill at night only
  if (isNight) {
    glBegin(GL_QUADS);
    glColor4ub(windowR, windowG, windowB, 100);
    glVertex2f(0.806f, 1.958f);
    glVertex2f(0.916f, 1.988f);
    glVertex2f(1.1f, 1.9f);
    glVertex2f(0.981f, 1.86f);

    glVertex2f(1.043f, 2.003f);
    glVertex2f(1.144f, 2.021f);
    glVertex2f(1.409f, 1.959f);
    glVertex2f(1.259f, 1.915f);
    glEnd();
  }

  glDisable(GL_BLEND);
  glPopMatrix();
}

void drawShip(GLfloat tx, GLfloat ty, bool isNight) {
  glPushMatrix();
  glTranslatef(tx, ty, 0);

  glBegin(GL_POLYGON); // hull
  setColor(isNight, 42, 34, 31, 76, 46, 13);
  glVertex2f(2.7f, 0.9f);
  glVertex2f(2.9f, 0.6f);
  glVertex2f(3.1f, 0.6f);
  glVertex2f(3.4f, 0.6f);
  glVertex2f(3.7f, 0.7f);
  glVertex2f(3.9f, 1.0f);
  glVertex2f(3.6f, 1.0f);
  glVertex2f(3.2f, 0.9f);
  glEnd();

  glBegin(GL_TRIANGLES); // sail
  setColor(isNight, 108, 102, 98, 230, 224, 220);
  glVertex2f(3.261f, 2.02f);
  glVertex2f(2.883f, 1.0f);
  glVertex2f(3.722f, 1.135f);
  glEnd();

  glBegin(GL_QUADS); // deck detail
  setColor(isNight, 8, 15, 17, 67, 48, 25);
  glVertex2f(2.922f, 0.88f);
  glVertex2f(3.078f, 0.835f);
  glVertex2f(3.687f, 0.929f);
  glVertex2f(3.592f, 0.974f);
  glEnd();

  glBegin(GL_TRIANGLES);
  setColor(isNight, 24, 25, 23, 103, 56, 9);
  glVertex2f(2.726f, 0.866f);
  glVertex2f(3.03f, 0.816f);
  glVertex2f(2.895f, 0.614f);
  glEnd();

  glBegin(GL_QUADS);
  setColor(isNight, 42, 34, 31, 71, 45, 16);
  glVertex2f(3.926f, 1.009f);
  glVertex2f(3.03f, 0.816f);
  glVertex2f(2.895f, 0.614f);
  glVertex2f(3.735f, 0.699f);

  // mast
  glColor3ub(60, 40, 20);
  glVertex2f(3.323f, 0.864f);
  glVertex2f(3.254f, 0.865f);
  glVertex2f(3.312f, 2.021f);
  glVertex2f(3.261f, 2.021f);
  glEnd();

  glPopMatrix();
}

void drawWaterfallAndBubbles() {
  glBegin(GL_POLYGON);
  glColor3ub(73, 146, 197);
  glVertex2f(2.422f, 4.3f);
  glVertex2f(2.512f, 3.775f);
  glVertex2f(2.548f, 3.206f);
  glVertex2f(2.6f, 2.675f);
  glVertex2f(2.627f, 2.263f);
  glVertex2f(3.196f, 2.275f);
  glVertex2f(3.196f, 2.361f);
  glVertex2f(3.182f, 2.481f);
  glVertex2f(3.169f, 2.602f);
  glVertex2f(3.16f, 2.765f);
  glVertex2f(3.134f, 2.958f);
  glVertex2f(3.11f, 3.136f);
  glVertex2f(3.061f, 3.438f);
  glVertex2f(2.991f, 3.735f);
  glVertex2f(2.95f, 3.95f);
  glVertex2f(2.902f, 4.057f);
  glVertex2f(2.848f, 4.19f);
  glEnd();

  glPushMatrix();
  glTranslatef(0, waterfallY, 0);
  glBegin(GL_LINES);
  glColor3ub(255, 255, 255);
  glVertex2f(2.63f, 3.82f);
  glVertex2f(2.72f, 3.19f);
  glVertex2f(2.83f, 3.79f);
  glVertex2f(2.85f, 3.54f);
  glVertex2f(2.73f, 2.87f);
  glVertex2f(2.73f, 2.58f);
  glVertex2f(2.96f, 3.15f);
  glVertex2f(2.94f, 2.76f);
  glEnd();
  glPopMatrix();

  glPushMatrix();
  glTranslatef(0, bubbleY, 0);
  drawCircle(2.87f, 2.45f, 0.12f, 63, 97, 134);
  drawCircle(2.87f, 2.45f, 0.09f, 50, 96, 146);
  drawCircle(2.7f, 2.43f, 0.1f, 63, 97, 134);
  drawCircle(2.7f, 2.43f, 0.09f, 50, 96, 146);
  drawCircle(3.0f, 2.45f, 0.1f, 63, 97, 134);
  drawCircle(3.0f, 2.4f, 0.1f, 50, 96, 146);
  drawCircle(3.17f, 2.41f, 0.14f, 63, 97, 134);
  drawCircle(3.17f, 2.41f, 0.1f, 50, 96, 146);
  glPopMatrix();
}

void drawVillageAndShore(bool isNight) {
  // House land (left shore)
  glBegin(GL_POLYGON);
  setColor(isNight, 9, 27, 24, 88, 129, 37);
  glVertex2f(3.0f, 1.9f);
  glVertex2f(2.8f, 2.0f);
  glVertex2f(2.1f, 2.3f);
  glVertex2f(1.2f, 2.3f);
  glVertex2f(0.0f, 2.2f);
  glVertex2f(0.0f, 1.3f);
  glVertex2f(1.6f, 1.5f);
  glVertex2f(1.4f, 1.7f);
  glEnd();

  glBegin(GL_QUADS);
  setColor(isNight, 5, 11, 21, 64, 64, 64);
  glVertex2f(0.0f, 1.5f);
  glVertex2f(0.0f, 1.3f);
  glVertex2f(1.6f, 1.5f);
  glVertex2f(1.1f, 1.7f);
  glVertex2f(1.1f, 1.7f);
  glVertex2f(3.0f, 1.9f);
  glVertex2f(2.7f, 2.1f);
  glVertex2f(1.0f, 1.9f);
  glEnd();

  // TWO HOUSES in BOTH Day & Night (exact same coordinates!)
  drawHouse(0.0f, 0.0f, isNight);
  drawHouse(1.0f, 0.1f, isNight);

  // WIND TURBINE in BOTH Day & Night (left shore)
  drawWindTurbine(0.30f, 2.55f);
}

void drawRiver(bool isNight) {
  glBegin(GL_POLYGON);
  setColor(isNight, 44, 109, 162, 46, 119, 169);
  glVertex2f(2.96f, 1.89f);
  glVertex2f(1.6f, 1.51f);
  glVertex2f(0.0f, 1.3f);
  glVertex2f(0.0f, 0.0f);
  glVertex2f(4.9f, 0.0f);
  glVertex2f(5.9f, 0.5f);
  glVertex2f(6.0f, 0.7f);
  glVertex2f(6.1f, 0.8f);
  glVertex2f(6.2f, 0.9f);
  glVertex2f(6.4f, 1.0f);
  glVertex2f(6.6f, 1.9f);
  glVertex2f(7.0f, 2.1f);
  glVertex2f(8.5f, 2.3f);
  glVertex2f(7.4f, 2.4f);
  glVertex2f(7.7f, 2.6f);
  glVertex2f(6.4f, 2.7f);
  glVertex2f(6.7f, 2.9f);
  glVertex2f(6.3f, 2.9f);
  glVertex2f(6.0f, 2.7f);
  glVertex2f(5.4f, 2.7f);
  glVertex2f(5.6f, 2.6f);
  glVertex2f(5.0f, 2.5f);
  glVertex2f(4.5f, 2.4f);
  glVertex2f(4.0f, 2.4f);
  glVertex2f(4.1f, 2.3f);
  glVertex2f(3.7f, 2.3f);
  glVertex2f(3.6f, 2.4f);
  glVertex2f(3.2f, 2.3f);
  glVertex2f(3.0f, 2.4f);
  glVertex2f(2.6f, 2.4f);
  glVertex2f(2.5f, 2.3f);
  glVertex2f(2.17f, 2.28f);
  glVertex2f(2.8f, 2.0f);
  glVertex2f(3.0f, 1.9f);
  glVertex2f(1.12f, 1.7f);
  glVertex2f(1.6f, 1.5f);
  glEnd();
}

void drawShips(bool isNight) {
  glPushMatrix();
  glTranslatef(shipX, shipY, 0);
  glScalef(shipScale, shipScale, 1);
  drawShip(-3.0f, -0.7f, isNight);
  glPopMatrix();

  drawShip(1.4f, -0.3f, isNight);
}

// ============================================================================
// MEMBER 4 (Rayeen): BOTTOM-RIGHT - CAMPSITE CLIFF & BIG TREE
// Parts: Right Hill & Cliff Shading, Big Tree (Trunk, Branches, Canopy),
//        Tent + Night Light + Floating Zzz, 2 Lanterns, 4 Fences
// ============================================================================

// Rayeen variables
bool sleepingFlag = true;
GLfloat sleepX = 0.0f, sleepY = 0.0f, sleepScale = 1.0f;

void drawFence(GLfloat tx, GLfloat ty) {
  glPushMatrix();
  glTranslatef(tx, ty, 0);
  glColor3ub(69, 45, 10);

  glBegin(GL_QUADS); // across top
  glVertex2f(9.4f, 2.6f);
  glVertex2f(9.4f, 2.5f);
  glVertex2f(10.3f, 2.6f);
  glVertex2f(10.3f, 2.7f);

  // across bottom
  glVertex2f(9.4f, 2.3f);
  glVertex2f(9.4f, 2.2f);
  glVertex2f(10.3f, 2.3f);
  glVertex2f(10.3f, 2.4f);

  // left front
  glVertex2f(9.55f, 2.7f);
  glVertex2f(9.55f, 2.11f);
  glVertex2f(9.64f, 2.13f);
  glVertex2f(9.63f, 2.71f);

  // left side
  glVertex2f(9.55f, 2.7f);
  glVertex2f(9.49f, 2.72f);
  glVertex2f(9.5f, 2.11f);
  glVertex2f(9.55f, 2.11f);

  // left top
  glVertex2f(9.63f, 2.71f);
  glVertex2f(9.57f, 2.73f);
  glVertex2f(9.49f, 2.72f);
  glVertex2f(9.55f, 2.7f);

  // right front
  glVertex2f(10.36f, 2.81f);
  glVertex2f(10.27f, 2.8f);
  glVertex2f(10.27f, 2.23f);
  glVertex2f(10.35f, 2.23f);

  // right left side
  glVertex2f(10.27f, 2.8f);
  glVertex2f(10.23f, 2.81f);
  glVertex2f(10.22f, 2.22f);
  glVertex2f(10.27f, 2.23f);

  // right top
  glVertex2f(10.36f, 2.81f);
  glVertex2f(10.29f, 2.82f);
  glVertex2f(10.23f, 2.81f);
  glVertex2f(10.27f, 2.8f);
  glEnd();

  glPopMatrix();
}

void drawLantern(GLfloat tx, GLfloat ty, bool isNight) {
  glPushMatrix();
  glTranslatef(tx, ty, 0);

  glBegin(GL_POLYGON);
  glColor3ub(132, 99, 54);
  glVertex2f(12.8f, 0.4f);
  glVertex2f(12.8f, 0.2f);
  glVertex2f(13.1f, 0.1f);
  glVertex2f(13.1f, 0.3f);
  glEnd();

  glBegin(GL_POLYGON);
  glColor3ub(105, 60, 11);
  glVertex2f(13.1f, 0.3f);
  glVertex2f(13.1f, 0.1f);
  glVertex2f(13.5f, 0.2f);
  glVertex2f(13.5f, 0.4f);
  glEnd();

  glBegin(GL_POLYGON);
  glColor3ub(85, 71, 39);
  glVertex2f(13.469f, 0.354f);
  glVertex2f(13.339f, 0.386f);
  glVertex2f(13.115f, 0.313f);
  glVertex2f(13.112f, 0.262f);
  glEnd();

  glBegin(GL_POLYGON);
  glColor3ub(157, 111, 60);
  glVertex2f(13.112f, 0.262f);
  glVertex2f(13.115f, 0.313f);
  glVertex2f(12.876f, 0.364f);
  glVertex2f(12.754f, 0.359f);
  glEnd();

  glBegin(GL_POLYGON);
  glColor3ub(107, 61, 11);
  glVertex2f(13.115f, 0.313f);
  glVertex2f(13.105f, 0.84f);
  glVertex2f(12.9f, 0.9f);
  glVertex2f(12.876f, 0.364f);
  glEnd();

  glBegin(GL_POLYGON);
  glColor3ub(52, 34, 8);
  glVertex2f(13.339f, 0.386f);
  glVertex2f(13.347f, 0.895f);
  glVertex2f(13.105f, 0.84f);
  glVertex2f(13.115f, 0.313f);
  glEnd();

  glBegin(GL_QUADS);
  glColor3ub(108, 63, 11);
  glVertex2f(12.9f, 0.89f);
  glVertex2f(12.88f, 0.36f);
  glVertex2f(13.12f, 0.31f);
  glVertex2f(13.11f, 0.84f);

  glColor3ub(69, 45, 10);
  glVertex2f(13.11f, 0.84f);
  glVertex2f(13.12f, 0.31f);
  glVertex2f(13.35f, 0.37f);
  glVertex2f(13.34f, 0.9f);

  glVertex2f(12.75f, 1.02f);
  glVertex2f(12.75f, 0.93f);
  glVertex2f(13.11f, 0.84f);
  glVertex2f(13.12f, 0.93f);

  glVertex2f(13.47f, 1.0f);
  glVertex2f(13.12f, 0.93f);
  glVertex2f(13.11f, 0.84f);
  glVertex2f(13.48f, 0.93f);

  glVertex2f(12.77f, 1.61f);
  glVertex2f(12.85f, 1.04f);
  glVertex2f(13.12f, 0.97f);
  glVertex2f(13.13f, 1.54f);

  glVertex2f(13.13f, 1.54f);
  glVertex2f(13.12f, 0.97f);
  glVertex2f(13.39f, 1.04f);
  glVertex2f(13.48f, 1.61f);

  // Glass panes: glowing when lightOn is true, dim when off
  if (lightOn)
    glColor3ub(245, 215, 97);
  else
    setColor(isNight, 75, 70, 62, 185, 215, 232);
  glVertex2f(12.82f, 1.56f);
  glVertex2f(12.89f, 1.08f);
  glVertex2f(13.08f, 1.04f);
  glVertex2f(13.08f, 1.51f);

  if (lightOn)
    glColor3ub(232, 153, 33);
  else
    setColor(isNight, 60, 56, 50, 160, 195, 215);
  glVertex2f(13.17f, 1.51f);
  glVertex2f(13.17f, 1.04f);
  glVertex2f(13.35f, 1.07f);
  glVertex2f(13.4f, 1.55f);

  glColor3ub(69, 45, 10);
  glVertex2f(12.67f, 1.71f);
  glVertex2f(12.67f, 1.64f);
  glVertex2f(13.13f, 1.54f);
  glVertex2f(13.12f, 1.6f);

  glColor3ub(92, 58, 14);
  glVertex2f(13.12f, 1.6f);
  glVertex2f(13.13f, 1.54f);
  glVertex2f(13.59f, 1.64f);
  glVertex2f(13.59f, 1.71f);
  glEnd();

  glBegin(GL_TRIANGLES);
  glColor3ub(108, 66, 16);
  glVertex2f(13.13f, 2.07f);
  glVertex2f(12.67f, 1.71f);
  glVertex2f(13.12f, 1.6f);

  glColor3ub(62, 38, 12);
  glVertex2f(13.13f, 2.07f);
  glVertex2f(13.12f, 1.6f);
  glVertex2f(13.59f, 1.71f);
  glEnd();

  glPopMatrix();
}

void drawTentLightShadow() {
  glPushMatrix();
  if (lightOn) {
    glBegin(GL_TRIANGLES);
    glColor3ub(117, 92, 30);
    glVertex2f(9.48579f, 1.72371f);
    glColor3ub(51, 55, 37);
    glVertex2f(9.35787f, 1.30768f);
    glColor3ub(117, 92, 30);
    glVertex2f(10.035f, 1.586f);
    glEnd();
  }
  glPopMatrix();
}

void drawTent(GLfloat tx, GLfloat ty, GLfloat scale) {
  glPushMatrix();
  glTranslatef(tx, ty, 0);
  glScalef(scale, scale, 1);

  // left_bottom_face
  glBegin(GL_POLYGON);
  glColor3ub(20, 46, 66);
  glVertex2f(10.38f, 1.739f);
  glVertex2f(10.424f, 1.486f);
  glVertex2f(11.574f, 1.77f);
  glVertex2f(11.522f, 1.976f);
  glEnd();

  // right_ceil
  glBegin(GL_POLYGON);
  glColor3ub(18, 2, 15);
  glVertex2f(9.755f, 2.968f);
  glVertex2f(10.44743f, 1.64051f);
  glVertex2f(11.612f, 1.949f);
  glVertex2f(10.96f, 3.031f);
  glEnd();

  // front
  glBegin(GL_POLYGON);
  glColor3ub(33, 73, 108);
  glVertex2f(9.75078f, 2.96649f);
  glVertex2f(9.22131f, 1.94384f);
  glVertex2f(9.21321f, 1.75355f);
  glVertex2f(9.48579f, 1.72371f);
  glVertex2f(9.74612f, 2.60507f);
  glVertex2f(10.035f, 1.586f);
  glVertex2f(10.42384f, 1.48604f);
  glVertex2f(10.38042f, 1.73943f);
  glEnd();

  // entry
  glBegin(GL_POLYGON);
  glColor3ub(171, 120, 37);
  glVertex2f(9.48579f, 1.72371f);
  glVertex2f(9.74612f, 2.60507f);
  glVertex2f(10.035f, 1.586f);
  glEnd();

  glPopMatrix();
}

void drawSleepZ(GLfloat tx, GLfloat ty, GLfloat scale) {
  glPushMatrix();
  glTranslatef(tx, ty, 0);
  glScalef(scale, scale, 1);
  glLineWidth(5);
  glColor3ub(192, 197, 204);
  glBegin(GL_LINES);
  glVertex2f(9.94652f, 3.2856f);
  glVertex2f(10.07417f, 3.2856f);
  glVertex2f(10.07417f, 3.2856f);
  glVertex2f(9.96289f, 3.1416f);
  glVertex2f(9.96289f, 3.1416f);
  glVertex2f(10.0889f, 3.13996f);
  glEnd();
  glLineWidth(1);
  glPopMatrix();
}

void drawTreeTrunkAndBranches() {
  glColor3ub(108, 60, 14);

  // Main trunk
  glBegin(GL_POLYGON);
  glVertex2f(12.5f, 3.1f);
  glVertex2f(12.4f, 2.5f);
  glVertex2f(13.3f, 2.6f);
  glVertex2f(13.2f, 2.8f);
  glVertex2f(13.1f, 3.1f);
  glVertex2f(13.0f, 3.4f);
  glVertex2f(13.0f, 3.8f);
  glVertex2f(12.9f, 4.0f);
  glVertex2f(12.8f, 4.3f);
  glVertex2f(12.7f, 4.8f);
  glVertex2f(12.6f, 5.1f);
  glVertex2f(12.6f, 5.5f);
  glVertex2f(12.5f, 5.7f);
  glVertex2f(12.5f, 5.9f);
  glVertex2f(12.5f, 6.1f);
  glVertex2f(12.5f, 6.7f);
  glVertex2f(12.4f, 6.3f);
  glVertex2f(12.1f, 6.6f);
  glVertex2f(12.4f, 6.1f);
  glVertex2f(12.3f, 5.4f);
  glVertex2f(12.4f, 5.1f);
  glVertex2f(12.4f, 4.8f);
  glVertex2f(12.4f, 4.3f);
  glVertex2f(12.5f, 3.9f);
  glVertex2f(12.5f, 3.4f);
  glEnd();

  // Right bottom branch
  glBegin(GL_POLYGON);
  glVertex2f(12.9f, 4.0f);
  glVertex2f(13.0f, 4.2f);
  glVertex2f(13.2f, 4.5f);
  glVertex2f(13.2f, 4.7f);
  glVertex2f(13.6f, 5.1f);
  glVertex2f(13.4f, 4.9f);
  glVertex2f(13.2f, 4.8f);
  glVertex2f(13.3f, 5.0f);
  glVertex2f(13.3f, 5.2f);
  glVertex2f(13.4f, 5.3f);
  glVertex2f(13.2f, 4.9f);
  glVertex2f(13.1f, 4.6f);
  glVertex2f(12.8f, 4.3f);
  glEnd();

  // Right mid branch
  glBegin(GL_POLYGON);
  glVertex2f(12.7f, 4.8f);
  glVertex2f(12.8f, 5.0f);
  glVertex2f(12.8f, 5.2f);
  glVertex2f(13.3f, 5.6f);
  glVertex2f(13.4f, 5.7f);
  glVertex2f(13.1f, 5.5f);
  glVertex2f(12.9f, 5.4f);
  glVertex2f(13.1f, 5.8f);
  glVertex2f(12.9f, 5.5f);
  glVertex2f(12.8f, 5.3f);
  glVertex2f(12.6f, 5.1f);
  glEnd();

  // Right top branch
  glBegin(GL_POLYGON);
  glVertex2f(12.5f, 5.7f);
  glVertex2f(12.7f, 6.1f);
  glVertex2f(12.9f, 6.5f);
  glVertex2f(12.7f, 6.2f);
  glVertex2f(12.5f, 5.9f);
  glEnd();

  // Left mid branch
  glBegin(GL_POLYGON);
  glVertex2f(12.3f, 5.4f);
  glVertex2f(12.1f, 5.6f);
  glVertex2f(11.8f, 5.9f);
  glVertex2f(11.5f, 6.1f);
  glVertex2f(11.9f, 5.7f);
  glVertex2f(12.4f, 5.1f);
  glEnd();

  // Left bottom branch
  glBegin(GL_POLYGON);
  glVertex2f(12.4f, 4.7f);
  glVertex2f(12.2f, 4.8f);
  glVertex2f(12.0f, 5.0f);
  glVertex2f(11.9f, 5.3f);
  glVertex2f(11.8f, 5.4f);
  glVertex2f(11.7f, 5.5f);
  glVertex2f(11.9f, 5.1f);
  glVertex2f(11.5f, 5.3f);
  glVertex2f(11.2f, 5.4f);
  glVertex2f(11.6f, 5.2f);
  glVertex2f(11.9f, 5.0f);
  glVertex2f(12.0f, 4.9f);
  glVertex2f(12.1f, 4.7f);
  glVertex2f(12.4f, 4.3f);
  glEnd();
}

void drawTreeLeaves() {
  drawCircle(11.2f, 5.6f, 0.9f, 0, 66, 53);
  drawCircle(11.3f, 5.6f, 0.9f, 0, 117, 94);
  drawCircle(11.4f, 5.6f, 0.9f, 0, 66, 53);

  drawCircle(12.4f, 6.8f, 1.2f, 0, 66, 53);
  drawCircle(12.45f, 6.8f, 1.2f, 0, 117, 94);
  drawCircle(12.5f, 6.8f, 1.2f, 0, 66, 53);

  drawCircle(13.6f, 7.0f, 0.8f, 0, 66, 53);
  drawCircle(13.63f, 7.0f, 0.8f, 0, 117, 94);
  drawCircle(13.67f, 7.0f, 0.8f, 0, 66, 53);

  drawCircle(13.4f, 5.8f, 0.9f, 0, 66, 53);
  drawCircle(13.4f, 5.9f, 0.9f, 0, 117, 94);
  drawCircle(13.4f, 5.95f, 0.9f, 0, 66, 53);

  drawCircle(12.4f, 4.98f, 0.48f, 0, 66, 53);
  drawCircle(12.4f, 5.0f, 0.48f, 0, 117, 94);
  drawCircle(12.4f, 5.02f, 0.48f, 0, 66, 53);

  drawCircle(12.2f, 5.52f, 0.4f, 0, 66, 53);
  drawCircle(12.2f, 5.55f, 0.4f, 0, 117, 94);
  drawCircle(12.2f, 5.57f, 0.4f, 0, 66, 53);

  drawCircle(11.1f, 6.7f, 0.8f, 0, 66, 53);
  drawCircle(11.14f, 6.74f, 0.8f, 0, 117, 94);
  drawCircle(11.2f, 6.8f, 0.8f, 0, 66, 53);
}

void drawRightHillAndTree(bool isNight) {
  // Right-hill foreground ground (Rain_display grass color)
  glBegin(GL_POLYGON);
  glColor3ub(23, 40, 30);
  glVertex2f(14.0f, 0.0f);
  glColor3ub(55, 65, 37);
  glVertex2f(14.0f, 2.7f);
  glVertex2f(12.4f, 2.5f);
  glVertex2f(10.8f, 2.7f);
  glColor3ub(23, 40, 30);
  glVertex2f(9.0f, 2.3f);
  glVertex2f(8.5f, 2.3f);
  glVertex2f(7.7f, 2.2f);
  glVertex2f(7.6f, 2.2f);
  glVertex2f(7.4f, 2.3f);
  glVertex2f(7.3f, 2.3f);
  glVertex2f(7.1f, 2.2f);
  glVertex2f(7.0f, 2.1f);
  glVertex2f(6.6f, 1.9f);
  glVertex2f(7.0f, 0.0f);
  glEnd();

  glBegin(GL_POLYGON); // bottom left slope
  setColor(isNight, 19, 39, 14, 95, 133, 31);
  glVertex2f(4.9f, 0.0f);
  glVertex2f(7.0f, 0.0f);
  glVertex2f(8.7f, 0.8f);
  glVertex2f(8.99f, 0.9f);
  glVertex2f(9.2f, 0.9f);
  glVertex2f(8.9f, 1.1f);
  glVertex2f(8.6f, 1.2f);
  glVertex2f(8.2f, 1.3f);
  glVertex2f(7.7f, 1.5f);
  glVertex2f(7.3f, 1.6f);
  glVertex2f(6.9f, 1.8f);
  glVertex2f(6.6f, 1.9f);
  glVertex2f(6.4f, 1.0f);
  glVertex2f(6.3f, 1.0f);
  glVertex2f(5.9f, 0.5f);
  glEnd();

  // Cliff face shading details
  glBegin(GL_POLYGON);
  setColor(isNight, 28, 31, 38, 135, 111, 87);
  glVertex2f(6.6f, 1.9f);
  glVertex2f(6.9f, 1.8f);
  glVertex2f(6.6f, 0.6f);
  glVertex2f(6.35f, 0.7f);
  glEnd();

  glBegin(GL_POLYGON);
  setColor(isNight, 12, 14, 17, 76, 62, 51);
  glVertex2f(6.9f, 1.8f);
  glVertex2f(6.6f, 0.6f);
  glVertex2f(7.0f, 0.4f);
  glVertex2f(7.3f, 1.6f);
  glEnd();

  glBegin(GL_POLYGON);
  setColor(isNight, 28, 31, 38, 122, 111, 91);
  glVertex2f(7.3f, 1.6f);
  glVertex2f(7.0f, 0.4f);
  glVertex2f(7.3f, 0.2f);
  glVertex2f(7.8f, 1.5f);
  glEnd();

  glBegin(GL_POLYGON);
  setColor(isNight, 12, 14, 17, 76, 62, 51);
  glVertex2f(7.8f, 1.5f);
  glVertex2f(8.2f, 1.3f);
  glVertex2f(8.0f, 0.3f);
  glVertex2f(7.3f, 0.2f);
  glEnd();

  glBegin(GL_POLYGON);
  setColor(isNight, 28, 31, 38, 122, 111, 91);
  glVertex2f(8.2f, 1.3f);
  glVertex2f(8.0f, 0.3f);
  glVertex2f(8.3f, 0.5f);
  glVertex2f(8.6f, 1.2f);
  glEnd();

  glBegin(GL_POLYGON);
  setColor(isNight, 12, 14, 17, 76, 62, 51);
  glVertex2f(8.6f, 1.2f);
  glVertex2f(8.9f, 1.1f);
  glVertex2f(8.8f, 0.8f);
  glVertex2f(8.3f, 0.5f);
  glEnd();

  // Main Tree (same green tree in BOTH Day & Night)
  drawTreeTrunkAndBranches();
  drawTreeLeaves();
}

void drawCampsiteProps(bool isNight) {
  // Fences
  drawFence(0.0f, 0.1f);
  drawFence(-0.95f, -0.1f);
  drawFence(0.95f, 0.17f);
  drawFence(1.9f, 0.15f);

  // Tent + night light + floating Zzz (Night Mode only)
  drawTent(0.0f, 0.0f, 1.0f);
  if (isNight) {
    drawTentLightShadow();
    glPushMatrix();
    glTranslatef(sleepX, sleepY, 0);
    glScalef(sleepScale, sleepScale, 1);
    drawSleepZ(0.0f, 0.0f, 1.0f);
    drawSleepZ(0.2f, 0.2f, 1.0f);
    drawSleepZ(0.4f, 0.4f, 1.0f);
    glPopMatrix();
  }

  // Lanterns
  drawLantern(0.0f, 0.0f, isNight);
  drawLantern(-5.2f, 1.5f, isNight);
}

// ============================================================================
// MIXED / SHARED CODE (COMBINES MULTIPLE MEMBERS)
// ============================================================================

// Mixed (Pranjoy & Rayeen): controls Rayeen lantern light cones +
// Pranjoy house window glow colors
void drawLanternLights(bool isNight) {
  if (lightOn) {
    windowR = 250.0f;
    windowG = 240.0f;
    windowB = 40.0f;
  } else {
    windowR = 0.0f;
    windowG = 0.0f;
    windowB = 0.0f;
  }
}

// Mixed (Mahin, Pranjoy & Rayeen): draws landscape layers in exact depth order
void drawLandscape(bool isNight) {
  // MEMBER 2 (Mahin): Background mountains & hills
  drawMountainsAndBackHills(isNight);

  // MEMBER 3 (Pranjoy): Waterfall stream & bubbles
  drawWaterfallAndBubbles();

  // MEMBER 4 (Rayeen): Right hill foreground, cliff & big tree
  drawRightHillAndTree(isNight);

  // MEMBER 3 (Pranjoy): Left shore, 2 houses & wind turbine
  drawVillageAndShore(isNight);

  // MEMBER 4 (Rayeen): Lantern light cones & shared night window color
  drawLanternLights(isNight);

  // MEMBER 3 (Pranjoy): River
  drawRiver(isNight);

  // MEMBER 4 (Rayeen): Rocks, fences, tent, butterfly, windwheel, flowers &
  // lanterns
  drawCampsiteProps(isNight);

  // MEMBER 3 (Pranjoy): Ships on the river
  drawShips(isNight);

  // MEMBER 2 (Mahin): Small background pine trees
  drawBackTrees(isNight);
}

void display() {
  glClear(GL_COLOR_BUFFER_BIT);
  glMatrixMode(GL_MODELVIEW);
  glLoadIdentity();

  if (scene == 1) {
    drawDaySky(); // Sarita
    drawLandscape(false);
  } else if (scene == 2) {
    drawNightSky(); // Sarita
    drawLandscape(true);
  }

  glutSwapBuffers();
}

void reshape(int w, int h) {
  glViewport(0, 0, w, h);
  glMatrixMode(GL_PROJECTION);
  glLoadIdentity();
  gluOrtho2D(0.0, 14.0, 0.0, 7.87);
  glMatrixMode(GL_MODELVIEW);
}

void keyboard(unsigned char key, int x, int y) {
  switch (key) {
  case 27: // ESC to exit
    exit(0);
    break;
  case '1': // Day Mode
    PlaySound(NULL, NULL, 0);
    scene = 1;
    break;
  case '2': // Night Mode
    PlaySound(NULL, NULL, 0);
    scene = 2;
    break;
  case '8': // Sound: waterfall
    PlaySound("waterfall.wav", NULL, SND_FILENAME | SND_ASYNC | SND_LOOP);
    break;
  case '0': // Sound: stop
    PlaySound(NULL, NULL, 0);
    break;
  case 'f': // Lights off (Pranjoy & Rayeen)
    lightOn = false;
    break;
  case 'n': // Lights on (Pranjoy & Rayeen)
  case 'o':
    lightOn = true;
    break;
  case 's': // MEMBER 1 (Sarita): stop sun
    sunFlag = 0;
    break;
  case 'r': // MEMBER 1 (Sarita): move sun
    sunFlag = 1;
    break;
  case 'k': // MEMBER 1 (Sarita): stop kites
    kiteFlag = 0;
    break;
  case 'l': // MEMBER 1 (Sarita): move kites
    kiteFlag = 1;
    break;
  case 'a': // MEMBER 1 (Sarita): rocket forward
    rocketForward = true;
    rocketBackward = false;
    break;
  case 'd': // MEMBER 1 (Sarita): rocket backward
    rocketForward = false;
    rocketBackward = true;
    break;
  case 't': // MEMBER 3 (Pranjoy): start wind turbine
    turbineRotating = true;
    break;
  case 'p': // MEMBER 3 (Pranjoy): stop wind turbine
    turbineRotating = false;
    break;
  case 'b': // MEMBER 3 (Pranjoy): stop ship
    shipFlag = 0;
    break;
  case 'm': // MEMBER 3 (Pranjoy): move ship
    shipFlag = 1;
    break;
  case 'w': // MEMBER 3 (Pranjoy): stop / start waterfall
    if (waterfallFlag == 1)
      waterfallFlag = 0;
    else
      waterfallFlag = 1;
    break;
  case 'c': // MEMBER 1 (Sarita): stop / start clouds
    if (dayCloudFlag == 1) {
      dayCloudFlag = 0;
      nightCloudFlag = false;
    } else {
      dayCloudFlag = 1;
      nightCloudFlag = true;
    }
    break;
  }

  glutPostRedisplay();
}

void update(int value) {
  // Pranjoy animations (shared across Day & Night)
  if (waterfallFlag == 1) {
    waterfallY -= 0.04f;
    if (waterfallY <= -0.5f) {
      waterfallY = 0.0f;
    }

    if (bubbleUp) {
      bubbleY += 0.003f;
      if (bubbleY >= 0.03f) {
        bubbleUp = false;
      }
    } else {
      bubbleY -= 0.003f;
      if (bubbleY <= -0.03f) {
        bubbleUp = true;
      }
    }
  }

  if (turbineRotating) {
    turbineAngle += 2.0f;
    if (turbineAngle >= 360.0f) {
      turbineAngle = 0.0f;
    }
  }

  if (shipFlag) {
    shipY += 0.005f;
    shipX += 0.011f;
    shipScale -= 0.0019f;
    if (shipX >= 6.5f) {
      shipX = -1.5f;
      shipY = -0.7f;
      shipScale = 1.5f;
    }
  }

  // Rayeen animations (shared across Day & Night)
  if (sleepingFlag) {
    sleepX += 0.01f;
    sleepY += 0.02f;
    if (sleepY >= 1.8f) {
      sleepX = 0.0f;
      sleepY = 0.0f;
    }
  }

  // Sarita animations (Day sky)
  if (scene == 1) {
    if (sunFlag == 1) {
      sunX += 0.001f;
      if (sunX > 3.0f) {
        sunX = 0.0f;
      }
    }
    if (kiteFlag) {
      kiteY1 += 0.001f;
      kiteY2 += 0.001f;
      if (kiteY1 > 2.5f)
        kiteY1 = 0.0f;
      if (kiteY2 > 2.5f)
        kiteY2 = 0.0f;
    }
    if (dayCloudFlag) {
      dayCloudX1 += 0.001f;
      dayCloudX2 += 0.001f;
      if (dayCloudX1 > 4.0f)
        dayCloudX1 = 0.0f;
      if (dayCloudX2 > 4.0f)
        dayCloudX2 = 0.0f;
    }
  }
  // Sarita (Night sky) animations
  else if (scene == 2) {
    if (nightCloudFlag) {
      nightCloudX += 0.009f;
      if (nightCloudX >= 13.0f) {
        nightCloudX = -4.0f;
      }
    }
    if (rocketForward) {
      rocketAngle = 0;
      rocketX -= 0.01f;
      if (rocketX <= -6.5f) {
        rocketX = 13.9f;
      }
    }
    if (rocketBackward) {
      rocketAngle = -180;
      rocketX += 0.01f;
      if (rocketX >= 13.9f) {
        rocketX = -6.5f;
      }
    }
  }

  glutPostRedisplay();
  glutTimerFunc(16, update, 0);
}

int main(int argc, char **argv) {
  glutInit(&argc, argv);
  glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
  glutInitWindowSize(1200, 700);
  glutCreateWindow("Day and Night Scene - CG Project");
  glClearColor(1.0f, 1.0f, 1.0f, 1.0f);

  glutDisplayFunc(display);
  glutReshapeFunc(reshape);
  glutKeyboardFunc(keyboard);
  glutTimerFunc(16, update, 0);

  glutMainLoop();
  return 0;
}
