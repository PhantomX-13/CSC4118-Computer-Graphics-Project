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

// 1 = Day Mode, 2 = Night Mode
int scene = 1;

// ============================================================================
// SHARED & DAY/NIGHT ANIMATION VARIABLES
// ============================================================================

// Wind turbine (windmill)
GLfloat turbineAngle = 0.0f;
bool turbineRotating = true;

// Day sky: sun, clouds, kites
GLfloat sunX = 0.0f;
int sunFlag = 1;
GLfloat dayCloudX1 = 0.0f, dayCloudX2 = 0.0f;
int dayCloudFlag = 1;
GLfloat kiteY1 = 0.0f, kiteY2 = 0.0f;
int kiteFlag = 1;

// Night sky: moon, stars, dark cloud, rocket
GLfloat moonEyelidY = 0.0f;
int moonBlinkTimer = 0;
bool moonEyeFlag = true;
GLfloat starX1 = 0.0f, starY1 = 0.0f;
GLfloat starX2 = 0.0f, starY2 = 0.0f;
GLfloat nightCloudX = 0.0f;
bool nightCloudFlag = true;
GLfloat rocketX = 0.0f;
int rocketAngle = 0;
bool rocketForward = true, rocketBackward = false;

// Shared landscape animations: waterfall, bubbles, tree leaves, ships
GLfloat waterfallY = 0.0f;
int waterfallFlag = 1;
GLfloat bubbleY = 0.0f;
bool bubbleUp = true;
GLfloat leafShiftX = 0.0f, leafShiftY = 0.0f;
bool leafSwayFlag = true, leafMovingRight = false;
GLfloat shipX = 0.0f, shipY = 0.0f, shipScale = 1.5f;
int shipFlag = 1;

// Lights (houses, lanterns, tent light)
bool lightOn = true;
GLfloat windowR = 250.0f, windowG = 240.0f, windowB = 40.0f;

// Butterfly (Night Mode) & windwheel
GLfloat butterflyMoveX = 0.0f, butterflyMoveY = 0.0f, butterflyBobY = 0.0f;
bool butterflyBobUp = true, butterflyMoving = true;
GLfloat bladeAngle = 0.0f;
bool bladeOn = true;

// Tent sleeping Zzz animation
bool sleepingFlag = true;
GLfloat sleepX = 0.0f, sleepY = 0.0f, sleepScale = 1.0f;

// ============================================================================
// SHARED BASIC & OBJECT HELPER FUNCTIONS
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
  if (isNight)
    glColor3ub(6, 20, 46);
  else
    glColor3ub(145, 58, 36);
  glVertex2f(0.26f, 2.47f);
  glVertex2f(0.4f, 2.7f);
  glVertex2f(1.0f, 2.7f);
  glVertex2f(1.2f, 2.4f);
  glVertex2f(0.6f, 2.4f);
  glEnd();

  // Left wall
  glBegin(GL_POLYGON);
  if (isNight)
    glColor3ub(60, 68, 78);
  else
    glColor3ub(212, 182, 148);
  glVertex2f(0.26f, 2.4f);
  glVertex2f(0.4f, 2.6f);
  glVertex2f(0.6f, 2.4f);
  glVertex2f(0.6f, 2.0f);
  glVertex2f(0.26f, 2.1f);
  glEnd();

  // Right wall
  glBegin(GL_QUADS);
  if (isNight)
    glColor3ub(60, 68, 78);
  else
    glColor3ub(186, 152, 118);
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

void drawWalkingStone(GLfloat tx, GLfloat ty) {
  glPushMatrix();
  glTranslatef(tx, ty, 0);
  glBegin(GL_QUADS);
  glColor3ub(37, 69, 107);
  glVertex2f(10.504f, 0.891f);
  glVertex2f(10.819f, 0.745f);
  glVertex2f(11.745f, 0.895f);
  glVertex2f(11.395f, 1.026f);
  glEnd();

  glBegin(GL_POLYGON);
  glColor3ub(25, 37, 53);
  glVertex2f(10.504f, 0.891f);
  glVertex2f(10.819f, 0.745f);
  glVertex2f(10.819f, 0.627f);
  glVertex2f(10.504f, 0.786f);
  glEnd();

  glBegin(GL_POLYGON);
  glColor3ub(25, 37, 53);
  glVertex2f(10.819f, 0.745f);
  glVertex2f(11.745f, 0.895f);
  glVertex2f(11.751f, 0.76f);
  glVertex2f(10.818f, 0.627f);
  glEnd();
  glPopMatrix();
}

void drawGrass(GLfloat tx, GLfloat ty, bool isNight) {
  glPushMatrix();
  glTranslatef(tx, ty, 0);
  glBegin(GL_POLYGON);
  if (isNight)
    glColor3ub(10, 31, 25);
  else
    glColor3ub(42, 112, 34);
  glVertex2f(9.7f, 0.3f);
  glVertex2f(9.51f, 0.67f);
  glVertex2f(9.73f, 0.42f);
  glVertex2f(9.8f, 0.8f);
  glVertex2f(9.84f, 0.41f);
  glVertex2f(9.99f, 0.55f);
  glVertex2f(9.9f, 0.3f);
  glEnd();
  glPopMatrix();
}

void drawFlower(GLfloat x, GLfloat y, int r, int g, int b) {
  glPushMatrix();
  glTranslatef(x, y, 0);
  glBegin(GL_LINES);
  glColor3ub(49, 71, 58);
  glVertex2f(10.017f, 2.315f);
  glVertex2f(10.017f, 1.866f);
  glEnd();
  drawCircle(10.017f, 2.31f, 0.08f, r, g, b);
  drawCircle(10.1f, 2.39f, 0.08f, r, g, b);
  drawCircle(10.01f, 2.49f, 0.08f, r, g, b);
  drawCircle(9.9f, 2.39f, 0.08f, r, g, b);
  drawCircle(10.012f, 2.4f, 0.069f, 197, 135, 45);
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
  glBegin(GL_LINES);
  glColor3ub(254, 245, 40);
  glVertex2f(1.9f, 5.7f);
  glVertex2f(2.1f, 5.7f);
  glVertex2f(2.0f, 5.8f);
  glVertex2f(2.0f, 5.6f);
  glEnd();
  drawCircle(2.0f, 5.7f, 0.05f, 254, 245, 40);
  glPopMatrix();
}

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

void drawBackTree(GLfloat tx, GLfloat ty, bool isNight) {
  glPushMatrix();
  glTranslatef(tx, ty, 0);

  if (isNight)
    glColor3ub(15, 45, 47);
  else
    glColor3ub(39, 67, 48);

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
  if (isNight)
    glColor3ub(38, 29, 22);
  else
    glColor3ub(69, 45, 10);
  glVertex2f(0.45f, 4.94f);
  glVertex2f(0.45f, 4.81f);
  glVertex2f(0.54f, 4.77f);
  glVertex2f(0.55f, 4.94f);
  glEnd();

  glPopMatrix();
}

void drawLanternLight(GLfloat tx, GLfloat ty, int alpha) {
  glPushMatrix();
  glTranslatef(tx, ty, 0);
  glEnable(GL_BLEND);
  glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

  glColor4ub(191, 152, 76, alpha);
  glBegin(GL_POLYGON);
  glVertex2f(12.759f, 1.61f);
  glVertex2f(12.862f, 1.055f);
  glVertex2f(12.746f, 1.028f);
  glVertex2f(12.753f, 0.932f);
  glVertex2f(12.9f, 0.9f);
  glVertex2f(12.896f, 0.44f);
  glVertex2f(11.573f, 0.172f);
  glEnd();

  glBegin(GL_POLYGON);
  glVertex2f(13.478f, 1.615f);
  glVertex2f(13.405f, 1.044f);
  glVertex2f(13.482f, 1.006f);
  glVertex2f(13.48f, 0.936f);
  glVertex2f(13.349f, 0.882f);
  glVertex2f(13.349f, 0.429f);
  glVertex2f(14.836f, 0.016f);
  glEnd();

  glBegin(GL_POLYGON);
  glVertex2f(12.836f, 0.784f);
  glVertex2f(12.899f, 0.733f);
  glVertex2f(12.896f, 0.44f);
  glVertex2f(12.308f, 0.299f);
  glVertex2f(10.671f, 0.528f);
  glEnd();

  glBegin(GL_QUADS);
  glVertex2f(12.341f, 0.237f);
  glVertex2f(10.871f, 0.015f);
  glVertex2f(11.8f, -0.4f);
  glVertex2f(13.0f, 0.0f);

  glVertex2f(13.833f, 0.188f);
  glVertex2f(13.273f, 0.002f);
  glVertex2f(14.0f, -0.41f);
  glVertex2f(15.0f, -0.129f);

  glVertex2f(13.452f, 0.677f);
  glVertex2f(13.349f, 0.429f);
  glVertex2f(14.836f, 0.016f);
  glVertex2f(15.0f, 0.447f);
  glEnd();

  glDisable(GL_BLEND);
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

  // Glass panes: glowing at night (if lightOn), dim/reflective in day
  if (isNight && lightOn)
    glColor3ub(245, 215, 97);
  else if (isNight)
    glColor3ub(75, 70, 62);
  else
    glColor3ub(185, 215, 232);
  glVertex2f(12.82f, 1.56f);
  glVertex2f(12.89f, 1.08f);
  glVertex2f(13.08f, 1.04f);
  glVertex2f(13.08f, 1.51f);

  if (isNight && lightOn)
    glColor3ub(232, 153, 33);
  else if (isNight)
    glColor3ub(60, 56, 50);
  else
    glColor3ub(160, 195, 215);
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

void drawRock(GLfloat tx, GLfloat ty) {
  glPushMatrix();
  glTranslatef(tx, ty, 0);

  glBegin(GL_TRIANGLES);
  glColor3ub(43, 55, 66);
  glVertex2f(9.0f, 0.5f);
  glVertex2f(8.7f, 0.8f);
  glVertex2f(9.0f, 0.9f);

  glColor3ub(29, 40, 51);
  glVertex2f(9.0f, 0.5f);
  glVertex2f(9.0f, 0.9f);
  glVertex2f(9.3f, 0.7f);
  glEnd();

  glBegin(GL_POLYGON);
  glColor3ub(9, 14, 21);
  glVertex2f(9.0f, 0.5f);
  glVertex2f(9.3f, 0.7f);
  glVertex2f(9.5f, 0.4f);
  glVertex2f(9.2f, 0.3f);
  glVertex2f(8.9f, 0.2f);
  glEnd();

  glBegin(GL_TRIANGLES);
  glColor3ub(15, 22, 27);
  glVertex2f(9.0f, 0.5f);
  glVertex2f(8.9f, 0.2f);
  glVertex2f(8.5f, 0.3f);

  glColor3ub(32, 41, 54);
  glVertex2f(9.0f, 0.5f);
  glVertex2f(8.5f, 0.3f);
  glVertex2f(8.7f, 0.8f);
  glEnd();

  glPopMatrix();
}

void drawShip(GLfloat tx, GLfloat ty, bool isNight) {
  glPushMatrix();
  glTranslatef(tx, ty, 0);

  glBegin(GL_POLYGON); // hull
  if (isNight)
    glColor3ub(42, 34, 31);
  else
    glColor3ub(76, 46, 13);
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
  if (isNight)
    glColor3ub(108, 102, 98);
  else
    glColor3ub(230, 224, 220);
  glVertex2f(3.261f, 2.02f);
  glVertex2f(2.883f, 1.0f);
  glVertex2f(3.722f, 1.135f);
  glEnd();

  glBegin(GL_QUADS); // deck detail
  if (isNight)
    glColor3ub(8, 15, 17);
  else
    glColor3ub(67, 48, 25);
  glVertex2f(2.922f, 0.88f);
  glVertex2f(3.078f, 0.835f);
  glVertex2f(3.687f, 0.929f);
  glVertex2f(3.592f, 0.974f);
  glEnd();

  glBegin(GL_TRIANGLES);
  if (isNight)
    glColor3ub(24, 25, 23);
  else
    glColor3ub(103, 56, 9);
  glVertex2f(2.726f, 0.866f);
  glVertex2f(3.03f, 0.816f);
  glVertex2f(2.895f, 0.614f);
  glEnd();

  glBegin(GL_QUADS);
  if (isNight)
    glColor3ub(42, 34, 31);
  else
    glColor3ub(71, 45, 16);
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

  // water reflection
  if (isNight)
    glColor3ub(7, 51, 93);
  else
    glColor3ub(20, 86, 118);
  glVertex2f(2.895f, 0.614f);
  glVertex2f(2.711f, 0.369f);
  glVertex2f(3.902f, 0.469f);
  glVertex2f(3.735f, 0.699f);

  glVertex2f(3.262f, 0.425f);
  glVertex2f(3.259f, -0.567f);
  glVertex2f(3.331f, 0.567f);
  glVertex2f(3.327f, 0.421f);
  glEnd();

  glBegin(GL_TRIANGLES);
  if (isNight)
    glColor3ub(7, 51, 93);
  else
    glColor3ub(20, 86, 118);
  glVertex2f(2.877f, 0.272f);
  glVertex2f(3.294f, -0.567f);
  glVertex2f(3.726f, 0.267f);
  glEnd();

  glPopMatrix();
}

void drawLeaf(float tx, float ty, int angle, int r, int g, int b) {
  glPushMatrix();
  glTranslatef(tx, ty, 0);
  glRotatef(angle, 0, 0, 1);

  glBegin(GL_POLYGON);
  glColor3ub(r, g, b);
  glVertex2f(0.2334f, 0.049f);
  glVertex2f(0.0589f, 0.1795f);
  glVertex2f(0.0322f, 0.1322f);
  glVertex2f(-0.09f, 0.1702f);
  glVertex2f(-0.0553f, 0.0722f);
  glVertex2f(-0.2265f, 0.0067f);
  glVertex2f(-0.143f, -0.0434f);
  glVertex2f(-0.1536f, -0.0771f);
  glVertex2f(-0.0791f, -0.0699f);
  glVertex2f(-0.1084f, -0.1657f);
  glVertex2f(0.0512f, -0.122f);
  glVertex2f(0.0715f, -0.1939f);
  glEnd();

  glPopMatrix();
}

// ============================================================================
// TENT FUNCTIONS (FROM MAIN.CPP 3RD SEASON)
// ============================================================================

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
// ============================================================================
// SHARED TREE, BUTTERFLY, WINDWHEEL, AND WATERFALL HILL SHADING
// ============================================================================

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
  glPushMatrix();
  glTranslatef(leafShiftX, leafShiftY, 0);

  // Left leaves
  drawLeaf(10.7f, 5.2f, 30, 179, 204, 65);
  drawLeaf(11.1f, 5.4f, 12, 179, 204, 65);
  drawLeaf(10.1f, 5.4f, 21, 0, 71, 61);
  drawLeaf(10.5f, 5.0f, 12, 179, 204, 65);
  drawLeaf(10.2f, 5.2f, 11, 179, 204, 65);
  drawLeaf(10.2f, 5.5f, 30, 179, 204, 65);
  drawLeaf(10.3f, 5.3f, 10, 179, 204, 65);
  drawLeaf(10.9f, 5.5f, 20, 179, 204, 65);
  drawLeaf(10.7f, 5.6f, 15, 179, 204, 65);
  drawLeaf(10.8f, 5.9f, 22, 0, 71, 61);
  drawLeaf(11.0f, 5.8f, 0, 179, 204, 65);
  drawLeaf(10.4f, 5.9f, 0, 179, 204, 65);
  drawLeaf(10.2f, 5.0f, 12, 0, 71, 61);
  drawLeaf(10.2f, 5.2f, 12, 179, 204, 65);
  drawLeaf(9.9f, 5.1f, 0, 0, 71, 61);
  drawLeaf(10.0f, 4.8f, 0, 0, 71, 61);
  drawLeaf(11.0f, 5.3f, 0, 0, 71, 61);
  drawLeaf(10.4f, 5.7f, 0, 0, 71, 61);

  // Left upper leaves
  drawLeaf(10.2f, 5.9f, -20, 0, 71, 61);
  drawLeaf(10.0f, 6.0f, -20, 0, 71, 61);
  drawLeaf(10.1f, 6.2f, -20, 0, 71, 61);
  drawLeaf(10.4f, 6.4f, -20, 179, 204, 65);
  drawLeaf(10.7f, 6.3f, -20, 179, 204, 65);
  drawLeaf(10.6f, 6.7f, -20, 0, 71, 61);
  drawLeaf(10.1f, 6.7f, -20, 179, 204, 65);
  drawLeaf(11.6f, 6.1f, -40, 179, 204, 65);
  drawLeaf(11.3f, 6.7f, -30, 0, 71, 61);
  drawLeaf(11.0f, 7.0f, -30, 179, 204, 65);
  drawLeaf(11.0f, 7.3f, -22, 0, 71, 61);
  drawLeaf(11.4f, 7.1f, -30, 0, 71, 61);
  drawLeaf(11.7f, 6.9f, -26, 179, 204, 65);
  drawLeaf(11.7f, 6.6f, -20, 179, 204, 65);
  drawLeaf(11.6f, 6.8f, -20, 0, 71, 61);
  drawLeaf(11.0f, 6.6f, -20, 0, 71, 61);
  drawLeaf(11.9f, 6.3f, -40, 0, 71, 61);
  drawLeaf(11.6f, 7.1f, -40, 179, 204, 65);
  drawLeaf(10.6f, 7.1f, -24, 0, 71, 61);
  drawLeaf(11.6f, 7.3f, -28, 179, 204, 65);
  drawLeaf(11.4f, 7.5f, -20, 0, 71, 61);
  drawLeaf(10.4f, 6.9f, -20, 179, 204, 65);
  drawLeaf(11.0f, 6.2f, -29, 0, 71, 61);
  drawLeaf(11.9f, 6.8f, -45, 0, 71, 61);
  drawLeaf(12.1f, 6.6f, -51, 0, 71, 61);
  drawLeaf(12.3f, 6.2f, -45, 0, 71, 61);
  drawLeaf(11.6f, 5.9f, -20, 0, 71, 61);
  drawLeaf(11.7f, 5.1f, -20, 179, 204, 65);
  drawLeaf(11.7f, 5.2f, -170, 0, 71, 61);
  drawLeaf(11.6f, 5.4f, -30, 179, 204, 65);
  drawLeaf(11.4f, 5.5f, -30, 179, 204, 65);
  drawLeaf(11.8f, 5.2f, -40, 0, 71, 61);
  drawLeaf(11.5f, 5.1f, -41, 0, 71, 61);

  // Upper leaves
  drawLeaf(12.7f, 6.2f, -80, 179, 204, 65);
  drawLeaf(12.7f, 6.2f, -90, 179, 204, 65);
  drawLeaf(12.6f, 6.5f, -20, 0, 71, 61);
  drawLeaf(12.7f, 6.9f, -90, 179, 204, 65);
  drawLeaf(12.5f, 6.8f, -90, 179, 204, 65);
  drawLeaf(12.7f, 7.1f, -90, 0, 71, 61);
  drawLeaf(12.7f, 7.5f, -90, 179, 204, 65);
  drawLeaf(12.4f, 7.7f, -90, 0, 71, 61);
  drawLeaf(12.7f, 7.8f, -90, 179, 204, 65);
  drawLeaf(12.9f, 7.5f, -90, 0, 71, 61);
  drawLeaf(12.8f, 7.3f, -90, 179, 204, 65);
  drawLeaf(12.6f, 7.2f, -90, 0, 71, 61);
  drawLeaf(13.1f, 6.8f, -90, 179, 204, 65);
  drawLeaf(13.0f, 6.1f, -100, 179, 204, 65);
  drawLeaf(13.0f, 6.4f, -95, 179, 204, 65);
  drawLeaf(12.6f, 5.9f, -95, 179, 204, 65);
  drawLeaf(12.1f, 5.7f, -95, 179, 204, 65);
  drawLeaf(13.2f, 7.4f, -105, 0, 71, 61);
  drawLeaf(13.0f, 7.8f, -105, 179, 204, 65);
  drawLeaf(13.3f, 7.8f, -95, 179, 204, 65);
  drawLeaf(13.4f, 7.4f, -105, 0, 71, 61);
  drawLeaf(13.4f, 6.9f, -105, 179, 204, 65);
  drawLeaf(13.2f, 6.5f, -105, 179, 204, 65);
  drawLeaf(13.4f, 6.6f, -115, 0, 71, 61);
  drawLeaf(13.3f, 7.1f, -105, 179, 204, 65);
  drawLeaf(13.0f, 7.1f, -105, 130, 166, 36);
  drawLeaf(13.5f, 7.7f, -105, 179, 204, 65);
  drawLeaf(13.0f, 7.8f, -105, 179, 204, 65);
  drawLeaf(12.1f, 7.7f, -105, 0, 71, 61);
  drawLeaf(11.8f, 7.8f, -115, 179, 204, 65);
  drawLeaf(12.4f, 6.5f, -115, 179, 204, 65);
  drawLeaf(13.2f, 6.8f, -115, 179, 204, 65);
  drawLeaf(13.8f, 7.0f, -105, 179, 204, 65);
  drawLeaf(13.9f, 7.5f, -115, 0, 71, 61);
  drawLeaf(13.7f, 7.6f, -115, 179, 204, 65);
  drawLeaf(13.2f, 7.2f, -125, 0, 71, 61);
  drawLeaf(12.4f, 7.1f, -125, 0, 71, 61);
  drawLeaf(12.4f, 7.2f, -95, 0, 71, 61);
  drawLeaf(12.3f, 7.3f, -125, 179, 204, 65);
  drawLeaf(12.2f, 7.1f, -85, 0, 71, 61);
  drawLeaf(12.4f, 7.1f, -99, 179, 204, 65);
  drawLeaf(12.4f, 7.3f, -125, 0, 71, 61);
  drawLeaf(12.2f, 7.1f, -125, 0, 71, 61);
  drawLeaf(12.1f, 7.5f, -125, 179, 204, 65);
  drawLeaf(12.2f, 7.4f, -125, 0, 71, 61);
  drawLeaf(12.0f, 7.1f, -125, 0, 71, 61);
  drawLeaf(12.0f, 7.2f, -125, 179, 204, 65);
  drawLeaf(12.0f, 7.3f, -125, 0, 71, 61);
  drawLeaf(11.98f, 7.3f, -125, 179, 204, 65);

  // Right leaves
  drawLeaf(13.7f, 6.8f, -155, 179, 204, 65);
  drawLeaf(13.9f, 6.9f, -165, 179, 204, 65);
  drawLeaf(14.0f, 6.7f, -155, 0, 71, 61);
  drawLeaf(13.7f, 6.3f, -155, 0, 71, 61);
  drawLeaf(13.2f, 6.0f, -155, 179, 204, 65);
  drawLeaf(13.0f, 5.7f, -155, 0, 71, 61);
  drawLeaf(12.9f, 5.5f, -155, 0, 71, 61);
  drawLeaf(13.0f, 5.3f, -165, 179, 204, 65);
  drawLeaf(13.4f, 5.3f, -175, 0, 71, 61);
  drawLeaf(13.3f, 5.8f, -175, 179, 204, 65);
  drawLeaf(13.8f, 5.9f, -165, 0, 71, 61);
  drawLeaf(14.0f, 5.3f, -185, 179, 204, 65);
  drawLeaf(14.0f, 4.9f, -180, 0, 71, 61);
  drawLeaf(13.9f, 4.8f, -180, 179, 204, 65);
  drawLeaf(13.5f, 4.8f, -180, 179, 204, 65);
  drawLeaf(13.0f, 4.7f, -180, 0, 71, 61);
  drawLeaf(12.8f, 5.1f, -170, 179, 204, 65);
  drawLeaf(13.8f, 5.2f, -170, 179, 204, 65);
  drawLeaf(13.7f, 5.6f, -180, 0, 71, 61);
  drawLeaf(13.3f, 5.0f, -180, 0, 71, 61);
  drawLeaf(13.5f, 6.2f, -170, 179, 204, 65);
  drawLeaf(13.4f, 6.4f, -180, 179, 204, 65);
  drawLeaf(13.7f, 6.6f, -180, 0, 71, 61);
  drawLeaf(13.7f, 7.2f, -170, 179, 204, 65);
  drawLeaf(13.9f, 7.8f, -170, 0, 71, 61);
  drawLeaf(14.0f, 7.3f, -180, 179, 204, 65);
  drawLeaf(13.6f, 7.5f, -170, 0, 71, 61);
  drawLeaf(13.3f, 7.7f, -170, 0, 71, 61);
  drawLeaf(13.3f, 7.2f, -180, 179, 204, 65);
  drawLeaf(13.3f, 7.0f, -170, 179, 204, 65);
  drawLeaf(13.9f, 6.4f, -160, 179, 204, 65);
  drawLeaf(13.2f, 5.7f, -170, 0, 71, 61);
  drawLeaf(13.3f, 4.7f, -190, 0, 71, 61);
  drawLeaf(13.7f, 4.7f, -190, 179, 204, 65);
  drawLeaf(14.0f, 4.7f, -185, 0, 71, 61);
  drawLeaf(14.0f, 4.5f, -170, 179, 204, 65);
  drawLeaf(13.6f, 4.4f, -170, 0, 71, 61);
  drawLeaf(13.3f, 4.4f, -170, 179, 204, 65);
  drawLeaf(13.0f, 4.6f, -170, 0, 71, 61);
  drawLeaf(13.8f, 5.1f, -170, 0, 71, 61);
  drawLeaf(12.7f, 5.8f, -170, 179, 204, 65);

  glPopMatrix();
}

void drawButterfly() {
  glPushMatrix();
  glTranslatef(butterflyMoveX, butterflyMoveY + butterflyBobY, 0);

  // Right wing
  glBegin(GL_POLYGON);
  glColor3ub(191, 45, 33);
  glVertex2f(12.3f, 2.1f);
  glVertex2f(12.332f, 2.175f);
  glVertex2f(12.423f, 2.25f);
  glVertex2f(12.526f, 2.265f);
  glVertex2f(12.548f, 2.23f);
  glVertex2f(12.492f, 2.166f);
  glVertex2f(12.451f, 2.133f);
  glVertex2f(12.426f, 2.072f);
  glVertex2f(12.425f, 2.0f);
  glVertex2f(12.397f, 1.962f);
  glVertex2f(12.339f, 1.96f);
  glVertex2f(12.3f, 1.987f);
  glVertex2f(12.279f, 2.027f);
  glEnd();

  // Left wing
  glBegin(GL_POLYGON);
  glColor3ub(191, 45, 33);
  glVertex2f(12.313f, 2.215f);
  glVertex2f(12.284f, 2.256f);
  glVertex2f(12.231f, 2.298f);
  glVertex2f(12.172f, 2.31f);
  glVertex2f(12.142f, 2.302f);
  glVertex2f(12.133f, 2.271f);
  glVertex2f(12.14f, 2.239f);
  glVertex2f(12.157f, 2.21f);
  glVertex2f(12.18f, 2.171f);
  glVertex2f(12.186f, 2.139f);
  glVertex2f(12.177f, 2.111f);
  glVertex2f(12.152f, 2.08f);
  glVertex2f(12.153f, 2.032f);
  glVertex2f(12.189f, 2.007f);
  glVertex2f(12.234f, 2.007f);
  glVertex2f(12.279f, 2.027f);
  glVertex2f(12.3f, 2.1f);
  glVertex2f(12.332f, 2.175f);
  glEnd();

  glPopMatrix();
}

void drawWindwheel() {
  glPushMatrix();
  glTranslatef(1.26f, 0.7f, 0);

  glBegin(GL_LINES); // stick
  glColor3ub(0, 0, 0);
  glVertex2f(10.017f, 2.315f);
  glVertex2f(10.017f, 1.866f);
  glEnd();

  glTranslatef(10.017f, 2.31f, 0);
  glRotatef(bladeAngle, 0, 0, 1);
  glTranslatef(-10.017f, -2.31f, 0);
  glBegin(GL_POLYGON); // spinning blade
  glColor3ub(198, 137, 127);
  glVertex2f(9.964f, 2.353f);
  glVertex2f(9.964f, 2.477f);
  glVertex2f(10.065f, 2.478f);
  glVertex2f(10.067f, 2.351f);
  glVertex2f(10.209f, 2.354f);
  glVertex2f(10.211f, 2.257f);
  glVertex2f(10.066f, 2.259f);
  glVertex2f(10.065f, 2.123f);
  glVertex2f(9.965f, 2.122f);
  glVertex2f(9.965f, 2.258f);
  glVertex2f(9.827f, 2.256f);
  glVertex2f(9.825f, 2.354f);
  glEnd();
  drawCircle(10.017f, 2.31f, 0.08f, 245, 209, 142);

  glPopMatrix();
}

void drawWaterfallHills(bool isNight) {
  glBegin(GL_POLYGON); // shading 1
  if (isNight)
    glColor3ub(11, 23, 45);
  else
    glColor3ub(28, 45, 52);
  glVertex2f(0.0f, 5.0f);
  glVertex2f(0.0f, 2.2f);
  glVertex2f(1.2f, 2.3f);
  glVertex2f(0.3f, 3.8f);
  glVertex2f(0.5f, 4.9f);
  glEnd();

  glBegin(GL_POLYGON); // shading 2
  if (isNight)
    glColor3ub(12, 28, 53);
  else
    glColor3ub(28, 47, 54);
  glVertex2f(0.5f, 4.9f);
  glVertex2f(0.6f, 4.3f);
  glVertex2f(0.8f, 3.9f);
  glVertex2f(1.0f, 4.2f);
  glVertex2f(1.1f, 4.3f);
  glVertex2f(1.1f, 4.8f);
  glEnd();

  glBegin(GL_POLYGON); // shading 3
  if (isNight)
    glColor3ub(0, 7, 12);
  else
    glColor3ub(42, 59, 67);
  glVertex2f(0.6f, 4.3f);
  glVertex2f(0.7f, 3.6f);
  glVertex2f(0.8f, 3.9f);
  glEnd();

  glBegin(GL_POLYGON); // shading 4
  if (isNight)
    glColor3ub(12, 28, 53);
  else
    glColor3ub(41, 61, 68);
  glVertex2f(1.1f, 4.3f);
  glVertex2f(1.0f, 4.2f);
  glVertex2f(0.8f, 3.9f);
  glVertex2f(0.7f, 3.6f);
  glVertex2f(0.8f, 2.2f);
  glVertex2f(1.5f, 2.2f);
  glEnd();

  glBegin(GL_POLYGON); // shading 5
  if (isNight)
    glColor3ub(10, 23, 45);
  else
    glColor3ub(27, 47, 56);
  glVertex2f(1.6f, 4.6f);
  glVertex2f(1.1f, 4.8f);
  glVertex2f(1.1f, 4.3f);
  glVertex2f(1.5f, 2.2f);
  glVertex2f(1.8f, 3.2f);
  glVertex2f(2.3f, 2.8f);
  glEnd();

  glBegin(GL_POLYGON); // shading 6
  if (isNight)
    glColor3ub(21, 44, 76);
  else
    glColor3ub(45, 62, 70);
  glVertex2f(1.8f, 3.2f);
  glVertex2f(1.5f, 2.2f);
  glVertex2f(2.6f, 2.3f);
  glVertex2f(2.3f, 2.8f);
  glEnd();

  glBegin(GL_POLYGON); // shading 7
  if (isNight)
    glColor3ub(15, 35, 60);
  else
    glColor3ub(36, 55, 63);
  glVertex2f(1.6f, 4.6f);
  glVertex2f(1.7f, 3.9f);
  glVertex2f(2.3f, 2.8f);
  glVertex2f(2.0f, 4.4f);
  glEnd();

  glBegin(GL_POLYGON); // shading 8
  if (isNight)
    glColor3ub(15, 35, 60);
  else
    glColor3ub(36, 55, 63);
  glVertex2f(2.0f, 4.4f);
  glVertex2f(2.3f, 2.8f);
  glVertex2f(2.6f, 2.3f);
  glVertex2f(2.6f, 2.6f);
  glVertex2f(2.6f, 2.9f);
  glVertex2f(2.6f, 3.3f);
  glVertex2f(2.5f, 3.6f);
  glVertex2f(2.5f, 3.8f);
  glVertex2f(2.5f, 4.1f);
  glVertex2f(2.4f, 4.3f);
  glEnd();

  glBegin(GL_POLYGON); // shading 9
  if (isNight)
    glColor3ub(15, 35, 60);
  else
    glColor3ub(94, 94, 87);
  glVertex2f(2.8f, 4.2f);
  glVertex2f(3.0f, 4.0f);
  glVertex2f(3.2f, 4.1f);
  glEnd();

  glBegin(GL_POLYGON); // shading 10
  if (isNight)
    glColor3ub(15, 35, 60);
  else
    glColor3ub(31, 49, 61);
  glVertex2f(2.8f, 4.2f);
  glVertex2f(3.0f, 3.7f);
  glVertex2f(3.1f, 3.1f);
  glVertex2f(3.2f, 2.4f);
  glVertex2f(3.5f, 2.4f);
  glVertex2f(3.2f, 4.1f);
  glVertex2f(3.0f, 4.0f);
  glEnd();

  glBegin(GL_POLYGON); // shading 11
  if (isNight)
    glColor3ub(24, 48, 79);
  else
    glColor3ub(40, 62, 75);
  glVertex2f(3.2f, 4.1f);
  glVertex2f(3.4f, 3.3f);
  glVertex2f(3.5f, 3.5f);
  glEnd();

  glBegin(GL_POLYGON); // shading 12
  if (isNight)
    glColor3ub(19, 49, 83);
  else
    glColor3ub(39, 61, 72);
  glVertex2f(3.2f, 4.1f);
  glVertex2f(3.5f, 3.5f);
  glVertex2f(3.5f, 4.0f);
  glEnd();

  glBegin(GL_POLYGON); // shading 13
  if (isNight)
    glColor3ub(21, 42, 72);
  else
    glColor3ub(42, 60, 70);
  glVertex2f(3.5f, 4.0f);
  glVertex2f(3.5f, 3.5f);
  glVertex2f(3.4f, 3.3f);
  glVertex2f(3.5f, 2.4f);
  glVertex2f(3.9f, 2.4f);
  glVertex2f(3.7f, 3.7f);
  glVertex2f(3.7f, 3.9f);
  glEnd();

  glBegin(GL_POLYGON); // shading 14
  if (isNight)
    glColor3ub(12, 30, 55);
  else
    glColor3ub(41, 60, 74);
  glVertex2f(3.7f, 3.7f);
  glVertex2f(3.9f, 2.4f);
  glVertex2f(4.0f, 2.9f);
  glVertex2f(3.9f, 3.3f);
  glEnd();

  glBegin(GL_POLYGON); // shading 15
  if (isNight)
    glColor3ub(27, 57, 91);
  else
    glColor3ub(42, 60, 70);
  glVertex2f(3.9f, 3.7f);
  glVertex2f(3.9f, 3.3f);
  glVertex2f(4.0f, 3.3f);
  glVertex2f(4.1f, 3.6f);
  glEnd();

  glBegin(GL_POLYGON); // shading 16
  if (isNight)
    glColor3ub(30, 60, 90);
  else
    glColor3ub(36, 59, 66);
  glVertex2f(4.4f, 3.26f);
  glVertex2f(4.6f, 2.8f);
  glVertex2f(4.7f, 3.14f);
  glEnd();

  glBegin(GL_POLYGON); // shading 17
  if (isNight)
    glColor3ub(30, 60, 90);
  else
    glColor3ub(41, 60, 74);
  glVertex2f(5.0f, 2.8f);
  glVertex2f(5.2f, 2.7f);
  glVertex2f(5.3f, 2.8f);
  glEnd();
}

// ============================================================================
// SKY FUNCTIONS (DISTINCT DAY SKY & NIGHT SKY)
// ============================================================================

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

  // Shooting stars
  glPushMatrix();
  glTranslatef(starX1, starY1, 0);
  glBegin(GL_LINES);
  glColor3ub(254, 245, 40);
  glVertex2f(7.4f, 8.7f);
  glColor3ub(255, 255, 255);
  glVertex2f(6.8f, 8.1f);
  glEnd();
  glPopMatrix();

  glPushMatrix();
  glTranslatef(starX2, starY2, 0);
  glBegin(GL_LINES);
  glColor3ub(254, 245, 40);
  glVertex2f(10.4f, 8.7f);
  glColor3ub(255, 255, 255);
  glVertex2f(9.8f, 8.1f);
  glEnd();
  glPopMatrix();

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

  // Glowing blinking moon
  drawTransparentCircle(2.6f, 6.8f, 1.1f, 20, 255, 255, 255);
  drawTransparentCircle(2.6f, 6.8f, 0.8f, 255, 233, 240, 247);

  drawTransparentCircle(2.2f, 6.9f, 0.2f, 255, 0, 0, 0);
  drawTransparentCircle(2.2f, 6.88f, 0.2f, 255, 255, 255, 255);
  drawTransparentCircle(2.2f, 6.88f, 0.1f, 255, 0, 0, 0);
  drawTransparentCircle(2.2f, 6.88f, 0.05f, 255, 255, 255, 255);
  drawTransparentCircle(2.2f, 6.88f, 0.02f, 255, 0, 0, 0);

  drawTransparentCircle(2.98f, 6.9f, 0.2f, 255, 0, 0, 0);
  drawTransparentCircle(2.98f, 6.88f, 0.2f, 255, 255, 255, 255);
  drawTransparentCircle(2.98f, 6.88f, 0.1f, 255, 0, 0, 0);
  drawTransparentCircle(2.98f, 6.88f, 0.05f, 255, 255, 255, 255);
  drawTransparentCircle(2.98f, 6.88f, 0.02f, 255, 0, 0, 0);

  glPushMatrix();
  glTranslatef(0, moonEyelidY, 0);
  drawTransparentCircle(2.2f, 9.88f, 0.2f, 255, 255, 255, 255);
  drawTransparentCircle(2.98f, 9.88f, 0.2f, 255, 255, 255, 255);
  glPopMatrix();

  glBegin(GL_POLYGON);
  glColor3ub(255, 255, 255);
  glVertex2f(2.3f, 6.4f);
  glVertex2f(2.65f, 6.2f);
  glVertex2f(3.0f, 6.4f);
  glEnd();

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
// UNIFIED LANDSCAPE (EXACT SAME COORDINATES FOR BOTH DAY & NIGHT)
// ============================================================================

void drawLandscape(bool isNight) {
  // 1. Main central mountain & snow/shading details
  glBegin(GL_POLYGON);
  if (isNight)
    glColor3ub(52, 89, 131);
  else
    glColor3ub(36, 105, 168);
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

  glBegin(GL_POLYGON); // peak highlight
  if (isNight)
    glColor3ub(183, 203, 223);
  else
    glColor3ub(231, 234, 237);
  glVertex2f(7.3f, 7.2f);
  glVertex2f(6.6f, 6.1f);
  glVertex2f(6.7f, 5.5f);
  glVertex2f(7.2f, 6.2f);
  glVertex2f(7.8f, 5.6f);
  glVertex2f(7.7f, 6.3f);
  glVertex2f(8.2f, 6.0f);
  glEnd();

  glBegin(GL_POLYGON);
  if (isNight)
    glColor3ub(183, 203, 223);
  else
    glColor3ub(231, 234, 237);
  glVertex2f(7.3f, 7.2f);
  glVertex2f(6.6f, 6.3f);
  glVertex2f(5.75f, 5.8f);
  glVertex2f(6.6f, 6.1f);
  glEnd();

  glBegin(GL_POLYGON);
  if (isNight)
    glColor3ub(183, 203, 223);
  else
    glColor3ub(216, 226, 238);
  glVertex2f(4.8f, 5.6f);
  glVertex2f(4.3f, 4.9f);
  glVertex2f(4.6f, 5.1f);
  glVertex2f(4.7f, 4.9f);
  glVertex2f(4.9f, 5.0f);
  glVertex2f(5.0f, 4.6f);
  glVertex2f(5.1f, 4.9f);
  glVertex2f(5.1f, 5.0f);
  glVertex2f(5.3f, 4.8f);
  glVertex2f(5.6f, 4.9f);
  glEnd();

  glBegin(GL_POLYGON);
  if (isNight)
    glColor3ub(183, 203, 223);
  else
    glColor3ub(224, 229, 239);
  glVertex2f(9.2f, 6.1f);
  glVertex2f(8.28f, 5.78f);
  glVertex2f(8.9f, 5.6f);
  glVertex2f(8.5f, 5.5f);
  glVertex2f(9.2f, 5.6f);
  glVertex2f(9.5f, 5.3f);
  glVertex2f(9.5f, 5.6f);
  glVertex2f(9.8f, 5.5f);
  glEnd();

  glBegin(GL_POLYGON);
  if (isNight)
    glColor3ub(12, 30, 70);
  else
    glColor3ub(49, 110, 165);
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

  glBegin(GL_POLYGON);
  if (isNight)
    glColor3ub(44, 76, 121);
  else
    glColor3ub(109, 156, 198);
  glVertex2f(7.2f, 6.2f);
  glVertex2f(6.7f, 5.5f);
  glVertex2f(6.2f, 4.9f);
  glVertex2f(7.1f, 5.4f);
  glEnd();

  glBegin(GL_POLYGON);
  if (isNight)
    glColor3ub(21, 44, 86);
  else
    glColor3ub(108, 160, 199);
  glVertex2f(7.1f, 5.4f);
  glVertex2f(6.5f, 4.4f);
  glVertex2f(7.0f, 4.2f);
  glVertex2f(7.2f, 4.2f);
  glVertex2f(7.7f, 4.5f);
  glEnd();

  glBegin(GL_POLYGON);
  if (isNight)
    glColor3ub(18, 40, 79);
  else
    glColor3ub(85, 139, 186);
  glVertex2f(6.7f, 5.5f);
  glVertex2f(6.6f, 6.1f);
  glVertex2f(6.2f, 5.8f);
  glVertex2f(5.6f, 4.9f);
  glVertex2f(6.1f, 5.2f);
  glVertex2f(6.2f, 4.9f);
  glEnd();

  glBegin(GL_POLYGON);
  if (isNight)
    glColor3ub(39, 73, 121);
  else
    glColor3ub(150, 191, 224);
  glVertex2f(6.1f, 5.2f);
  glVertex2f(5.5f, 4.8f);
  glVertex2f(5.1f, 4.3f);
  glVertex2f(5.9f, 4.7f);
  glVertex2f(6.1f, 4.6f);
  glVertex2f(6.2f, 4.9f);
  glEnd();

  // 2. Lower green/blue midground hills
  glBegin(GL_QUADS);
  if (isNight)
    glColor3ub(24, 53, 87);
  else
    glColor3ub(70, 116, 48);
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
  if (isNight)
    glColor3ub(24, 53, 87);
  else
    glColor3ub(70, 116, 48);
  glVertex2f(5.8f, 3.6f);
  glVertex2f(7.0f, 3.0f);
  glVertex2f(8.5f, 3.7f);
  glVertex2f(7.2f, 4.2f);
  glVertex2f(7.0f, 4.2f);
  glEnd();

  glBegin(GL_POLYGON); // shading on lower hills
  if (isNight)
    glColor3ub(26, 79, 123);
  else
    glColor3ub(65, 122, 50);
  glVertex2f(5.93f, 4.72f);
  glVertex2f(4.21f, 4.07f);
  glVertex2f(5.78f, 3.57f);
  glVertex2f(6.05f, 3.73f);
  glVertex2f(5.83f, 4.06f);
  glEnd();

  glBegin(GL_POLYGON);
  if (isNight)
    glColor3ub(38, 90, 129);
  else
    glColor3ub(65, 122, 50);
  glVertex2f(8.4f, 4.8f);
  glVertex2f(7.2f, 4.2f);
  glVertex2f(8.1f, 3.9f);
  glEnd();

  // 3. Waterfall mountain & side hills
  glBegin(GL_POLYGON);
  if (isNight)
    glColor3ub(23, 47, 73);
  else
    glColor3ub(58, 58, 58);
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
  if (isNight)
    glColor3ub(36, 83, 125);
  else
    glColor3ub(63, 143, 210);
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
  if (isNight)
    glColor3ub(23, 57, 92);
  else
    glColor3ub(65, 122, 50);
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
  if (isNight)
    glColor3ub(32, 69, 113);
  else
    glColor3ub(102, 155, 179);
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
  if (isNight)
    glColor3ub(30, 79, 111);
  else
    glColor3ub(65, 122, 50);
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
  if (isNight)
    glColor3ub(20, 54, 79);
  else
    glColor3ub(76, 118, 50);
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

  // 4. Waterfall + animated lines + bubbles + hill shading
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

  drawWaterfallHills(isNight);

  // 5. Marked Right-Hill Foreground (Exact same design & coordinates in Day &
  // Night!)
  glBegin(GL_POLYGON);
  if (isNight)
    glColor3ub(19, 39, 14);
  else
    glColor3ub(102, 134, 28);
  glVertex2f(14.0f, 0.0f);
  glVertex2f(14.0f, 2.7f);
  glVertex2f(12.4f, 2.5f);
  glVertex2f(10.8f, 2.7f);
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
  if (isNight)
    glColor3ub(19, 39, 14);
  else
    glColor3ub(95, 133, 31);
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

  // Cliff face shading details (marked area)
  glBegin(GL_POLYGON);
  if (isNight)
    glColor3ub(28, 31, 38);
  else
    glColor3ub(135, 111, 87);
  glVertex2f(6.6f, 1.9f);
  glVertex2f(6.9f, 1.8f);
  glVertex2f(6.6f, 0.6f);
  glVertex2f(6.35f, 0.7f);
  glEnd();

  glBegin(GL_POLYGON);
  if (isNight)
    glColor3ub(12, 14, 17);
  else
    glColor3ub(76, 62, 51);
  glVertex2f(6.9f, 1.8f);
  glVertex2f(6.6f, 0.6f);
  glVertex2f(7.0f, 0.4f);
  glVertex2f(7.3f, 1.6f);
  glEnd();

  glBegin(GL_POLYGON);
  if (isNight)
    glColor3ub(28, 31, 38);
  else
    glColor3ub(122, 111, 91);
  glVertex2f(7.3f, 1.6f);
  glVertex2f(7.0f, 0.4f);
  glVertex2f(7.3f, 0.2f);
  glVertex2f(7.8f, 1.5f);
  glEnd();

  glBegin(GL_POLYGON);
  if (isNight)
    glColor3ub(12, 14, 17);
  else
    glColor3ub(76, 62, 51);
  glVertex2f(7.8f, 1.5f);
  glVertex2f(8.2f, 1.3f);
  glVertex2f(8.0f, 0.3f);
  glVertex2f(7.3f, 0.2f);
  glEnd();

  glBegin(GL_POLYGON);
  if (isNight)
    glColor3ub(28, 31, 38);
  else
    glColor3ub(122, 111, 91);
  glVertex2f(8.2f, 1.3f);
  glVertex2f(8.0f, 0.3f);
  glVertex2f(8.3f, 0.5f);
  glVertex2f(8.6f, 1.2f);
  glEnd();

  glBegin(GL_POLYGON);
  if (isNight)
    glColor3ub(12, 14, 17);
  else
    glColor3ub(76, 62, 51);
  glVertex2f(8.6f, 1.2f);
  glVertex2f(8.9f, 1.1f);
  glVertex2f(8.8f, 0.8f);
  glVertex2f(8.3f, 0.5f);
  glEnd();

  glBegin(GL_TRIANGLES);
  if (isNight)
    glColor3ub(28, 31, 38);
  else
    glColor3ub(135, 111, 87);
  glVertex2f(8.9f, 1.1f);
  glVertex2f(8.8f, 0.8f);
  glVertex2f(9.3f, 0.9f);
  glEnd();

  glBegin(GL_QUADS);
  if (isNight)
    glColor3ub(47, 48, 54);
  else
    glColor3ub(145, 120, 67);
  glVertex2f(6.6f, 1.9f);
  glVertex2f(6.5f, 1.7f);
  glVertex2f(6.7f, 1.0f);
  glVertex2f(6.9f, 1.8f);
  glEnd();

  glBegin(GL_TRIANGLES);
  if (isNight)
    glColor3ub(47, 48, 54);
  else
    glColor3ub(145, 120, 67);
  glVertex2f(7.3f, 1.6f);
  glVertex2f(7.55f, 0.9f);
  glVertex2f(7.8f, 1.5f);
  glEnd();

  glBegin(GL_POLYGON);
  if (isNight)
    glColor3ub(47, 48, 54);
  else
    glColor3ub(145, 120, 67);
  glVertex2f(8.2f, 1.3f);
  glVertex2f(8.1f, 1.0f);
  glVertex2f(8.3f, 0.8f);
  glVertex2f(8.35f, 0.6f);
  glVertex2f(8.6f, 1.2f);
  glEnd();

  // 6. Grass & walking stones (same coordinates in Day & Night)
  drawGrass(0.0f, 0.0f, isNight);
  drawGrass(0.1f, 0.0f, isNight);
  drawGrass(1.0f, 1.0f, isNight);
  drawGrass(2.0f, 2.0f, isNight);
  drawGrass(1.0f, 0.6f, isNight);
  drawGrass(2.5f, 0.6f, isNight);
  drawGrass(3.3f, 1.7f, isNight);
  drawGrass(-3.0f, -0.1f, isNight);
  drawGrass(-3.2f, -0.4f, isNight);

  drawWalkingStone(0.0f, 0.0f);
  drawWalkingStone(-0.2f, 1.0f);
  drawWalkingStone(-0.5f, 0.5f);
  drawWalkingStone(0.1f, -0.66f);

  // 7. Same Main Tree in BOTH Day & Night (no Sakura tree!)
  drawTreeTrunkAndBranches();
  drawTreeLeaves();

  // 8. House land (left shore)
  glBegin(GL_POLYGON);
  if (isNight)
    glColor3ub(9, 27, 24);
  else
    glColor3ub(88, 129, 37);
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
  if (isNight)
    glColor3ub(5, 11, 21);
  else
    glColor3ub(64, 64, 64);
  glVertex2f(0.0f, 1.5f);
  glVertex2f(0.0f, 1.3f);
  glVertex2f(1.6f, 1.5f);
  glVertex2f(1.1f, 1.7f);
  glVertex2f(1.1f, 1.7f);
  glVertex2f(3.0f, 1.9f);
  glVertex2f(2.7f, 2.1f);
  glVertex2f(1.0f, 1.9f);
  glEnd();

  // 9. TWO HOUSES in BOTH Day & Night (exact same coordinates!)
  drawHouse(0.0f, 0.0f, isNight);
  drawHouse(1.0f, 0.1f, isNight);

  // 10. WIND TURBINE in BOTH Day & Night (left side above the first house, in
  // front)
  drawWindTurbine(0.5f, 3.5f);

  // 11. Lantern light cones (Night Mode only when lightOn is true)
  if (isNight && lightOn) {
    drawLanternLight(0.0f, 0.0f, 100);
    drawLanternLight(-5.2f, 1.5f, 100);
    windowR = 250.0f;
    windowG = 240.0f;
    windowB = 40.0f;
  } else {
    windowR = 0.0f;
    windowG = 0.0f;
    windowB = 0.0f;
  }

  // 12. River
  glBegin(GL_POLYGON);
  if (isNight)
    glColor3ub(44, 109, 162);
  else
    glColor3ub(46, 119, 169);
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

  // 13. Rocks & Fences (same coordinates in Day & Night)
  drawRock(0.0f, 0.0f);
  drawRock(-1.5f, 1.5f);
  drawRock(-2.6f, 0.24f);

  drawFence(0.0f, 0.1f);
  drawFence(-0.95f, -0.1f);
  drawFence(0.95f, 0.17f);
  drawFence(1.9f, 0.15f);

  // 14. Tent (replacing Panda) + night light + floating Zzz
  drawTent(0.0f, 0.0f, 1.0f);
  if (isNight) {
    drawTentLightShadow();
  }
  glPushMatrix();
  glTranslatef(sleepX, sleepY, 0);
  glScalef(sleepScale, sleepScale, 1);
  drawSleepZ(0.0f, 0.0f, 1.0f);
  drawSleepZ(0.2f, 0.2f, 1.0f);
  drawSleepZ(0.4f, 0.4f, 1.0f);
  glPopMatrix();

  // 15. Butterfly (kept in Night Mode)
  if (isNight) {
    drawButterfly();
  }

  // 16. Windwheel & Flowers
  drawWindwheel();

  drawFlower(0.0f, 0.0f, 245, 209, 142);
  drawFlower(3.0f, 0.5f, 45, 45, 160);
  drawFlower(-1.5f, -2.0f, 140, 111, 124);
  drawFlower(2.0f, -1.7f, 252, 233, 158);

  // 17. Lanterns (same exact coordinates in Day & Night)
  drawLantern(0.0f, 0.0f, isNight);
  drawLantern(-5.2f, 1.5f, isNight);

  // 18. Ships on the river
  glPushMatrix();
  glTranslatef(shipX, shipY, 0);
  glScalef(shipScale, shipScale, 1);
  drawShip(-3.0f, -0.7f, isNight);
  glPopMatrix();

  drawShip(1.4f, -0.3f, isNight);

  // 19. Small background pine trees
  drawBackTree(0.0f, 0.1f, isNight);
  drawBackTree(0.5f, 0.05f, isNight);
  drawBackTree(1.0f, -0.16f, isNight);
  drawBackTree(1.5f, -0.38f, isNight);
}

// ============================================================================
// CORE GLUT CALLBACKS (DISPLAY, RESHAPE, KEYBOARD, UPDATE, MAIN)
// ============================================================================

void display() {
  glClear(GL_COLOR_BUFFER_BIT);
  glMatrixMode(GL_MODELVIEW);
  glLoadIdentity();

  if (scene == 1) {
    drawDaySky();
    drawLandscape(false);
  } else if (scene == 2) {
    drawNightSky();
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

void dayKeyboard(unsigned char key, int x, int y) {
  switch (key) {
  case 27: // ESC to exit
    exit(0);
    break;
  case 's':
    sunFlag = 0;
    break;
  case 'r':
    sunFlag = 1;
    break;
  case 't':
    turbineRotating = true;
    break;
  case 'p':
    turbineRotating = false;
    break;
  case 'b':
    shipFlag = 0;
    break;
  case 'n':
    shipFlag = 1;
    break;
  case 'k':
    kiteFlag = 0;
    break;
  case 'l':
    kiteFlag = 1;
    break;
  case '8':
    PlaySound("waterfall.wav", NULL, SND_FILENAME | SND_ASYNC | SND_LOOP);
    break;
  case '9':
    PlaySound("background_music.wav", NULL,
              SND_FILENAME | SND_ASYNC | SND_LOOP);
    break;
  case '0':
    PlaySound(NULL, NULL, 0);
    break;
  }
}

void nightKeyboard(unsigned char key, int x, int y) {
  switch (key) {
  case 27: // ESC to exit
    exit(0);
    break;
  case 'f':
    lightOn = false;
    break;
  case 'n':
    lightOn = true;
    break;
  case 'a':
    rocketForward = true;
    rocketBackward = false;
    break;
  case 'd':
    rocketForward = false;
    rocketBackward = true;
    break;
  case 't':
    turbineRotating = true;
    break;
  case 'p':
    turbineRotating = false;
    break;
  case '8':
    PlaySound("waterfall.wav", NULL, SND_FILENAME | SND_ASYNC | SND_LOOP);
    break;
  case '9':
    PlaySound("background_music.wav", NULL,
              SND_FILENAME | SND_ASYNC | SND_LOOP);
    break;
  case '0':
    PlaySound(NULL, NULL, 0);
    break;
  }
}

void keyboard(unsigned char key, int x, int y) {
  switch (key) {
  case '1':
    PlaySound(NULL, NULL, 0);
    scene = 1;
    break;
  case '2':
    PlaySound(NULL, NULL, 0);
    scene = 2;
    break;
  }

  if (scene == 1) {
    dayKeyboard(key, x, y);
  } else if (scene == 2) {
    nightKeyboard(key, x, y);
  }

  glutPostRedisplay();
}

void update(int value) {
  // Shared animations (run smoothly across both Day & Night!)
  if (waterfallFlag == 1) {
    waterfallY -= 0.04f;
    if (waterfallY <= -0.5f) {
      waterfallY = 0.0f;
    }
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

  if (leafSwayFlag) {
    if (leafMovingRight) {
      leafShiftX += 0.001f;
      leafShiftY += 0.0007f;
      if (leafShiftX >= 0.05f) {
        leafMovingRight = false;
      }
    } else {
      leafShiftX -= 0.001f;
      leafShiftY -= 0.0007f;
      if (leafShiftX <= -0.05f) {
        leafMovingRight = true;
      }
    }
  }

  if (bladeOn) {
    bladeAngle += 5.0f;
    if (bladeAngle >= 360.0f) {
      bladeAngle = 0.0f;
    }
  }

  if (sleepingFlag) {
    sleepX += 0.01f;
    sleepY += 0.02f;
    if (sleepY >= 1.8f) {
      sleepX = 0.0f;
      sleepY = 0.0f;
    }
  }

  // Day-only animations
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
  // Night-only animations
  else if (scene == 2) {
    if (moonEyeFlag) {
      moonBlinkTimer++;
      if (moonBlinkTimer >= 50) {
        moonEyelidY = -3.0f;
      }
      if (moonBlinkTimer >= 90) {
        moonEyelidY = 0.0f;
        moonBlinkTimer = 0;
      }
    }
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
    starX1 -= 0.1f;
    starY1 -= 0.1f;
    if (starX1 <= -6.0f) {
      starX1 = 6.0f;
      starY1 = 6.0f;
    }
    starX2 -= 0.1f;
    starY2 -= 0.1f;
    if (starX2 <= -6.0f) {
      starX2 = 10.0f;
      starY2 = 10.0f;
    }
    if (butterflyBobUp) {
      butterflyBobY += 0.0005f;
      if (butterflyBobY >= 0.06f) {
        butterflyBobUp = false;
      }
    } else {
      butterflyBobY -= 0.0005f;
      if (butterflyBobY <= -0.06f) {
        butterflyBobUp = true;
      }
    }
    if (butterflyMoving) {
      butterflyMoveX += 0.008f;
      if (butterflyMoveX >= 2.0f) {
        butterflyMoveX = 0.0f;
        butterflyMoveY = -3.0f;
        butterflyMoving = false;
      }
    } else {
      butterflyMoveY += 0.008f;
      if (butterflyMoveY >= 0.0f) {
        butterflyMoving = true;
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