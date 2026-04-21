#include <GL/glut.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

const float PI = 3.1415926f;

// ---------------- GLOBAL ANIMATION VARIABLES ----------------
float cloudPos1 = 0.0f;
float cloudPos2 = 0.0f;
float cloudPos3 = -0.6f;

float birdPos1 = -1.0f, birdPos2 = -0.2f, birdPos3 = -1.4f;
float birdWingAngle = 0.0f;

float clockSeconds = 0.0f;
float flagWave = 0.0f;
float treeSway = 0.0f;
float playAnimTime = 0.0f;
float studentAnim = 0.0f;

float climberProgress = 0.0f;
float sliderProgress = 0.0f;
float swingAngle = 0.0f;
float slipFallProgress = 0.0f;
bool isSlipping = false;

float jumpRopeAngle = 0.0f;

// ---------------- BASIC TYPES ----------------
struct Point2 {
    float x;
    float y;
};

// ---------------- FORWARD DECLARATIONS ----------------
void drawText(float x, float y, const char* text, void* font);
float getStrokeTextWidth(void* font, const char* text);
void drawStrokeText(const char* text, void* font);
void drawCenteredStrokeTextInBox(float x, float y, float w, float h, const char* text);
void drawFilledCircle(float cx, float cy, float r, int segments = 40);
void drawFilledEllipse(float cx, float cy, float rx, float ry, int segments = 40);
void drawShadow(float cx, float cy, float rx, float ry, float alpha);
void drawGradientQuad(float x1, float y1, float x2, float y2,
    float rTop, float gTop, float bTop,
    float rBot, float gBot, float bBot);
Point2 transformPoint(float px, float py, float tx, float ty, float deg);
void drawSky();
void drawSunGlow();
void drawCloud(float x, float y, float size);
void drawDistantHills();
void drawGround();
void drawPathway();
void drawGrassBlades();
void drawFlower(float x, float y, float phase);
void drawBush(float x, float y, float s);
void drawBird(float x, float y, float wingAngle, float scale, float tilt);
void drawWindow(float x, float y, bool withDivider);
int getBitmapTextWidth(void* font, const char* text);
void drawBitmapTextCentered(float x, float y, const char* text, void* font);
void drawSchoolClock(float cx, float cy, float radius);
void drawWindowStudent(float x, float y, int style, float phase);
void drawSchool();
void drawPineTree(float x, float y, float scale);
void drawBangladeshFlag();
void drawRockWall(float x, float y);
void drawSlide(float x, float y);
void drawTireSwing(float x, float y, float angle);
void drawBlock(float x, float y, float r, float g, float b, float size);
void drawToys(float x, float y);
void drawChildBody(float x, float y, float shirtR, float shirtG, float shirtB, bool facingRight);
void drawClimber(float x, float y, float progress);
void drawSlider(float x, float y, float progress);
void drawSlippingChild(float x, float y, float progress);
void drawToyPlayBlocks();
void drawToyKidFace(bool lookingRight, float smileWidth, float smileHeight);
void drawToyKidTorso(float shirtR, float shirtG, float shirtB);
void drawToyCar(float x, float y, float scale);
void drawToyKidPicking(float x, float y, float phase);
void drawToyKidStacking(float x, float y, float phase);
void drawToyKidReaching(float x, float y, float phase);
Point2 drawJumpRopeTurner(float x, float y, bool isLeftTurner, float leanDeg, float armPhase,
    float shirtR, float shirtG, float shirtB);
void drawJumpRopeJumper(float x, float y, float jumpLift, float phase,
    float shirtR, float shirtG, float shirtB);
void drawJumpRopeScene(float centerX, float centerY);
void display();
void update(int value);
void keyboard(unsigned char key, int x, int y);
void reshape(int w, int h);
void init();

// ---------------- BASIC HELPERS ----------------
void drawText(float x, float y, const char* text, void* font) {
    glRasterPos2f(x, y);
    for (const char* c = text; *c != '\0'; c++) {
        glutBitmapCharacter(font, *c);
    }
}

float getStrokeTextWidth(void* font, const char* text) {
    float width = 0.0f;
    for (const char* c = text; *c != '\0'; c++) {
        width += glutStrokeWidth(font, *c);
    }
    return width;
}

void drawStrokeText(const char* text, void* font) {
    for (const char* c = text; *c != '\0'; c++) {
        glutStrokeCharacter(font, *c);
    }
}

void drawCenteredStrokeTextInBox(float x, float y, float w, float h, const char* text) {
    void* font = GLUT_STROKE_ROMAN;

    float rawW = getStrokeTextWidth(font, text);
    float rawH = 119.05f;
    if (rawW <= 0.0f) return;

    float scaleX = (w * 0.90f) / rawW;
    float scaleY = (h * 0.70f) / rawH;
    float scale = (scaleX < scaleY) ? scaleX : scaleY;

    float finalW = rawW * scale;
    float finalH = rawH * scale;

    float tx = x + (w - finalW) * 0.5f;
    float ty = y + (h - finalH) * 0.5f;

    glPushMatrix();
    glTranslatef(tx, ty, 0.0f);
    glScalef(scale, scale, 1.0f);
    glLineWidth(1.3f);
    drawStrokeText(text, font);
    glPopMatrix();
}

void drawFilledCircle(float cx, float cy, float r, int segments) {
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(cx, cy);
    for (int i = 0; i <= segments; i++) {
        float a = 2.0f * PI * i / segments;
        glVertex2f(cx + r * cosf(a), cy + r * sinf(a));
    }
    glEnd();
}

void drawFilledEllipse(float cx, float cy, float rx, float ry, int segments) {
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(cx, cy);
    for (int i = 0; i <= segments; i++) {
        float a = 2.0f * PI * i / segments;
        glVertex2f(cx + rx * cosf(a), cy + ry * sinf(a));
    }
    glEnd();
}

void drawShadow(float cx, float cy, float rx, float ry, float alpha) {
    glColor4f(0.0f, 0.0f, 0.0f, alpha * 0.45f);
    drawFilledEllipse(cx + rx * 0.10f, cy - ry * 0.08f, rx * 1.18f, ry * 1.25f, 28);

    glColor4f(0.0f, 0.0f, 0.0f, alpha);
    drawFilledEllipse(cx + rx * 0.06f, cy, rx, ry, 28);
}

void drawGradientQuad(float x1, float y1, float x2, float y2,
    float rTop, float gTop, float bTop,
    float rBot, float gBot, float bBot) {
    glBegin(GL_QUADS);
    glColor3f(rTop, gTop, bTop); glVertex2f(x1, y2);
    glColor3f(rTop, gTop, bTop); glVertex2f(x2, y2);
    glColor3f(rBot, gBot, bBot); glVertex2f(x2, y1);
    glColor3f(rBot, gBot, bBot); glVertex2f(x1, y1);
    glEnd();
}

Point2 transformPoint(float px, float py, float tx, float ty, float deg) {
    float rad = deg * PI / 180.0f;
    Point2 p;
    p.x = tx + px * cosf(rad) - py * sinf(rad);
    p.y = ty + px * sinf(rad) + py * cosf(rad);
    return p;
}

// ---------------- BACKGROUND ----------------
void drawSky() {
    drawGradientQuad(-1.0f, -1.0f, 1.0f, 1.0f,
        0.16f, 0.38f, 0.78f,
        0.83f, 0.95f, 1.0f);

    glColor4f(1.0f, 0.83f, 0.55f, 0.16f);
    drawFilledEllipse(0.55f, 0.62f, 0.95f, 0.35f, 80);

    glColor4f(1.0f, 0.74f, 0.46f, 0.08f);
    drawFilledEllipse(0.10f, 0.84f, 1.05f, 0.22f, 80);

    glColor4f(0.72f, 0.84f, 0.96f, 0.10f);
    drawFilledEllipse(0.0f, 0.10f, 1.05f, 0.26f, 80);
}

void drawSunGlow() {
    float sx = 0.72f;
    float sy = 0.76f + 0.015f * sinf(playAnimTime * 0.5f);

    glColor4f(1.0f, 0.95f, 0.6f, 0.12f);
    drawFilledCircle(sx, sy, 0.16f, 50);

    glColor4f(1.0f, 0.92f, 0.45f, 0.20f);
    drawFilledCircle(sx, sy, 0.11f, 50);

    glColor3f(1.0f, 0.88f, 0.22f);
    drawFilledCircle(sx, sy, 0.06f, 40);
}

void drawCloud(float x, float y, float size) {
    float bob = 0.006f * sinf(playAnimTime * 0.9f + x * 3.0f);

    glColor4f(1.0f, 1.0f, 1.0f, 0.96f);
    drawFilledCircle(x, y + bob, 0.08f * size, 24);
    drawFilledCircle(x - 0.07f * size, y - 0.02f * size + bob, 0.07f * size, 24);
    drawFilledCircle(x + 0.07f * size, y - 0.01f * size + bob, 0.07f * size, 24);
    drawFilledCircle(x - 0.03f * size, y + 0.03f * size + bob, 0.06f * size, 24);
    drawFilledCircle(x + 0.04f * size, y + 0.02f * size + bob, 0.065f * size, 24);

    glColor4f(0.82f, 0.88f, 0.95f, 0.45f);
    drawFilledEllipse(x, y - 0.03f * size + bob, 0.13f * size, 0.04f * size, 24);
}

void drawDistantHills() {
    glColor3f(0.55f, 0.78f, 0.52f);
    glBegin(GL_POLYGON);
    glVertex2f(-1.0f, -0.10f);
    glVertex2f(-0.84f, -0.02f);
    glVertex2f(-0.65f, 0.07f);
    glVertex2f(-0.46f, -0.01f);
    glVertex2f(-0.22f, 0.09f);
    glVertex2f(0.02f, -0.02f);
    glVertex2f(0.22f, 0.10f);
    glVertex2f(0.48f, -0.01f);
    glVertex2f(0.74f, 0.08f);
    glVertex2f(1.0f, -0.05f);
    glVertex2f(1.0f, -0.34f);
    glVertex2f(-1.0f, -0.34f);
    glEnd();

    glColor3f(0.43f, 0.67f, 0.44f);
    glBegin(GL_POLYGON);
    glVertex2f(-1.0f, -0.18f);
    glVertex2f(-0.74f, -0.06f);
    glVertex2f(-0.46f, 0.00f);
    glVertex2f(-0.18f, -0.12f);
    glVertex2f(0.10f, 0.02f);
    glVertex2f(0.36f, -0.08f);
    glVertex2f(0.64f, 0.01f);
    glVertex2f(1.0f, -0.12f);
    glVertex2f(1.0f, -0.35f);
    glVertex2f(-1.0f, -0.35f);
    glEnd();
}

void drawGround() {
    glBegin(GL_QUADS);
    glColor3f(0.56f, 0.84f, 0.30f); glVertex2f(-1.2f, -0.35f);
    glColor3f(0.50f, 0.80f, 0.24f); glVertex2f(1.2f, -0.35f);
    glColor3f(0.22f, 0.54f, 0.15f); glVertex2f(1.2f, -0.60f);
    glColor3f(0.21f, 0.56f, 0.15f); glVertex2f(-1.2f, -0.60f);
    glEnd();

    glColor4f(0.82f, 0.94f, 0.58f, 0.08f);
    drawFilledEllipse(-0.30f, -0.39f, 0.48f, 0.06f, 40);
    drawFilledEllipse(0.55f, -0.41f, 0.40f, 0.05f, 40);

    glColor4f(0.14f, 0.36f, 0.12f, 0.08f);
    drawFilledEllipse(-0.68f, -0.50f, 0.22f, 0.04f, 30);
    drawFilledEllipse(0.12f, -0.54f, 0.30f, 0.05f, 30);
}

void drawPathway() {
    glBegin(GL_QUADS);
    glColor3f(0.92f, 0.90f, 0.74f); glVertex2f(-1.2f, -0.60f);
    glColor3f(0.89f, 0.86f, 0.70f); glVertex2f(1.2f, -0.60f);
    glColor3f(0.82f, 0.79f, 0.63f); glVertex2f(1.2f, -1.0f);
    glColor3f(0.85f, 0.82f, 0.66f); glVertex2f(-1.2f, -1.0f);
    glEnd();

    glColor4f(0.76f, 0.72f, 0.56f, 0.16f);
    glBegin(GL_QUADS);
    glVertex2f(-1.2f, -0.60f); glVertex2f(1.2f, -0.60f);
    glVertex2f(1.2f, -0.64f); glVertex2f(-1.2f, -0.64f);
    glEnd();

    glColor4f(0.66f, 0.62f, 0.48f, 0.10f);
    drawFilledEllipse(-0.72f, -0.78f, 0.18f, 0.035f, 24);
    drawFilledEllipse(0.10f, -0.86f, 0.22f, 0.040f, 24);
    drawFilledEllipse(0.72f, -0.74f, 0.16f, 0.030f, 24);

    for (int i = 0; i < 16; i++) {
        float px = -0.95f + i * 0.13f;
        float py = -0.72f - 0.06f * ((i % 3) * 0.5f);
        glColor3f(0.72f, 0.68f, 0.54f);
        drawFilledEllipse(px, py, 0.006f, 0.004f, 10);
    }
}

void drawGrassBlades() {
    for (int i = 0; i < 62; i++) {
        float x = -0.99f + i * 0.033f;
        float localBoost = 0.0f;
        if (fabsf(x - 0.32f) < 0.12f) localBoost += 0.003f * sinf(swingAngle * 2.2f + i * 0.2f);
        if (fabsf(x - 0.82f) < 0.15f) localBoost += 0.004f * sinf(jumpRopeAngle * 2.0f + i * 0.15f);
        if (fabsf(x - 0.02f) < 0.28f) localBoost += 0.002f * sinf(playAnimTime * 3.0f + i * 0.3f);

        float sway = 0.007f * sinf(playAnimTime * 2.0f + i * 0.55f) + localBoost;
        float h = 0.013f + 0.010f * (i % 3);

        glColor3f(0.14f, 0.52f, 0.14f);
        glBegin(GL_TRIANGLES);
        glVertex2f(x, -0.35f);
        glVertex2f(x + 0.006f + sway, -0.35f + h);
        glVertex2f(x + 0.012f, -0.35f);
        glEnd();
    }

    for (int i = 0; i < 26; i++) {
        float x = -0.98f + i * 0.078f;
        float sway = 0.004f * sinf(playAnimTime * 2.4f + i * 0.7f);
        glColor4f(0.16f, 0.46f, 0.14f, 0.42f);
        glBegin(GL_TRIANGLES);
        glVertex2f(x, -0.60f);
        glVertex2f(x + 0.010f + sway, -0.575f);
        glVertex2f(x + 0.018f, -0.60f);
        glEnd();
    }
}

void drawFlower(float x, float y, float phase) {
    float bob = 0.004f * sinf(playAnimTime * 2.0f + phase);

    glColor3f(0.18f, 0.55f, 0.18f);
    glBegin(GL_LINES);
    glVertex2f(x, y);
    glVertex2f(x, y + 0.03f + bob);
    glEnd();

    glColor3f(1.0f, 0.72f, 0.82f);
    drawFilledCircle(x, y + 0.034f + bob, 0.006f, 8);
    glColor3f(1.0f, 0.92f, 0.22f);
    drawFilledCircle(x, y + 0.034f + bob, 0.003f, 8);
}

void drawBush(float x, float y, float s) {
    glColor3f(0.15f, 0.50f, 0.15f);
    drawFilledEllipse(x, y, 0.07f * s, 0.04f * s, 24);
    drawFilledEllipse(x - 0.05f * s, y + 0.01f * s, 0.05f * s, 0.035f * s, 24);
    drawFilledEllipse(x + 0.05f * s, y + 0.01f * s, 0.05f * s, 0.035f * s, 24);
    glColor3f(0.24f, 0.64f, 0.20f);
    drawFilledEllipse(x, y + 0.02f * s, 0.05f * s, 0.024f * s, 20);
}

// ---------------- BIRDS ----------------
void drawBird(float x, float y, float wingAngle, float scale, float tilt) {
    glPushMatrix();
    glTranslatef(x, y, 0.0f);
    glRotatef(tilt, 0.0f, 0.0f, 1.0f);
    glScalef(scale, scale, 1.0f);

    glColor3f(0.10f, 0.10f, 0.10f);
    float farWingY = sinf(wingAngle) * 0.08f;
    glBegin(GL_TRIANGLES);
    glVertex2f(0.005f, 0.0f);
    glVertex2f(-0.025f, 0.0f);
    glVertex2f(-0.045f, farWingY * 0.80f);
    glEnd();

    glColor3f(0.12f, 0.12f, 0.12f);
    glBegin(GL_TRIANGLES);
    glVertex2f(-0.025f, 0.0f);
    glVertex2f(-0.070f, 0.013f + sinf(wingAngle * 0.5f) * 0.006f);
    glVertex2f(-0.070f, -0.013f + sinf(wingAngle * 0.5f) * 0.006f);
    glEnd();

    glColor3f(0.18f, 0.18f, 0.18f);
    drawFilledEllipse(0.0f, 0.0f, 0.032f, 0.016f, 20);

    glColor3f(0.28f, 0.28f, 0.28f);
    drawFilledEllipse(0.004f, -0.002f, 0.018f, 0.008f, 14);

    glColor3f(0.18f, 0.18f, 0.18f);
    drawFilledCircle(0.030f, 0.005f, 0.012f, 12);

    glColor3f(1.0f, 1.0f, 1.0f);
    drawFilledCircle(0.034f, 0.008f, 0.0035f, 8);
    glColor3f(0.0f, 0.0f, 0.0f);
    drawFilledCircle(0.035f, 0.008f, 0.0018f, 8);

    glColor3f(0.95f, 0.65f, 0.10f);
    glBegin(GL_TRIANGLES);
    glVertex2f(0.040f, 0.010f);
    glVertex2f(0.060f, 0.002f);
    glVertex2f(0.040f, -0.002f);
    glEnd();

    glColor3f(0.22f, 0.22f, 0.22f);
    float nearWingY = sinf(wingAngle) * 0.10f;
    glBegin(GL_TRIANGLES);
    glVertex2f(0.015f, 0.004f);
    glVertex2f(-0.025f, 0.004f);
    glVertex2f(-0.050f, nearWingY);
    glEnd();

    glPopMatrix();
}

// ---------------- SCHOOL ----------------

int getBitmapTextWidth(void* font, const char* text) {
    int width = 0;
    for (const char* c = text; *c != '\0'; c++) {
        width += glutBitmapWidth(font, *c);
    }
    return width;
}


void drawBitmapTextCentered(float x, float y, const char* text, void* font) {
    GLint vp[4];
    glGetIntegerv(GL_VIEWPORT, vp);
    float worldPerPixelX = 2.0f / (float)vp[2];
    int width = getBitmapTextWidth(font, text);
    glRasterPos2f(x - 0.5f * width * worldPerPixelX, y);
    for (const char* c = text; *c != '\0'; c++) {
        glutBitmapCharacter(font, *c);
    }
}

void drawWindow(float x, float y, bool withDivider) {
    glColor3f(0.18f, 0.34f, 0.55f);
    glBegin(GL_QUADS);
    glVertex2f(x, y);
    glVertex2f(x + 0.12f, y);
    glVertex2f(x + 0.12f, y + 0.15f);
    glVertex2f(x, y + 0.15f);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(0.82f, 0.95f, 1.0f);  glVertex2f(x + 0.01f, y + 0.14f);
    glColor3f(0.56f, 0.78f, 0.92f); glVertex2f(x + 0.11f, y + 0.14f);
    glColor3f(0.68f, 0.86f, 0.96f); glVertex2f(x + 0.11f, y + 0.01f);
    glColor3f(0.75f, 0.90f, 0.98f); glVertex2f(x + 0.01f, y + 0.01f);
    glEnd();

    if (withDivider) {
        glColor3f(0.22f, 0.40f, 0.62f);
        glLineWidth(2.0f);
        glBegin(GL_LINES);
        glVertex2f(x + 0.06f, y);
        glVertex2f(x + 0.06f, y + 0.15f);
        glEnd();
    }
}


void drawSchoolClock(float cx, float cy, float radius) {
    // subtle shadow
    drawShadow(cx, cy - radius * 0.95f, radius * 0.72f, radius * 0.16f, 0.10f);

    // thin outer rim and white dial
    glColor3f(0.10f, 0.10f, 0.10f);
    drawFilledCircle(cx, cy, radius * 1.08f, 72);
    glColor3f(0.96f, 0.96f, 0.96f);
    drawFilledCircle(cx, cy, radius, 72);

    // minute and hour tick marks
    for (int i = 0; i < 60; i++) {
        float a = i * 6.0f * PI / 180.0f;
        float outer = radius * 0.84f;
        float inner = (i % 5 == 0) ? radius * 0.70f : radius * 0.77f;

        float x1 = cx + sinf(a) * inner;
        float y1 = cy + cosf(a) * inner;
        float x2 = cx + sinf(a) * outer;
        float y2 = cy + cosf(a) * outer;

        glColor3f(0.12f, 0.12f, 0.12f);
        glLineWidth((i % 5 == 0) ? 1.8f : 1.0f);
        glBegin(GL_LINES);
        glVertex2f(x1, y1);
        glVertex2f(x2, y2);
        glEnd();
    }

    // only 12, 3, 6, 9 numerals
    void* font = GLUT_BITMAP_HELVETICA_18;
    glColor3f(0.08f, 0.08f, 0.08f);
    drawBitmapTextCentered(cx, cy + radius * 0.57f - 0.010f, "12", font);
    drawBitmapTextCentered(cx + radius * 0.58f, cy - 0.010f, "3", font);
    drawBitmapTextCentered(cx, cy - radius * 0.61f - 0.006f, "6", font);
    drawBitmapTextCentered(cx - radius * 0.58f, cy - 0.010f, "9", font);

    // smooth hands using existing time variable
    float minuteAngle = clockSeconds * 6.0f * PI / 180.0f;
    float hourAngle = clockSeconds * 0.5f * PI / 180.0f;
    float secondAngle = clockSeconds * PI / 180.0f;

    // hour hand
    glColor3f(0.10f, 0.10f, 0.10f);
    glLineWidth(4.0f);
    glBegin(GL_LINES);
    glVertex2f(cx, cy);
    glVertex2f(cx + sinf(hourAngle) * radius * 0.36f,
        cy + cosf(hourAngle) * radius * 0.36f);
    glEnd();

    // minute hand
    glLineWidth(3.0f);
    glBegin(GL_LINES);
    glVertex2f(cx, cy);
    glVertex2f(cx + sinf(minuteAngle) * radius * 0.58f,
        cy + cosf(minuteAngle) * radius * 0.58f);
    glEnd();

    // optional thin second hand
    glColor3f(0.55f, 0.55f, 0.55f);
    glLineWidth(1.2f);
    glBegin(GL_LINES);
    glVertex2f(cx - sinf(secondAngle) * radius * 0.10f,
        cy - cosf(secondAngle) * radius * 0.10f);
    glVertex2f(cx + sinf(secondAngle) * radius * 0.66f,
        cy + cosf(secondAngle) * radius * 0.66f);
    glEnd();

    // center pin
    glColor3f(0.22f, 0.18f, 0.10f);
    drawFilledCircle(cx, cy, radius * 0.05f, 20);
}

void drawWindowStudent(float x, float y, int style, float phase) {
    float left = x + 0.012f;
    float right = x + 0.108f;
    float bottom = y + 0.012f;
    float top = y + 0.138f;
    float cx = x + 0.060f;
    float baseY = y + 0.028f;

    glBegin(GL_QUADS);
    if (style == 0) {
        glColor3f(0.98f, 0.90f, 0.26f); glVertex2f(left, bottom);
        glColor3f(0.14f, 0.70f, 0.96f); glVertex2f(right, bottom);
        glColor3f(0.12f, 0.54f, 0.92f); glVertex2f(right, top);
        glColor3f(1.00f, 0.94f, 0.30f); glVertex2f(left, top);
    }
    else if (style == 1) {
        glColor3f(0.72f, 0.20f, 0.82f); glVertex2f(left, bottom);
        glColor3f(0.14f, 0.78f, 0.92f); glVertex2f(right, bottom);
        glColor3f(0.10f, 0.66f, 0.84f); glVertex2f(right, top);
        glColor3f(0.86f, 0.32f, 0.86f); glVertex2f(left, top);
    }
    else if (style == 2) {
        glColor3f(0.98f, 0.54f, 0.82f); glVertex2f(left, bottom);
        glColor3f(0.98f, 0.68f, 0.86f); glVertex2f(right, bottom);
        glColor3f(0.92f, 0.38f, 0.74f); glVertex2f(right, top);
        glColor3f(1.00f, 0.72f, 0.90f); glVertex2f(left, top);
    }
    else {
        glColor3f(0.54f, 0.92f, 0.28f); glVertex2f(left, bottom);
        glColor3f(0.98f, 0.78f, 0.26f); glVertex2f(right, bottom);
        glColor3f(0.96f, 0.58f, 0.20f); glVertex2f(right, top);
        glColor3f(0.62f, 0.96f, 0.34f); glVertex2f(left, top);
    }
    glEnd();

    float freqBase = 1.7f + 0.18f * style;
    float sway = 0.004f * sinf(studentAnim * freqBase + phase * 1.2f);
    float reactWave = (isSlipping && x > 0.20f) ? 0.010f : 0.0f;
    float wave = (0.010f + 0.002f * style) * sinf(studentAnim * (2.2f + 0.22f * style) + phase) + reactWave;
    float blink = sinf(studentAnim * (2.6f + 0.14f * style) + phase * 0.9f);
    bool eyesClosed = blink > 0.988f;
    float peekShift = (style == 1) ? -0.018f + 0.006f * sinf(studentAnim * 1.6f + phase) : 0.0f;

    glPushMatrix();
    glTranslatef(cx + peekShift, baseY + sway, 0.0f);

    if (style == 0) glColor3f(0.96f, 0.26f, 0.20f);
    else if (style == 1) glColor3f(0.22f, 0.78f, 0.92f);
    else if (style == 2) glColor3f(0.24f, 0.72f, 0.94f);
    else glColor3f(0.76f, 0.34f, 0.86f);
    glBegin(GL_QUADS);
    glVertex2f(-0.028f, -0.008f);
    glVertex2f(0.028f, -0.008f);
    glVertex2f(0.022f, 0.045f);
    glVertex2f(-0.022f, 0.045f);
    glEnd();

    glColor3f(1.0f, 0.86f, 0.72f);
    drawFilledCircle(0.0f, 0.070f, 0.030f, 18);

    if (style == 2) {
        glColor3f(0.28f, 0.10f, 0.10f);
        drawFilledCircle(-0.022f, 0.082f, 0.014f, 10);
        drawFilledCircle(0.022f, 0.082f, 0.014f, 10);
        glColor3f(0.94f, 0.18f, 0.36f);
        drawFilledCircle(-0.036f, 0.098f, 0.010f, 8);
        drawFilledCircle(0.036f, 0.098f, 0.010f, 8);
    }
    else if (style == 3) {
        glColor3f(0.98f, 0.54f, 0.08f);
        drawFilledEllipse(0.0f, 0.090f, 0.032f, 0.018f, 18);
    }
    else {
        glColor3f(0.58f, 0.30f, 0.10f);
        drawFilledEllipse(0.0f, 0.090f, 0.032f, 0.018f, 18);
    }

    glColor3f(0.0f, 0.0f, 0.0f);
    if (eyesClosed) {
        glBegin(GL_LINES);
        glVertex2f(-0.010f, 0.074f); glVertex2f(-0.002f, 0.074f);
        glVertex2f(0.002f, 0.074f); glVertex2f(0.010f, 0.074f);
        glEnd();
    }
    else {
        drawFilledCircle(-0.010f, 0.074f, 0.0030f, 8);
        drawFilledCircle(0.010f, 0.074f, 0.0030f, 8);
    }

    glColor3f(0.92f, 0.28f, 0.34f);
    glBegin(GL_LINE_STRIP);
    for (int i = 0; i <= 8; i++) {
        float a = PI + i * PI / 8.0f;
        glVertex2f(0.0f + 0.010f * cosf(a), 0.060f + 0.006f * sinf(a));
    }
    glEnd();

    glColor3f(1.0f, 0.86f, 0.72f);
    glLineWidth(3.0f);
    if (style == 0) {
        glBegin(GL_LINES);
        glVertex2f(-0.020f, 0.028f); glVertex2f(-0.040f, 0.010f);
        glVertex2f(0.020f, 0.028f); glVertex2f(0.036f, 0.060f + wave);
        glEnd();
    }
    else if (style == 1) {
        glBegin(GL_LINES);
        glVertex2f(-0.018f, 0.028f); glVertex2f(-0.030f, 0.010f);
        glVertex2f(0.018f, 0.028f); glVertex2f(0.030f, 0.016f);
        glEnd();
    }
    else if (style == 2) {
        glBegin(GL_LINES);
        glVertex2f(-0.020f, 0.028f); glVertex2f(-0.038f, 0.072f + wave * 0.6f);
        glVertex2f(0.020f, 0.028f); glVertex2f(0.038f, 0.018f);
        glEnd();
    }
    else {
        glBegin(GL_LINES);
        glVertex2f(-0.020f, 0.028f); glVertex2f(-0.038f, 0.008f);
        glVertex2f(0.020f, 0.028f); glVertex2f(0.042f, 0.050f + wave * 0.4f);
        glEnd();
    }

    glPopMatrix();
}

void drawSchool() {
    drawShadow(0.0f, -0.35f, 0.65f, 0.04f, 0.18f);

    glColor3f(0.93f, 0.93f, 0.93f);
    glBegin(GL_QUADS);
    glVertex2f(-0.7f, -0.3f);
    glVertex2f(-0.15f, -0.3f);
    glVertex2f(-0.15f, 0.2f);
    glVertex2f(-0.7f, 0.2f);
    glEnd();

    glBegin(GL_QUADS);
    glVertex2f(0.15f, -0.3f);
    glVertex2f(0.7f, -0.3f);
    glVertex2f(0.7f, 0.2f);
    glVertex2f(0.15f, 0.2f);
    glEnd();

    glColor3f(0.88f, 0.88f, 0.88f);
    glBegin(GL_QUADS);
    glVertex2f(-0.18f, -0.35f);
    glVertex2f(0.18f, -0.35f);
    glVertex2f(0.18f, 0.45f);
    glVertex2f(-0.18f, 0.45f);
    glEnd();

    glColor4f(1.0f, 1.0f, 1.0f, 0.12f);
    glBegin(GL_QUADS);
    glVertex2f(-0.68f, -0.28f);
    glVertex2f(-0.60f, -0.28f);
    glVertex2f(-0.60f, 0.18f);
    glVertex2f(-0.68f, 0.18f);
    glEnd();

    glColor3f(0.55f, 0.55f, 0.55f);
    glBegin(GL_QUADS);
    glVertex2f(-0.75f, -0.05f); glVertex2f(-0.15f, -0.05f);
    glVertex2f(-0.15f, -0.02f); glVertex2f(-0.75f, -0.02f);
    glEnd();

    glBegin(GL_QUADS);
    glVertex2f(0.15f, -0.05f); glVertex2f(0.75f, -0.05f);
    glVertex2f(0.75f, -0.02f); glVertex2f(0.15f, -0.02f);
    glEnd();

    glColor3f(0.80f, 0.12f, 0.20f);
    glBegin(GL_TRIANGLES);
    glVertex2f(-0.22f, 0.45f);
    glVertex2f(0.22f, 0.45f);
    glVertex2f(0.0f, 0.65f);
    glEnd();

    glBegin(GL_QUADS);
    glVertex2f(-0.75f, 0.2f); glVertex2f(-0.15f, 0.2f);
    glVertex2f(-0.10f, 0.35f); glVertex2f(-0.70f, 0.35f);
    glEnd();

    glBegin(GL_QUADS);
    glVertex2f(0.15f, 0.2f); glVertex2f(0.75f, 0.2f);
    glVertex2f(0.70f, 0.35f); glVertex2f(0.10f, 0.35f);
    glEnd();

    drawWindow(-0.6f, -0.2f, true);
    drawWindow(-0.4f, -0.2f, true);
    drawWindow(-0.6f, 0.02f, true);
    drawWindow(-0.4f, 0.02f, true);

    drawWindow(0.28f, -0.2f, true);
    drawWindow(0.48f, -0.2f, true);
    drawWindow(0.28f, 0.02f, true);
    drawWindow(0.48f, 0.02f, true);

    drawWindow(-0.06f, 0.02f, true);
    drawWindow(-0.06f, -0.2f, false);

    glColor4f(1.0f, 1.0f, 1.0f, 0.08f);
    glBegin(GL_QUADS);
    glVertex2f(-0.68f, 0.15f); glVertex2f(0.68f, 0.15f);
    glVertex2f(0.68f, 0.18f);  glVertex2f(-0.68f, 0.18f);
    glEnd();

    glColor4f(0.10f, 0.10f, 0.10f, 0.08f);
    glBegin(GL_QUADS);
    glVertex2f(-0.74f, 0.33f); glVertex2f(0.74f, 0.33f);
    glVertex2f(0.70f, 0.30f);  glVertex2f(-0.70f, 0.30f);
    glEnd();

    glColor3f(0.78f, 0.78f, 0.78f);
    glBegin(GL_QUADS);
    glVertex2f(-0.11f, -0.35f); glVertex2f(0.11f, -0.35f);
    glVertex2f(0.11f, -0.32f);  glVertex2f(-0.11f, -0.32f);
    glEnd();

    drawWindowStudent(-0.6f, 0.02f, 0, 0.0f);
    drawWindowStudent(0.48f, 0.02f, 1, 1.2f);
    drawWindowStudent(-0.4f, -0.2f, 2, 2.2f);
    drawWindowStudent(0.28f, -0.2f, 3, 3.0f);

    glColor3f(0.08f, 0.18f, 0.35f);
    drawCenteredStrokeTextInBox(-0.05f, -0.12f, 0.10f, 0.05f, "PRIMARY");
    drawCenteredStrokeTextInBox(-0.05f, -0.17f, 0.10f, 0.05f, "SCHOOL");

    drawSchoolClock(0.0f, 0.3f, 0.080f);
}

// ---------------- TREES ----------------
void drawPineTree(float x, float y, float scale) {
    float sway = sinf(treeSway + x * 5.0f) * 0.02f * scale;

    drawShadow(x, y - 0.01f, 0.11f * scale, 0.022f * scale, 0.16f);

    glColor3f(0.44f, 0.28f, 0.12f);
    glBegin(GL_QUADS);
    glVertex2f(x - 0.03f * scale, y);
    glVertex2f(x + 0.03f * scale, y);
    glVertex2f(x + 0.03f * scale, y + 0.15f * scale);
    glVertex2f(x - 0.03f * scale, y + 0.15f * scale);
    glEnd();

    glColor3f(0.09f, 0.34f, 0.10f);
    glBegin(GL_TRIANGLES);
    glVertex2f(x - 0.16f * scale + sway, y + 0.08f * scale);
    glVertex2f(x + 0.16f * scale + sway, y + 0.08f * scale);
    glVertex2f(x + sway, y + 0.34f * scale);

    glVertex2f(x - 0.13f * scale + sway * 0.7f, y + 0.18f * scale);
    glVertex2f(x + 0.13f * scale + sway * 0.7f, y + 0.18f * scale);
    glVertex2f(x + sway * 0.7f, y + 0.46f * scale);

    glVertex2f(x - 0.10f * scale + sway * 0.4f, y + 0.30f * scale);
    glVertex2f(x + 0.10f * scale + sway * 0.4f, y + 0.30f * scale);
    glVertex2f(x + sway * 0.4f, y + 0.58f * scale);
    glEnd();

    glColor4f(0.28f, 0.72f, 0.26f, 0.25f);
    glBegin(GL_TRIANGLES);
    glVertex2f(x - 0.08f * scale + sway * 0.4f, y + 0.26f * scale);
    glVertex2f(x + 0.01f * scale + sway * 0.4f, y + 0.26f * scale);
    glVertex2f(x - 0.02f * scale + sway * 0.4f, y + 0.48f * scale);
    glEnd();
}

// ---------------- FLAG ----------------
void drawBangladeshFlag() {
    glColor3f(0.62f, 0.62f, 0.62f);
    glBegin(GL_QUADS);
    glVertex2f(-0.84f, -0.40f); glVertex2f(-0.78f, -0.40f);
    glVertex2f(-0.77f, -0.36f); glVertex2f(-0.85f, -0.36f);
    glEnd();

    glColor3f(0.74f, 0.74f, 0.74f);
    glBegin(GL_QUADS);
    glVertex2f(-0.82f, -0.36f); glVertex2f(-0.80f, -0.36f);
    glVertex2f(-0.80f, 0.60f);  glVertex2f(-0.82f, 0.60f);
    glEnd();

    glColor3f(0.86f, 0.86f, 0.86f);
    drawFilledCircle(-0.81f, 0.615f, 0.015f, 12);

    float startX = -0.80f;
    float startY = 0.58f;
    float flagWidth = 0.35f;
    float flagHeight = 0.22f;
    int segments = 24;

    glColor4f(0.78f, 0.78f, 0.78f, 0.60f);
    glLineWidth(1.2f);
    glBegin(GL_LINE_STRIP);
    for (int i = 0; i <= 12; i++) {
        float t = (float)i / 12.0f;
        float ry = 0.60f - t * 0.03f;
        float rx = -0.80f + 0.0035f * sinf(flagWave * 3.0f + t * 4.0f);
        glVertex2f(rx, ry);
    }
    glEnd();

    glBegin(GL_QUAD_STRIP);
    for (int i = 0; i <= segments; i++) {
        float t = (float)i / (float)segments;
        float x = startX + t * flagWidth;

        float wave1 = sinf(flagWave * 4.0f - t * 6.2f) * 0.040f * t;
        float wave2 = cosf(flagWave * 2.0f + t * 8.0f) * 0.006f * t;
        float fold = wave1 + wave2;

        float yTop = startY + fold + 0.005f * t;
        float yBottom = startY - flagHeight + fold - 0.005f * t;

        glColor3f(0.00f, 0.43f + 0.02f * (1.0f - t), 0.24f);
        glVertex2f(x, yTop);
        glColor3f(0.00f, 0.37f + 0.015f * (1.0f - t), 0.20f);
        glVertex2f(x, yBottom);
    }
    glEnd();

    glColor4f(0.22f, 0.60f, 0.34f, 0.18f);
    glBegin(GL_LINE_STRIP);
    for (int i = 0; i <= segments; i++) {
        float t = (float)i / (float)segments;
        float x = startX + t * flagWidth;
        float wave1 = sinf(flagWave * 4.0f - t * 6.2f) * 0.040f * t;
        float wave2 = cosf(flagWave * 2.0f + t * 8.0f) * 0.006f * t;
        glVertex2f(x, startY - 0.045f + wave1 + wave2);
    }
    glEnd();

    float circleT = 0.40f;
    float circleX = startX + circleT * flagWidth;
    float cWave1 = sinf(flagWave * 4.0f - circleT * 6.2f) * 0.040f * circleT;
    float cWave2 = cosf(flagWave * 2.0f + circleT * 8.0f) * 0.006f * circleT;
    float circleY = startY - flagHeight * 0.5f + cWave1 + cWave2;

    glColor3f(0.96f, 0.17f, 0.22f);
    drawFilledCircle(circleX, circleY, 0.040f, 28);
}

// ---------------- PLAYGROUND EQUIPMENT ----------------
void drawRockWall(float x, float y) {
    drawShadow(x + 0.11f, y - 0.005f, 0.14f, 0.02f, 0.14f);

    glColor3f(0.68f, 0.68f, 0.68f);
    glBegin(GL_POLYGON);
    glVertex2f(x, y);
    glVertex2f(x + 0.28f, y);
    glVertex2f(x + 0.22f, y + 0.40f);
    glVertex2f(x, y + 0.40f);
    glEnd();

    glColor4f(1.0f, 1.0f, 1.0f, 0.10f);
    glBegin(GL_POLYGON);
    glVertex2f(x + 0.03f, y + 0.02f);
    glVertex2f(x + 0.09f, y + 0.02f);
    glVertex2f(x + 0.14f, y + 0.32f);
    glVertex2f(x + 0.08f, y + 0.32f);
    glEnd();

    float colors[][3] = {
        {1.0f, 0.3f, 0.3f},
        {0.3f, 0.3f, 1.0f},
        {0.3f, 1.0f, 0.3f},
        {1.0f, 1.0f, 0.3f},
        {1.0f, 0.5f, 0.0f},
        {0.8f, 0.2f, 0.8f}
    };

    for (int i = 0; i < 7; i++) {
        for (int j = 0; j < 3; j++) {
            glColor3fv(colors[(i + j) % 6]);
            float holdX = x + 0.04f + (i * 0.028f);
            float holdY = y + 0.06f + (j * 0.11f);
            drawFilledCircle(holdX, holdY, 0.012f, 10);
        }
    }
}

void drawSlide(float x, float y) {
    drawShadow(x + 0.18f, y - 0.01f, 0.18f, 0.02f, 0.14f);

    glColor3f(0.66f, 0.66f, 0.66f);
    glLineWidth(4.0f);
    glBegin(GL_LINES);
    glVertex2f(x + 0.05f, y); glVertex2f(x + 0.05f, y + 0.35f);
    glVertex2f(x + 0.15f, y); glVertex2f(x + 0.15f, y + 0.35f);
    for (int i = 0; i < 5; i++) {
        float rungY = y + (i * 0.07f);
        glVertex2f(x + 0.05f, rungY);
        glVertex2f(x + 0.15f, rungY);
    }
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(1.0f, 0.83f, 0.24f); glVertex2f(x + 0.15f, y + 0.35f);
    glColor3f(1.0f, 0.76f, 0.18f); glVertex2f(x + 0.35f, y);
    glColor3f(0.95f, 0.68f, 0.12f); glVertex2f(x + 0.40f, y);
    glColor3f(1.0f, 0.86f, 0.28f); glVertex2f(x + 0.20f, y + 0.35f);
    glEnd();

    glColor3f(0.84f, 0.84f, 0.84f);
    glLineWidth(3.0f);
    glBegin(GL_LINES);
    glVertex2f(x + 0.15f, y + 0.35f); glVertex2f(x + 0.35f, y);
    glVertex2f(x + 0.20f, y + 0.35f); glVertex2f(x + 0.40f, y);
    glEnd();

    glColor3f(0.55f, 0.34f, 0.14f);
    glBegin(GL_QUADS);
    glVertex2f(x, y + 0.33f);
    glVertex2f(x + 0.22f, y + 0.33f);
    glVertex2f(x + 0.22f, y + 0.37f);
    glVertex2f(x, y + 0.37f);
    glEnd();
}

void drawTireSwing(float x, float y, float angle) {
    float sway = sinf(angle) * 0.045f + 0.004f * sinf(playAnimTime * 5.0f);
    float chainVibe = 0.004f * sinf(playAnimTime * 8.0f + angle * 0.6f);
    drawShadow(x + sway, y - 0.02f, 0.10f, 0.02f, 0.16f);

    glColor3f(0.60f, 0.42f, 0.22f);
    glLineWidth(3.0f);
    glBegin(GL_LINES);
    glVertex2f(x, y + 0.30f);
    glVertex2f(x - 0.08f + sway - chainVibe, y + 0.10f);
    glVertex2f(x, y + 0.30f);
    glVertex2f(x + 0.08f + sway + chainVibe, y + 0.10f);
    glEnd();

    glColor3f(0.18f, 0.18f, 0.18f);
    drawFilledCircle(x + sway, y + 0.05f, 0.10f, 24);

    glColor3f(0.56f, 0.82f, 0.56f);
    drawFilledCircle(x + sway, y + 0.05f, 0.06f, 24);
}

void drawBlock(float x, float y, float r, float g, float b, float size) {
    drawShadow(x, y - size - 0.005f, size * 0.90f, size * 0.30f, 0.10f);

    glBegin(GL_QUADS);
    glColor3f(r, g, b); glVertex2f(x - size, y - size);
    glColor3f(r * 0.95f, g * 0.95f, b * 0.95f); glVertex2f(x + size, y - size);
    glColor3f(r * 0.78f, g * 0.78f, b * 0.78f); glVertex2f(x + size, y + size);
    glColor3f((r * 1.05f > 1.0f ? 1.0f : r * 1.05f),
        (g * 1.05f > 1.0f ? 1.0f : g * 1.05f),
        (b * 1.05f > 1.0f ? 1.0f : b * 1.05f)); glVertex2f(x - size, y + size);
    glEnd();

    glColor3f(r * 0.7f, g * 0.7f, b * 0.7f);
    glLineWidth(1.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(x - size, y - size);
    glVertex2f(x + size, y - size);
    glVertex2f(x + size, y + size);
    glVertex2f(x - size, y + size);
    glEnd();
}

void drawToys(float x, float y) {
    drawShadow(x, y - 0.02f, 0.04f, 0.01f, 0.10f);

    glColor3f(1.0f, 0.22f, 0.22f);
    drawFilledCircle(x, y, 0.03f, 18);

    glColor3f(0.22f, 0.52f, 1.0f);
    glBegin(GL_QUADS);
    glVertex2f(x + 0.08f, y - 0.01f);
    glVertex2f(x + 0.13f, y - 0.01f);
    glVertex2f(x + 0.13f, y + 0.02f);
    glVertex2f(x + 0.08f, y + 0.02f);
    glEnd();

    glColor3f(0.10f, 0.10f, 0.10f);
    drawFilledCircle(x + 0.09f, y - 0.015f, 0.010f, 8);
    drawFilledCircle(x + 0.12f, y - 0.015f, 0.010f, 8);
}

// ---------------- GENERAL CHILD ----------------
void drawChildBody(float x, float y, float shirtR, float shirtG, float shirtB, bool facingRight) {
    drawShadow(x, y - 0.11f, 0.045f, 0.012f, 0.12f);

    glColor3f(0.84f, 0.66f, 0.50f);
    glLineWidth(4.5f);
    glBegin(GL_LINES);
    glVertex2f(x - 0.017f, y); glVertex2f(x - 0.020f, y - 0.095f);
    glVertex2f(x + 0.017f, y); glVertex2f(x + 0.020f, y - 0.095f);
    glEnd();

    glColor3f(0.16f, 0.16f, 0.22f);
    drawFilledEllipse(x - 0.022f, y - 0.103f, 0.015f, 0.008f, 10);
    drawFilledEllipse(x + 0.022f, y - 0.103f, 0.015f, 0.008f, 10);

    glColor3f(0.16f, 0.28f, 0.72f);
    glBegin(GL_QUADS);
    glVertex2f(x - 0.028f, y - 0.005f);
    glVertex2f(x + 0.028f, y - 0.005f);
    glVertex2f(x + 0.022f, y + 0.030f);
    glVertex2f(x - 0.022f, y + 0.030f);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f((shirtR * 1.02f > 1.0f ? 1.0f : shirtR * 1.02f),
        (shirtG * 1.02f > 1.0f ? 1.0f : shirtG * 1.02f),
        (shirtB * 1.02f > 1.0f ? 1.0f : shirtB * 1.02f));
    glVertex2f(x - 0.04f, y + 0.02f);
    glColor3f(shirtR, shirtG, shirtB);
    glVertex2f(x + 0.04f, y + 0.02f);
    glColor3f(shirtR * 0.80f, shirtG * 0.80f, shirtB * 0.80f);
    glVertex2f(x + 0.032f, y + 0.12f);
    glColor3f(shirtR * 0.94f, shirtG * 0.94f, shirtB * 0.94f);
    glVertex2f(x - 0.032f, y + 0.12f);
    glEnd();

    glColor3f(1.0f, 0.86f, 0.72f);
    glLineWidth(4.2f);
    glBegin(GL_LINES);
    glVertex2f(x - 0.032f, y + 0.095f);
    glVertex2f(x - 0.050f, y + 0.045f);
    glVertex2f(x + 0.032f, y + 0.095f);
    glVertex2f(x + 0.050f, y + 0.045f);
    glEnd();

    glColor3f(1.0f, 0.86f, 0.72f);
    drawFilledCircle(x, y + 0.165f, 0.05f, 20);

    glColor3f(0.22f, 0.12f, 0.04f);
    drawFilledEllipse(x, y + 0.190f, 0.050f, 0.028f, 20);

    glColor3f(0.0f, 0.0f, 0.0f);
    if (facingRight) {
        drawFilledCircle(x + 0.016f, y + 0.172f, 0.0048f, 8);
        drawFilledCircle(x + 0.021f, y + 0.145f, 0.0040f, 8);
    }
    else {
        drawFilledCircle(x - 0.016f, y + 0.172f, 0.0048f, 8);
        drawFilledCircle(x - 0.021f, y + 0.145f, 0.0040f, 8);
    }

    glColor3f(0.82f, 0.24f, 0.28f);
    glBegin(GL_LINE_STRIP);
    for (int i = 0; i <= 8; i++) {
        float a = PI + i * PI / 8.0f;
        float sx = x + (facingRight ? 0.015f : -0.015f) + 0.014f * cosf(a);
        float sy = y + 0.128f + 0.008f * sinf(a);
        glVertex2f(sx, sy);
    }
    glEnd();
}

void drawClimber(float x, float y, float progress) {
    float climbY = y + progress * 0.35f;
    float climbX = x + 0.12f;
    float limb = sinf(progress * 10.0f * PI) * 0.02f;

    glPushMatrix();
    glTranslatef(climbX, climbY, 0);

    drawChildBody(0, 0, 0.90f, 0.35f, 0.82f, true);

    glColor3f(1.0f, 0.86f, 0.72f);
    glLineWidth(4.5f);
    glBegin(GL_LINES);
    glVertex2f(0.02f, 0.08f);  glVertex2f(0.08f, 0.15f + limb);
    glVertex2f(-0.02f, 0.08f); glVertex2f(-0.08f, 0.12f - limb);
    glEnd();

    glBegin(GL_LINES);
    glVertex2f(-0.01f, -0.01f); glVertex2f(-0.03f, -0.08f + limb);
    glVertex2f(0.01f, -0.01f);  glVertex2f(0.04f, -0.08f - limb);
    glEnd();

    glPopMatrix();
}

void drawSlider(float x, float y, float progress) {
    float slideX = x + 0.15f + progress * 0.20f;
    float slideY = y + 0.35f - progress * 0.35f;
    float excite = 0.02f * sinf(progress * PI);

    glPushMatrix();
    glTranslatef(slideX, slideY, 0);
    glRotatef(-18.0f, 0, 0, 1);

    drawChildBody(0, 0, 0.20f, 0.82f, 0.35f, false);

    glColor3f(1.0f, 0.86f, 0.72f);
    glLineWidth(4.6f);
    glBegin(GL_LINES);
    glVertex2f(-0.02f, 0.08f); glVertex2f(-0.10f, 0.18f + excite);
    glVertex2f(0.02f, 0.08f);  glVertex2f(0.10f, 0.18f + excite);
    glEnd();

    glPopMatrix();
}

void drawSlippingChild(float x, float y, float progress) {
    glPushMatrix();
    glTranslatef(x, y, 0);

    if (progress < 0.5f) {
        float stumbleAngle = progress * 60.0f;
        glRotatef(stumbleAngle, 0, 0, 1);

        drawChildBody(0, 0, 0.24f, 0.54f, 1.0f, true);

        glColor3f(1.0f, 0.86f, 0.72f);
        glLineWidth(4.8f);
        glBegin(GL_LINES);
        glVertex2f(0.02f, 0.08f);
        glVertex2f(0.12f + sinf(progress * 20.0f) * 0.05f, 0.15f);
        glVertex2f(-0.02f, 0.08f);
        glVertex2f(-0.12f - sinf(progress * 20.0f) * 0.05f, 0.15f);
        glEnd();
    }
    else {
        glRotatef(90.0f, 0, 0, 1);
        glTranslatef(0.05f, -0.1f, 0);

        drawChildBody(0, 0, 0.24f, 0.54f, 1.0f, true);

        glColor3f(1.0f, 1.0f, 0.0f);
        for (int i = 0; i < 3; i++) {
            float angle = i * 120.0f + progress * 220.0f;
            float rad = angle * PI / 180.0f;
            float starX = 0.08f * cosf(rad);
            float starY = 0.20f + 0.08f * sinf(rad);
            drawFilledCircle(starX, starY, 0.01f, 5);
        }
    }

    glPopMatrix();
}

// ---------------- TOY PLAY SCENE ----------------
void drawToyPlayBlocks() {
    float sideNudge = 0.004f * sinf(playAnimTime * 2.1f);
    float topShift = 0.006f * sinf(playAnimTime * 2.5f + 0.8f);
    float topLift = 0.004f * (0.5f + 0.5f * sinf(playAnimTime * 3.0f + 0.3f));

    // small loose blocks near the seated child
    drawBlock(-0.28f, -0.83f, 0.20f, 0.40f, 1.00f, 0.018f);
    drawBlock(-0.21f, -0.81f, 0.22f, 0.95f, 0.32f, 0.020f);

    // central stack with very slight motion
    drawBlock(-0.02f + sideNudge * 0.4f, -0.83f, 0.20f, 0.20f, 1.00f, 0.026f);
    drawBlock(0.04f - sideNudge * 0.3f, -0.83f, 1.00f, 1.00f, 0.22f, 0.026f);
    drawBlock(0.03f + topShift * 0.4f, -0.77f + topLift * 0.35f, 0.82f, 0.22f, 0.82f, 0.024f);
    drawBlock(0.08f + topShift, -0.72f + topLift, 1.00f, 0.55f, 0.00f, 0.022f);

    // one extra block near the standing child
    drawBlock(0.18f, -0.82f, 0.00f, 0.85f, 0.85f, 0.020f);
}

void drawToyKidFace(bool lookingRight, float smileWidth, float smileHeight) {
    glColor3f(1.0f, 0.86f, 0.72f);
    drawFilledCircle(0.0f, 0.165f, 0.048f, 20);

    glColor3f(0.22f, 0.12f, 0.04f);
    drawFilledEllipse(0.0f, 0.190f, 0.048f, 0.026f, 20);

    glColor3f(0.0f, 0.0f, 0.0f);
    if (lookingRight) {
        drawFilledCircle(0.013f, 0.171f, 0.0045f, 8);
        drawFilledCircle(0.019f, 0.146f, 0.0038f, 8);
    }
    else {
        drawFilledCircle(-0.013f, 0.171f, 0.0045f, 8);
        drawFilledCircle(-0.019f, 0.146f, 0.0038f, 8);
    }

    glColor3f(0.92f, 0.22f, 0.30f);
    glBegin(GL_LINE_STRIP);
    for (int i = 0; i <= 12; i++) {
        float a = PI + i * PI / 12.0f;
        glVertex2f(0.0f + smileWidth * cosf(a), 0.128f + smileHeight * sinf(a));
    }
    glEnd();
}

void drawToyKidTorso(float shirtR, float shirtG, float shirtB) {
    glColor3f(0.16f, 0.28f, 0.72f);
    glBegin(GL_QUADS);
    glVertex2f(-0.028f, -0.005f);
    glVertex2f(0.028f, -0.005f);
    glVertex2f(0.022f, 0.030f);
    glVertex2f(-0.022f, 0.030f);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f((shirtR * 1.04f > 1.0f ? 1.0f : shirtR * 1.04f),
        (shirtG * 1.04f > 1.0f ? 1.0f : shirtG * 1.04f),
        (shirtB * 1.04f > 1.0f ? 1.0f : shirtB * 1.04f));
    glVertex2f(-0.040f, 0.020f);
    glColor3f(shirtR, shirtG, shirtB);
    glVertex2f(0.040f, 0.020f);
    glColor3f(shirtR * 0.80f, shirtG * 0.80f, shirtB * 0.80f);
    glVertex2f(0.032f, 0.122f);
    glColor3f(shirtR * 0.94f, shirtG * 0.94f, shirtB * 0.94f);
    glVertex2f(-0.032f, 0.122f);
    glEnd();
}

void drawToyCar(float x, float y, float scale) {
    drawShadow(x, y - 0.020f * scale, 0.050f * scale, 0.012f * scale, 0.10f);

    glBegin(GL_QUADS);
    glColor3f(0.96f, 0.24f, 0.22f); glVertex2f(x - 0.045f * scale, y - 0.004f * scale);
    glColor3f(0.90f, 0.20f, 0.20f); glVertex2f(x + 0.045f * scale, y - 0.004f * scale);
    glColor3f(0.84f, 0.16f, 0.16f); glVertex2f(x + 0.040f * scale, y + 0.020f * scale);
    glColor3f(1.00f, 0.28f, 0.24f); glVertex2f(x - 0.040f * scale, y + 0.020f * scale);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(0.32f, 0.60f, 0.96f); glVertex2f(x - 0.020f * scale, y + 0.020f * scale);
    glColor3f(0.28f, 0.54f, 0.92f); glVertex2f(x + 0.020f * scale, y + 0.020f * scale);
    glColor3f(0.22f, 0.44f, 0.84f); glVertex2f(x + 0.010f * scale, y + 0.040f * scale);
    glColor3f(0.36f, 0.66f, 0.98f); glVertex2f(x - 0.010f * scale, y + 0.040f * scale);
    glEnd();

    glColor3f(0.10f, 0.10f, 0.10f);
    drawFilledCircle(x - 0.024f * scale, y - 0.006f * scale, 0.012f * scale, 10);
    drawFilledCircle(x + 0.024f * scale, y - 0.006f * scale, 0.012f * scale, 10);
    glColor3f(0.82f, 0.82f, 0.82f);
    drawFilledCircle(x - 0.024f * scale, y - 0.006f * scale, 0.005f * scale, 8);
    drawFilledCircle(x + 0.024f * scale, y - 0.006f * scale, 0.005f * scale, 8);
}

void drawToyKidPicking(float x, float y, float phase) {
    float bob = 0.004f * sinf(playAnimTime * 2.4f + phase);
    float carRoll = 0.012f * sinf(playAnimTime * 2.0f + phase);
    float attentionLean = -7.0f + carRoll * 120.0f;

    glPushMatrix();
    glTranslatef(x, y + bob, 0.0f);
    glRotatef(attentionLean, 0, 0, 1);

    drawShadow(0.0f, -0.105f, 0.068f, 0.013f, 0.12f);
    drawToyCar(0.080f + carRoll, -0.078f, 0.90f);

    glColor3f(0.84f, 0.66f, 0.50f);
    glLineWidth(4.2f);
    glBegin(GL_LINE_STRIP);
    glVertex2f(-0.010f, 0.002f);
    glVertex2f(-0.036f, -0.030f);
    glVertex2f(-0.064f, -0.070f);
    glEnd();

    glBegin(GL_LINE_STRIP);
    glVertex2f(0.012f, 0.002f);
    glVertex2f(0.040f, -0.020f);
    glVertex2f(0.074f, -0.022f);
    glEnd();

    glColor3f(0.16f, 0.16f, 0.22f);
    drawFilledEllipse(-0.068f, -0.074f, 0.014f, 0.007f, 10);
    drawFilledEllipse(0.078f, -0.026f, 0.014f, 0.007f, 10);

    drawToyKidTorso(1.00f, 0.82f, 0.22f);

    glColor3f(1.0f, 0.86f, 0.72f);
    glLineWidth(4.0f);
    glBegin(GL_LINE_STRIP);
    glVertex2f(0.030f, 0.092f);
    glVertex2f(0.055f, 0.050f);
    glVertex2f(0.078f + carRoll * 0.4f, -0.010f);
    glEnd();

    glBegin(GL_LINES);
    glVertex2f(-0.030f, 0.092f);
    glVertex2f(-0.060f, 0.048f);
    glEnd();

    drawToyKidFace(true, 0.020f, 0.010f);
    glPopMatrix();
}

void drawToyKidStacking(float x, float y, float phase) {
    float bob = 0.004f * sinf(playAnimTime * 2.3f + phase);
    float handLift = 0.006f * sinf(playAnimTime * 3.0f + phase);

    glPushMatrix();
    glTranslatef(x, y + bob, 0.0f);
    glRotatef(3.0f + handLift * 140.0f, 0, 0, 1);

    drawShadow(0.0f, -0.108f, 0.060f, 0.013f, 0.12f);

    glColor3f(0.84f, 0.66f, 0.50f);
    glLineWidth(4.2f);
    glBegin(GL_LINE_STRIP);
    glVertex2f(-0.014f, 0.000f);
    glVertex2f(-0.024f, -0.040f);
    glVertex2f(-0.030f, -0.082f);
    glEnd();

    glBegin(GL_LINE_STRIP);
    glVertex2f(0.014f, 0.000f);
    glVertex2f(0.040f, -0.030f);
    glVertex2f(0.070f, -0.062f);
    glEnd();

    glColor3f(0.16f, 0.16f, 0.22f);
    drawFilledEllipse(-0.032f, -0.086f, 0.014f, 0.007f, 10);
    drawFilledEllipse(0.074f, -0.066f, 0.014f, 0.007f, 10);

    drawToyKidTorso(0.32f, 0.86f, 0.38f);

    glColor3f(1.0f, 0.86f, 0.72f);
    glLineWidth(4.0f);
    glBegin(GL_LINE_STRIP);
    glVertex2f(-0.030f, 0.094f);
    glVertex2f(-0.005f, 0.068f);
    glVertex2f(0.020f, 0.038f + handLift);
    glEnd();

    glBegin(GL_LINE_STRIP);
    glVertex2f(0.030f, 0.094f);
    glVertex2f(0.050f, 0.074f);
    glVertex2f(0.075f, 0.040f - handLift * 0.6f);
    glEnd();

    drawBlock(0.060f, 0.020f + handLift, 1.00f, 0.58f, 0.12f, 0.014f);

    drawToyKidFace(false, 0.021f, 0.011f);
    glPopMatrix();
}

void drawToyKidReaching(float x, float y, float phase) {
    float bob = 0.005f * sinf(playAnimTime * 2.8f + phase);
    float armReach = 0.008f * cosf(playAnimTime * 2.8f + phase);

    glPushMatrix();
    glTranslatef(x, y + bob, 0.0f);
    glRotatef(8.0f + armReach * 90.0f, 0, 0, 1);

    drawShadow(0.0f, -0.108f, 0.050f, 0.012f, 0.12f);

    glColor3f(0.84f, 0.66f, 0.50f);
    glLineWidth(4.2f);
    glBegin(GL_LINES);
    glVertex2f(-0.018f, 0.000f); glVertex2f(-0.040f, -0.082f);
    glVertex2f(0.018f, 0.000f); glVertex2f(0.030f, -0.068f);
    glEnd();

    glColor3f(0.16f, 0.16f, 0.22f);
    drawFilledEllipse(-0.044f, -0.088f, 0.014f, 0.007f, 10);
    drawFilledEllipse(0.034f, -0.074f, 0.014f, 0.007f, 10);

    drawToyKidTorso(0.98f, 0.62f, 0.18f);

    glColor3f(1.0f, 0.86f, 0.72f);
    glLineWidth(4.0f);
    glBegin(GL_LINES);
    glVertex2f(0.030f, 0.094f);  glVertex2f(0.075f + armReach, 0.055f);
    glVertex2f(-0.030f, 0.094f); glVertex2f(-0.055f, 0.128f);
    glEnd();

    drawToyKidFace(true, 0.022f, 0.012f);
    glPopMatrix();
}

// ---------------- PLAYFUL JUMP-ROPE KIDS ----------------
Point2 drawJumpRopeTurner(float x, float y, bool isLeftTurner, float leanDeg, float armPhase,
    float shirtR, float shirtG, float shirtB) {
    float bounce = 0.006f * sinf(playAnimTime * 3.0f + (isLeftTurner ? 0.0f : 1.4f));
    float baseY = y + bounce;

    glPushMatrix();
    glTranslatef(x, baseY, 0.0f);
    glRotatef(leanDeg, 0.0f, 0.0f, 1.0f);

    drawShadow(0.0f, -0.11f, 0.05f, 0.012f, 0.12f);

    glColor3f(0.84f, 0.66f, 0.50f);
    glLineWidth(4.4f);
    glBegin(GL_LINES);
    if (isLeftTurner) {
        glVertex2f(-0.018f, 0.0f); glVertex2f(-0.035f, -0.082f);
        glVertex2f(0.018f, 0.0f); glVertex2f(0.030f, -0.068f);
    }
    else {
        glVertex2f(-0.018f, 0.0f); glVertex2f(-0.030f, -0.068f);
        glVertex2f(0.018f, 0.0f); glVertex2f(0.035f, -0.082f);
    }
    glEnd();

    glColor3f(0.16f, 0.16f, 0.22f);
    if (isLeftTurner) {
        drawFilledEllipse(-0.040f, -0.092f, 0.014f, 0.007f, 10);
        drawFilledEllipse(0.035f, -0.078f, 0.014f, 0.007f, 10);
    }
    else {
        drawFilledEllipse(-0.035f, -0.078f, 0.014f, 0.007f, 10);
        drawFilledEllipse(0.040f, -0.092f, 0.014f, 0.007f, 10);
    }

    glColor3f(0.16f, 0.28f, 0.72f);
    glBegin(GL_QUADS);
    glVertex2f(-0.028f, -0.005f);
    glVertex2f(0.028f, -0.005f);
    glVertex2f(0.022f, 0.030f);
    glVertex2f(-0.022f, 0.030f);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f((shirtR * 1.04f > 1.0f ? 1.0f : shirtR * 1.04f),
        (shirtG * 1.04f > 1.0f ? 1.0f : shirtG * 1.04f),
        (shirtB * 1.04f > 1.0f ? 1.0f : shirtB * 1.04f));
    glVertex2f(-0.040f, 0.020f);
    glColor3f(shirtR, shirtG, shirtB);
    glVertex2f(0.040f, 0.020f);
    glColor3f(shirtR * 0.80f, shirtG * 0.80f, shirtB * 0.80f);
    glVertex2f(0.032f, 0.122f);
    glColor3f(shirtR * 0.94f, shirtG * 0.94f, shirtB * 0.94f);
    glVertex2f(-0.032f, 0.122f);
    glEnd();

    glColor3f(1.0f, 0.86f, 0.72f);
    drawFilledCircle(0.0f, 0.166f, 0.050f, 20);

    glColor3f(0.22f, 0.12f, 0.04f);
    drawFilledEllipse(0.0f, 0.191f, 0.050f, 0.028f, 20);

    glColor3f(0.0f, 0.0f, 0.0f);
    if (isLeftTurner) {
        drawFilledCircle(0.014f, 0.173f, 0.0047f, 8);
        drawFilledCircle(0.020f, 0.148f, 0.0038f, 8);
    }
    else {
        drawFilledCircle(-0.014f, 0.173f, 0.0047f, 8);
        drawFilledCircle(-0.020f, 0.148f, 0.0038f, 8);
    }

    glColor3f(0.90f, 0.22f, 0.30f);
    glBegin(GL_LINE_STRIP);
    for (int i = 0; i <= 10; i++) {
        float a = PI + i * PI / 10.0f;
        float sx = (isLeftTurner ? 0.010f : -0.010f) + 0.020f * cosf(a);
        float sy = 0.130f + 0.010f * sinf(a);
        glVertex2f(sx, sy);
    }
    glEnd();

    Point2 shoulderLocal, elbowLocal, handLocal;
    if (isLeftTurner) {
        shoulderLocal.x = 0.030f; shoulderLocal.y = 0.094f;
        elbowLocal.x = 0.050f; elbowLocal.y = 0.075f + 0.010f * sinf(armPhase);
        handLocal.x = 0.066f; handLocal.y = 0.108f + 0.028f * sinf(armPhase);
    }
    else {
        shoulderLocal.x = -0.030f; shoulderLocal.y = 0.094f;
        elbowLocal.x = -0.050f; elbowLocal.y = 0.074f + 0.012f * cosf(armPhase);
        handLocal.x = -0.066f; handLocal.y = 0.108f + 0.026f * cosf(armPhase);
    }

    glColor3f(1.0f, 0.86f, 0.72f);
    glLineWidth(4.0f);
    glBegin(GL_LINE_STRIP);
    glVertex2f(shoulderLocal.x, shoulderLocal.y);
    glVertex2f(elbowLocal.x, elbowLocal.y);
    glVertex2f(handLocal.x, handLocal.y);
    glEnd();

    glBegin(GL_LINES);
    if (isLeftTurner) {
        glVertex2f(-0.030f, 0.095f); glVertex2f(-0.056f, 0.048f);
    }
    else {
        glVertex2f(0.030f, 0.095f); glVertex2f(0.056f, 0.048f);
    }
    glEnd();

    glPopMatrix();

    return transformPoint(handLocal.x, handLocal.y, x, baseY, leanDeg);
}

void drawJumpRopeJumper(float x, float y, float jumpLift, float phase,
    float shirtR, float shirtG, float shirtB) {
    float bounce = 0.004f * sinf(playAnimTime * 4.0f + 0.7f);
    float baseY = y + jumpLift + bounce;

    glPushMatrix();
    glTranslatef(x, baseY, 0.0f);

    drawShadow(0.0f, -0.11f, 0.046f, 0.012f, 0.12f);

    glColor3f(0.84f, 0.66f, 0.50f);
    glLineWidth(4.4f);
    glBegin(GL_LINE_STRIP);
    glVertex2f(-0.016f, 0.0f);
    glVertex2f(-0.030f, -0.038f);
    glVertex2f(-0.010f, -0.074f);
    glEnd();

    glBegin(GL_LINE_STRIP);
    glVertex2f(0.016f, 0.0f);
    glVertex2f(0.030f, -0.038f);
    glVertex2f(0.010f, -0.074f);
    glEnd();

    glColor3f(0.16f, 0.16f, 0.22f);
    drawFilledEllipse(-0.008f, -0.078f, 0.014f, 0.007f, 10);
    drawFilledEllipse(0.008f, -0.078f, 0.014f, 0.007f, 10);

    glColor3f(0.16f, 0.28f, 0.72f);
    glBegin(GL_QUADS);
    glVertex2f(-0.028f, -0.005f);
    glVertex2f(0.028f, -0.005f);
    glVertex2f(0.022f, 0.030f);
    glVertex2f(-0.022f, 0.030f);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f((shirtR * 1.04f > 1.0f ? 1.0f : shirtR * 1.04f),
        (shirtG * 1.04f > 1.0f ? 1.0f : shirtG * 1.04f),
        (shirtB * 1.04f > 1.0f ? 1.0f : shirtB * 1.04f));
    glVertex2f(-0.040f, 0.020f);
    glColor3f(shirtR, shirtG, shirtB);
    glVertex2f(0.040f, 0.020f);
    glColor3f(shirtR * 0.80f, shirtG * 0.80f, shirtB * 0.80f);
    glVertex2f(0.032f, 0.122f);
    glColor3f(shirtR * 0.94f, shirtG * 0.94f, shirtB * 0.94f);
    glVertex2f(-0.032f, 0.122f);
    glEnd();

    glColor3f(1.0f, 0.86f, 0.72f);
    glLineWidth(4.0f);
    glBegin(GL_LINES);
    glVertex2f(-0.030f, 0.095f); glVertex2f(-0.060f, 0.130f + 0.010f * sinf(phase));
    glVertex2f(0.030f, 0.095f); glVertex2f(0.060f, 0.130f - 0.010f * sinf(phase));
    glEnd();

    glColor3f(1.0f, 0.86f, 0.72f);
    drawFilledCircle(0.0f, 0.166f, 0.050f, 20);

    glColor3f(0.22f, 0.12f, 0.04f);
    drawFilledEllipse(0.0f, 0.191f, 0.050f, 0.028f, 20);

    glColor3f(0.0f, 0.0f, 0.0f);
    drawFilledCircle(-0.012f, 0.171f, 0.0048f, 8);
    drawFilledCircle(0.012f, 0.171f, 0.0048f, 8);

    glColor3f(0.92f, 0.20f, 0.30f);
    glBegin(GL_LINE_STRIP);
    for (int i = 0; i <= 12; i++) {
        float a = PI + i * PI / 12.0f;
        glVertex2f(0.0f + 0.022f * cosf(a), 0.129f + 0.012f * sinf(a));
    }
    glEnd();

    glPopMatrix();
}

// ---------------- JUMP ROPE ----------------
void drawJumpRopeScene(float centerX, float centerY) {
    float leftX = centerX - 0.12f;
    float rightX = centerX + 0.12f;

    float jumpY = 0.0f;
    if (sinf(jumpRopeAngle) < 0.0f) {
        jumpY = -sinf(jumpRopeAngle) * 0.085f;
    }

    float landPulse = powf(fmaxf(0.0f, cosf(jumpRopeAngle)), 6.0f);
    float turnerLean = landPulse * 2.4f;

    Point2 leftHand = drawJumpRopeTurner(leftX, centerY, true, -8.0f - turnerLean, jumpRopeAngle,
        0.82f, 0.34f, 0.34f);

    Point2 rightHand = drawJumpRopeTurner(rightX, centerY, false, 8.0f + turnerLean, jumpRopeAngle + 0.9f,
        0.32f, 0.82f, 0.82f);

    drawJumpRopeJumper(centerX, centerY, jumpY, jumpRopeAngle,
        0.92f, 0.82f, 0.12f);

    glColor3f(0.14f, 0.14f, 0.14f);
    glLineWidth(2.6f);
    glBegin(GL_LINE_STRIP);

    float midX = centerX;
    float midY = centerY + 0.05f + sinf(jumpRopeAngle) * (0.18f + 0.025f * fabsf(sinf(jumpRopeAngle))) - landPulse * 0.01f;

    for (int i = 0; i <= 24; i++) {
        float t = (float)i / 24.0f;
        float omt = 1.0f - t;
        float px = omt * omt * leftHand.x + 2.0f * omt * t * midX + t * t * rightHand.x;
        float py = omt * omt * leftHand.y + 2.0f * omt * t * midY + t * t * rightHand.y;
        glVertex2f(px, py);
    }
    glEnd();
}

// ---------------- DISPLAY ----------------
void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    drawSky();
    drawSunGlow();
    drawDistantHills();

    drawCloud(cloudPos1, 0.76f, 1.6f);
    drawCloud(cloudPos2, 0.62f, 1.2f);
    drawCloud(cloudPos1 - 0.85f, 0.87f, 1.0f);
    drawCloud(cloudPos3, 0.82f, 0.9f);

    float b1y = 0.80f + sinf(birdPos1 * 5.0f) * 0.03f;
    drawBird(birdPos1, b1y, birdWingAngle * 1.5f, 1.0f, -6.0f);

    float b2y = 0.70f + sinf(birdPos2 * 4.0f + 1.0f) * 0.04f;
    drawBird(birdPos2, b2y, birdWingAngle * 1.2f + 1.0f, 0.82f, -2.0f);

    float b3y = 0.75f + sinf(birdPos3 * 6.0f + 2.0f) * 0.02f;
    drawBird(birdPos3, b3y, birdWingAngle * 1.8f + 2.0f, 0.92f, -8.0f);

    drawBush(-0.85f, -0.24f, 1.0f);
    drawBush(-0.55f, -0.22f, 0.9f);
    drawBush(0.62f, -0.22f, 0.9f);
    drawBush(0.86f, -0.24f, 1.0f);

    drawPineTree(-0.95f, -0.3f, 1.0f);
    drawPineTree(-0.6f, -0.3f, 0.8f);
    drawPineTree(0.8f, -0.3f, 0.9f);
    drawPineTree(0.95f, -0.3f, 1.1f);

    drawSchool();
    drawBangladeshFlag();

    drawGround();
    drawGrassBlades();

    for (int i = 0; i < 10; i++) {
        drawFlower(-0.86f + i * 0.18f, -0.43f, (float)i);
    }
    for (int i = 0; i < 4; i++) {
        drawFlower(-0.90f + i * 0.05f, -0.58f, 1.7f + i);
        drawFlower(0.72f + i * 0.04f, -0.57f, 2.9f + i);
    }

    drawPathway();

    drawRockWall(-0.9f, -0.6f);
    drawSlide(-0.4f, -0.6f);
    drawTireSwing(0.3f, -0.55f, swingAngle);

    // toy / block area
    drawToyPlayBlocks();
    drawToys(0.5f, -0.8f);
    drawToys(-0.5f, -0.78f);

    drawClimber(-0.9f, -0.6f, climberProgress);
    drawSlider(-0.4f, -0.6f, sliderProgress);

    // updated playful toy children
    drawToyKidPicking(-0.22f, -0.73f, 0.0f);
    drawToyKidStacking(0.00f, -0.75f, 1.4f);
    drawToyKidReaching(0.22f, -0.71f, 2.5f);

    if (isSlipping) {
        drawSlippingChild(0.6f, -0.55f, slipFallProgress);
    }
    else {
        float runBob = sinf(studentAnim * 15.0f) * 0.01f;
        float standSway = sinf(studentAnim * 1.7f) * 3.0f;
        glPushMatrix();
        glTranslatef(0.6f + sinf(studentAnim) * 0.05f, -0.55f + runBob, 0.0f);
        glRotatef(standSway, 0.0f, 0.0f, 1.0f);
        drawChildBody(0, 0, 0.24f, 0.54f, 1.0f, true);
        glPopMatrix();
    }

    drawJumpRopeScene(0.82f, -0.78f);

    glColor3f(1.0f, 1.0f, 1.0f);
    drawText(-0.95f, 0.90f, "Playground Adventure - Climbing, Sliding & Playing!", GLUT_BITMAP_HELVETICA_12);
    drawText(-0.95f, 0.85f, "Watch out for slips and falls!", GLUT_BITMAP_HELVETICA_12);

    glutSwapBuffers();
}

// ---------------- UPDATE ----------------
void update(int value) {
    cloudPos1 += 0.0020f;
    if (cloudPos1 > 1.5f) cloudPos1 = -1.5f;

    cloudPos2 += 0.0015f;
    if (cloudPos2 > 1.5f) cloudPos2 = -1.5f;

    cloudPos3 += 0.0010f;
    if (cloudPos3 > 1.5f) cloudPos3 = -1.5f;

    birdPos1 += 0.008f;
    if (birdPos1 > 1.2f) birdPos1 = -1.2f;

    birdPos2 += 0.006f;
    if (birdPos2 > 1.2f) birdPos2 = -1.2f;

    birdPos3 += 0.007f;
    if (birdPos3 > 1.2f) birdPos3 = -1.2f;

    birdWingAngle += 0.15f;
    clockSeconds += 1.0f;
    if (clockSeconds > 360.0f) clockSeconds = 0.0f;

    flagWave += 0.10f;
    treeSway += 0.05f;
    playAnimTime += 0.03f;
    studentAnim += 0.05f;

    jumpRopeAngle += 0.12f;
    if (jumpRopeAngle > 2.0f * PI) jumpRopeAngle -= 2.0f * PI;

    climberProgress += 0.005f;
    if (climberProgress > 1.0f) climberProgress = 0.0f;

    sliderProgress += 0.008f;
    if (sliderProgress > 1.0f) sliderProgress = 0.0f;

    swingAngle += 0.05f;
    if (swingAngle > 360.0f) swingAngle -= 360.0f;

    static int slipCounter = 0;
    if (isSlipping) {
        slipFallProgress += 0.02f;
        if (slipFallProgress >= 1.0f) {
            slipFallProgress = 0.0f;
            isSlipping = false;
            slipCounter = 0;
        }
    }
    else {
        slipCounter++;
        if (slipCounter > 240) {
            isSlipping = true;
            slipFallProgress = 0.0f;
        }
    }

    glutPostRedisplay();
    glutTimerFunc(33, update, 0);
}

// ---------------- INPUT ----------------
void keyboard(unsigned char key, int x, int y) {
    if (key == 27) exit(0);

    if (key == ' ' && !isSlipping) {
        isSlipping = true;
        slipFallProgress = 0.0f;
    }
}

// ---------------- RESHAPE ----------------
void reshape(int w, int h) {
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-1.0, 1.0, -1.0, 1.0);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

// ---------------- INIT ----------------
void init() {
    glClearColor(0.53f, 0.81f, 0.98f, 1.0f);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-1.0, 1.0, -1.0, 1.0);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    glEnable(GL_LINE_SMOOTH);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
}

// ---------------- MAIN ----------------
int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(900, 700);
    glutCreateWindow("Playground Adventure - Beautiful Animated Scene");

    init();
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutTimerFunc(33, update, 0);
    glutKeyboardFunc(keyboard);

    glutMainLoop();
    return 0;
}

