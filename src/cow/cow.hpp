
#pragma once
#include <GL/freeglut.h>
#include <GL/glu.h>
#include <cmath>
#include <algorithm>

#include "ui/material_settings.hpp"

struct Rgb { float r, g, b; };

namespace CowColor {
    constexpr Rgb Body  {1.00f, 1.00f, 1.00f}; // גוף לבן
    constexpr Rgb Spot  {0.10f, 0.10f, 0.10f}; // כתמים שחורים
    constexpr Rgb Nose  {1.00f, 0.70f, 0.80f}; // אף ורדרד
    constexpr Rgb Eye   {0.20f, 0.40f, 1.00f}; // גוון עיניים (הלבן מצויר כ-White)
    constexpr Rgb Pupil {0.05f, 0.05f, 0.05f}; // אישון
    constexpr Rgb Horn  {0.90f, 0.80f, 0.60f}; // קרניים
    constexpr Rgb Hoof  {0.10f, 0.10f, 0.10f}; // טלפיים
    constexpr Rgb Ear   {0.15f, 0.15f, 0.15f}; // אוזניים
    constexpr Rgb White {1.00f, 1.00f, 1.00f}; // לבן נקי (לבן העין)
}

struct Cow {
    // ===== Pose & animation =====
    float x = 0.0f, z = 0.0f;   // מיקום על מישור הקרקע
    float y = 0.0f;             // גובה הקרקע
    float yawDeg = 0.0f;        // סיבוב סביב ציר Y

    // ראש
    float headYawDeg   = 0.0f;
    float headPitchDeg = 0.0f;

    // זנב
    float tailYawDeg   = 0.0f;
    float tailPitchDeg = 10.0f;
    bool  tailAuto     = true;

    // הליכה
    bool  walkAuto = true;
    float legPhase = 0.0f;

    // סקייל
    float scale = 1.0f;

    // תנועה
    float moveSpeed = 1.5f;     // units/sec
    float turnSpeed = 60.0f;    // deg/sec

    //חומר/תאורה 
    static inline void setMaterial(const Rgb& base, float shininess = 16.0f) {
        float diffScale  = gMatDiffScale * gDiffCow;
        float specScale  = gMatSpecScale * gSpecCow;
        float finalShine = std::max(1.0f, std::min(128.0f, gShinCow * gMatShininessScale));

        GLfloat amb[]  = { base.r * 0.25f * diffScale, base.g * 0.25f * diffScale, base.b * 0.25f * diffScale, 1.0f };
        GLfloat diff[] = { base.r * diffScale,         base.g * diffScale,         base.b * diffScale,         1.0f };
        GLfloat spc[]  = { 0.15f * specScale,          0.15f * specScale,          0.15f * specScale,          1.0f };

        glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT,  amb);
        glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE,  diff);
        glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, spc);
        glMaterialf (GL_FRONT_AND_BACK, GL_SHININESS, finalShine);

        glColor3f(base.r * diffScale, base.g * diffScale, base.b * diffScale); // לצבע-כחומר
    }

    static inline void sphere(float r, int sl=20, int st=16) { glutSolidSphere(r, sl, st); }
    static inline void cube(float s) { glutSolidCube(s); }
    static inline void cyl(float r, float h, int slices=18) {
        GLUquadric* q = gluNewQuadric();
        gluQuadricNormals(q, GLU_SMOOTH);
        gluCylinder(q, r, r, h, slices, 1);
        glPushMatrix(); glRotatef(180,1,0,0); gluDisk(q, 0, r, slices, 1); glPopMatrix();
        glPushMatrix(); glTranslatef(0,0,h);    gluDisk(q, 0, r, slices, 1); glPopMatrix();
        gluDeleteQuadric(q);
    }

    void drawLeg(float upper=0.24f, float lower=0.24f, float radius=0.06f, float hoof=0.07f) const {
        // חלק עליון
        setMaterial(CowColor::Body);
        glPushMatrix();
        glRotatef(-90,1,0,0);
        cyl(radius, upper);
        glPopMatrix();

        // ברך
        glPushMatrix();
        glTranslatef(0.0f, -upper, 0.0f);
        setMaterial(CowColor::Spot, 32.0f);
        sphere(radius*0.9f);
        glPopMatrix();

        // חלק תחתון
        setMaterial(CowColor::Body);
        glPushMatrix();
        glTranslatef(0.0f, -upper, 0.0f);
        glRotatef(-90,1,0,0);
        cyl(radius*0.85f, lower);
        glPopMatrix();

        setMaterial(CowColor::Hoof, 8.0f);
        glPushMatrix();
        glTranslatef(0.0f, -(upper+lower), 0.0f);
        glScalef(1.0f, 0.5f, 1.2f);
        cube(hoof);
        glPopMatrix();
    }

    void drawEar(bool left=true) const {
        setMaterial(CowColor::Ear);
        glPushMatrix();
        glTranslatef(left? -0.09f : 0.09f, 0.07f, 0.15f);
        glRotatef(left? 20.0f : -20.0f, 0,1,0);
        glScalef(0.12f,0.05f,0.06f);
        cube(1.0f);
        glPopMatrix();
    }

    void drawEye(bool left=true) const {
        glPushMatrix();
        glTranslatef(left? -0.06f : 0.06f, 0.03f, 0.17f);
        // לבן
        setMaterial(CowColor::White, 8.0f);
        sphere(0.022f);
        // אישון
        glTranslatef(0.0f,0.0f,0.018f);
        setMaterial(CowColor::Pupil, 32.0f);
        sphere(0.010f);
        glPopMatrix();
    }

    void drawHorn(bool left=true) const {
        setMaterial(CowColor::Horn, 24.0f);
        glPushMatrix();
        glTranslatef(left? -0.06f : 0.06f, 0.07f, 0.15f);
        glRotatef(-30,1,0,0);
        glRotatef(left? -20.0f:20.0f, 0,1,0);
        glutSolidCone(0.02f, 0.08f, 10, 2);
        glPopMatrix();
    }

    void drawHead() const {
        glPushMatrix();
        glRotatef(headYawDeg,   0,1,0);
        glRotatef(headPitchDeg, 1,0,0);

        // ראש
        setMaterial(CowColor::Body);
        glPushMatrix(); glScalef(0.16f, 0.13f, 0.22f); cube(1.0f); glPopMatrix();

        // אף
        setMaterial(CowColor::Nose, 12.0f);
        glPushMatrix();
        glTranslatef(0.0f, -0.02f, 0.15f);
        glScalef(0.12f, 0.09f, 0.12f);
        cube(1.0f);
        glPopMatrix();

        glPushMatrix();
        glTranslatef(-0.03f, -0.005f, 0.215f);
        setMaterial(CowColor::Pupil, 24.0f);
        sphere(0.008f);
        glTranslatef(0.06f, 0.0f, 0.0f);
        sphere(0.008f);
        glPopMatrix();

        // עיניים/אוזניים/קרניים
        drawEye(true);  drawEye(false);
        drawEar(true);  drawEar(false);
        drawHorn(true); drawHorn(false);

        glPopMatrix();
    }

    // אליפסה לכתמים שטוחים
    static inline void ellipse2D(float rx, float ry, int seg=32) {
        glBegin(GL_TRIANGLE_FAN);
        glVertex2f(0.f, 0.f);
        for (int i=0; i<=seg; ++i) {
            float a = (float)i/seg * 6.2831853f;
            glVertex2f(std::cos(a)*rx, std::sin(a)*ry);
        }
        glEnd();
    }

    void drawSpotOnBoxFace(int face, float u, float v, float rx, float ry) const {
        const float hx = 0.45f*0.5f;
        const float hy = 0.30f*0.5f;
        const float hz = 0.65f*0.5f;
        const float eps = 0.001f;

        glPushMatrix();
        setMaterial(CowColor::Spot, 8.0f);
        switch (face) {
            case 0: glTranslatef(-hx - eps, v*hy, u*hz); glRotatef( 90,0,1,0); ellipse2D(ry*hy, rx*hz); break; // -X
            case 1: glTranslatef( hx + eps, v*hy, u*hz); glRotatef(-90,0,1,0); ellipse2D(ry*hy, rx*hz); break; // +X
            case 2: glTranslatef( u*hx, v*hy,  hz+eps);                    ellipse2D(rx*hx, ry*hy);   break; // +Z
            case 3: glTranslatef( u*hx, v*hy, -hz-eps); glRotatef(180,0,1,0); ellipse2D(rx*hx, ry*hy); break; // -Z
            case 4: glTranslatef( u*hx,  hy+eps, v*hz); glRotatef(-90,1,0,0); ellipse2D(rx*hx, ry*hz); break; // +Y
            case 5: glTranslatef( u*hx, -hy-eps, v*hz); glRotatef( 90,1,0,0); ellipse2D(rx*hx, ry*hz); break; // -Y
        }
        glPopMatrix();
    }

    void drawBody() const {
        // גוף בסיס
        setMaterial(CowColor::Body);
        glPushMatrix();
        glScalef(0.45f, 0.30f, 0.65f);
        cube(1.0f);
        glPopMatrix();

        //  כתמים שחורים על הפרה
        drawSpotOnBoxFace(0,  0.1f,  0.2f, 0.45f, 0.70f);
        drawSpotOnBoxFace(0, -0.6f, -0.1f, 0.35f, 0.55f);
        drawSpotOnBoxFace(1,  0.4f,  0.0f, 0.40f, 0.55f);
        drawSpotOnBoxFace(1, -0.2f, -0.5f, 0.28f, 0.45f);
        drawSpotOnBoxFace(2, -0.25f, 0.15f, 0.22f, 0.25f);
        drawSpotOnBoxFace(3,  0.10f,-0.10f, 0.30f, 0.50f);
        drawSpotOnBoxFace(4,  0.35f, 0.10f, 0.35f, 0.25f);
        drawSpotOnBoxFace(4, -0.40f,-0.05f, 0.28f, 0.22f);
        drawSpotOnBoxFace(5,  0.00f,-0.10f, 0.45f, 0.25f);
    }

    void drawNeckAndHead() const {
        // צוואר
        setMaterial(CowColor::Body);
        glPushMatrix();
        glTranslatef(0.0f, 0.08f, 0.36f);
        glRotatef(90, 1,0,0);
        cyl(0.08f, 0.18f);
        glPopMatrix();

        // ראש
        glPushMatrix();
        glTranslatef(0.0f, 0.10f, 0.46f);
        drawHead();
        glPopMatrix();
    }

    void drawTail() const {
        glPushMatrix();
        glTranslatef(0.0f, 0.15f, -0.325f);
        glRotatef(-65, 1,0,0);
        glRotatef(tailYawDeg, 0,1,0);
        glRotatef(tailPitchDeg, 1,0,0);

        float tailLen = 0.28f;

        setMaterial(CowColor::Body);
        glPushMatrix();
        glRotatef(-90,1,0,0);
        cyl(0.02f, tailLen);
        glPopMatrix();

        glTranslatef(0.0f, tailLen, 0.0f);
        setMaterial(CowColor::Spot, 8.0f);
        sphere(0.045f);
        glPopMatrix();
    }

    void drawLegs(float t) const {
        float swing = 18.0f * std::sin(t*3.0f);
        // קדמית שמאל
        glPushMatrix(); glTranslatef(-0.16f, -0.15f, 0.22f); glRotatef( swing, 1,0,0); drawLeg(); glPopMatrix();
        // קדמית ימין
        glPushMatrix(); glTranslatef( 0.16f, -0.15f, 0.22f); glRotatef(-swing, 1,0,0); drawLeg(); glPopMatrix();
        // אחורית שמאל
        glPushMatrix(); glTranslatef(-0.16f, -0.15f,-0.18f); glRotatef(-swing, 1,0,0); drawLeg(); glPopMatrix();
        // אחורית ימין
        glPushMatrix(); glTranslatef( 0.16f, -0.15f,-0.18f); glRotatef( swing, 1,0,0); drawLeg(); glPopMatrix();
    }


    void Draw(float dt) {
        if (tailAuto) {
            tailYawDeg = 20.0f * std::sin(glutGet(GLUT_ELAPSED_TIME) * 0.0045f);
        }
        glEnable(GL_COLOR_MATERIAL);
        glEnable(GL_NORMALIZE);

        glPushMatrix();
        glTranslatef(x, y + 0.30f*scale, z);
        glRotatef(yawDeg, 0,1,0);
        glScalef(scale, scale, scale);

        drawBody();
        drawNeckAndHead();
        drawTail();
        drawLegs(legPhase);

        glPopMatrix();
    }

    void Update(float dt, bool moving) {
        if (walkAuto && moving) legPhase += dt * 3.0f;
        else                    legPhase *= 0.95f;
    }

    //  תנועה 
    void MoveForward (float dt){ float r=yawDeg*3.1415926f/180.0f; x+=std::sin(r)*moveSpeed*dt; z+=std::cos(r)*moveSpeed*dt; }
    void MoveBackward(float dt){ float r=yawDeg*3.1415926f/180.0f; x-=std::sin(r)*moveSpeed*dt; z-=std::cos(r)*moveSpeed*dt; }
    void StrafeLeft  (float dt){ float r=(yawDeg-90.0f)*3.1415926f/180.0f; x+=std::sin(r)*moveSpeed*dt; z+=std::cos(r)*moveSpeed*dt; }
    void StrafeRight (float dt){ float r=(yawDeg+90.0f)*3.1415926f/180.0f; x+=std::sin(r)*moveSpeed*dt; z+=std::cos(r)*moveSpeed*dt; }
    void TurnLeft    (float dt){ yawDeg -= turnSpeed * dt; }
    void TurnRight   (float dt){ yawDeg += turnSpeed * dt; }

    // תזוזה של זנב וראש
    void HeadYaw  (float d){ headYawDeg   = std::max(-45.0f, std::min(45.0f, headYawDeg   + d)); }
    void HeadPitch(float d){ headPitchDeg = std::max(-25.0f, std::min(25.0f, headPitchDeg + d)); }
    void TailYaw  (float d){ tailYawDeg   = std::max(-60.0f, std::min(60.0f, tailYawDeg   + d)); }
    void TailPitch(float d){ tailPitchDeg = std::max(-10.0f, std::min(35.0f, tailPitchDeg + d)); }
};





