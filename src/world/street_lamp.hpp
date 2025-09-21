// street_lamp.hpp — a stylized metal street lamp with a glowing head

#pragma once
#include <GL/freeglut.h>
#include <GL/glu.h>
#include <cmath>
#include <algorithm>
#include "../ui/material_settings.hpp"

namespace StreetLamp {

inline void metalChrome(float s=0.9f) {
    float diffScale = gMatDiffScale * gDiffLamp;
    float specScale = gMatSpecScale * gSpecLamp;
    GLfloat amb[]  = {0.20f*s*diffScale,0.20f*s*diffScale,0.22f*s*diffScale,1.0f};
    GLfloat diff[] = {0.55f*s*diffScale,0.58f*s*diffScale,0.65f*s*diffScale,1.0f};
    GLfloat spec[] = {1.0f*specScale,1.0f*specScale,1.0f*specScale,1.0f};
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT,  amb);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE,  diff);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, spec);
    // shininess scaled by global and per-object shininess
    glMaterialf (GL_FRONT_AND_BACK, GL_SHININESS, gShinLamp * gMatShininessScale);
}

inline void cylinder(float r, float h) {
    GLUquadric* q = gluNewQuadric();
    gluQuadricNormals(q, GLU_SMOOTH);
    gluCylinder(q, r, r, h, 18, 1);
    glPushMatrix(); glRotatef(180,1,0,0); gluDisk(q, 0, r, 18, 1); glPopMatrix();
    glPushMatrix(); glTranslatef(0,0,h); gluDisk(q, 0, r, 18, 1); glPopMatrix();
    gluDeleteQuadric(q);
}

inline void drawBulbGlass(float r=0.10f) {
    float diffScale = gMatDiffScale * gDiffLamp;
    float specScale = gMatSpecScale * gSpecLamp;
    GLfloat amb[]  = {0.9f*diffScale, 0.8f*diffScale, 0.4f*diffScale, 0.5f};
    GLfloat diff[] = {1.0f*diffScale, 0.95f*diffScale, 0.6f*diffScale, 0.5f};
    GLfloat spec[] = {1.0f*specScale, 1.0f*specScale, 1.0f*specScale, 0.6f};
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, amb);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, diff);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, spec);
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, gShinLamp * gMatShininessScale);
    glutSolidSphere(r, 24, 16);
}


inline void DrawLightShaft(float cutoffDeg, float intensity, float bulbOffset = 0.12f, float headY = 2.05f, float exponent = 8.0f);


inline void DrawLampWithLight(float x=0, float z=0, float intensity=1.0f,
                             float cutoffDeg=45.0f, float exponent=8.0f) {
   
    glPushAttrib(GL_CURRENT_BIT | GL_COLOR_BUFFER_BIT);
    glEnable(GL_LIGHTING);

    // צבעים
    #define LAMP_POLE_COLOR_R 0.5f
    #define LAMP_POLE_COLOR_G 0.5f
    #define LAMP_POLE_COLOR_B 0.5f
    #define LAMP_LIGHT_COLOR_R 1.0f
    #define LAMP_LIGHT_COLOR_G 1.0f
    #define LAMP_LIGHT_COLOR_B 0.6f

    glPushMatrix();
    glTranslatef(x, 0.0f, z);

    // עמוד
    GLboolean wasColorMat = glIsEnabled(GL_COLOR_MATERIAL);
    if (wasColorMat) glDisable(GL_COLOR_MATERIAL);
    glColor3f(LAMP_POLE_COLOR_R, LAMP_POLE_COLOR_G, LAMP_POLE_COLOR_B);
    metalChrome(0.9f);
    glPushMatrix();
        glRotatef(-90,1,0,0);
        cylinder(0.03f, 2.2f);
    glPopMatrix();

    // זרוע
    glPushMatrix();
        glTranslatef(0.0f, 2.2f, 0.0f);
        glRotatef(90,0,1,0);
        cylinder(0.02f, 0.5f);
    glPopMatrix();

    // --- ראש המנורה ---
    glPushMatrix();
        glTranslatef(0.5f, 2.05f, 0.0f);

    // נורה (זכוכית)
    GLfloat emOn[]  = {0.45f, 0.42f, 0.36f, 1.0f};
    GLfloat emOff[] = {0.0f, 0.0f, 0.0f, 1.0f};

        glPushMatrix();
            const float bulbY = -0.03f;
            glTranslatef(0.0f, bulbY, 0.0f);
            glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, emOn);
            drawBulbGlass(0.065f);
            glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, emOff);
        glPopMatrix();

        metalChrome(1.0f);
        glPushMatrix();
            const float capAboveBulb = 0.05f; // adjust to taste
            glTranslatef(0.0f, bulbY + capAboveBulb, 0.0f);
            glRotatef(-90, 1, 0, 0);
            glutSolidCone(0.14f, 0.20f, 32, 8);
        glPopMatrix();

    glEnable(GL_LIGHT1);

    GLfloat pos[] = { 0.0f, -0.03f, 0.0f, 1.0f };
    glLightfv(GL_LIGHT1, GL_POSITION, pos);

    GLfloat dir[] = { 0.0f, -1.0f, 0.0f };
    glLightfv(GL_LIGHT1, GL_SPOT_DIRECTION, dir);
    glLightf(GL_LIGHT1, GL_SPOT_CUTOFF,   cutoffDeg);
    glLightf(GL_LIGHT1, GL_SPOT_EXPONENT, exponent);
    GLfloat amb[]  = { 0.03f, 0.028f, 0.018f, 1.0f };
    GLfloat diff[] = { 1.6f*intensity, 1.45f*intensity, 1.05f*intensity, 1.0f };
    GLfloat spec[] = { 1.4f*intensity, 1.2f*intensity, 0.9f*intensity, 1.0f };
    glLightfv(GL_LIGHT1, GL_AMBIENT,  amb);
    glLightfv(GL_LIGHT1, GL_DIFFUSE,  diff);
    glLightfv(GL_LIGHT1, GL_SPECULAR, spec);
    glLightf(GL_LIGHT1, GL_CONSTANT_ATTENUATION,  1.0f);
    glLightf(GL_LIGHT1, GL_LINEAR_ATTENUATION,    0.01f);
    glLightf(GL_LIGHT1, GL_QUADRATIC_ATTENUATION, 0.0004f);

        DrawLightShaft(2.4f, 0.55f, 0.03f, 2.05f, exponent);

   
    glEnable(GL_LIGHT2);
    GLfloat pos2[] = { 0.0f, -0.02f, 0.0f, 1.0f };
    glLightfv(GL_LIGHT2, GL_POSITION, pos2);
    GLfloat amb2[]  = { 0.03f*intensity, 0.03f*intensity, 0.02f*intensity, 1.0f };
    GLfloat diff2[] = { 1.05f*intensity, 1.00f*intensity, 0.8f*intensity, 1.0f };
    GLfloat spec2[] = { 0.5f*intensity, 0.45f*intensity, 0.35f*intensity, 1.0f };
    glLightfv(GL_LIGHT2, GL_AMBIENT,  amb2);
    glLightfv(GL_LIGHT2, GL_DIFFUSE,  diff2);
    glLightfv(GL_LIGHT2, GL_SPECULAR, spec2);
    glLightf(GL_LIGHT2, GL_CONSTANT_ATTENUATION,  1.0f);
    glLightf(GL_LIGHT2, GL_LINEAR_ATTENUATION,    0.025f);
    glLightf(GL_LIGHT2, GL_QUADRATIC_ATTENUATION, 0.002f);


    glPopMatrix(); 

    if (wasColorMat) glEnable(GL_COLOR_MATERIAL);

    glPopMatrix(); 

    glPopAttrib();
}

inline void DrawLightShaft(float cutoffDeg, float intensity, float bulbOffset, float headY, float exponent) {

    float apexY = headY - bulbOffset;
    // distance from bulb apex down to ground (approx)
    float dist = apexY;
    if (dist <= 0.01f) dist = 0.01f;
    float cutoffRad = cutoffDeg * 3.14159265f / 180.0f;
    float baseRadius = std::tan(cutoffRad) * dist;
    float length = dist * 0.96f; 
    float aOuter = fminf(0.5f, 0.12f * intensity);
    float aInner = fminf(0.4f, 0.06f * intensity * (1.0f + exponent*0.05f));

    glPushAttrib(GL_ENABLE_BIT | GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glDisable(GL_LIGHTING);
    glDisable(GL_CULL_FACE);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);

    glPushMatrix();

    glTranslatef(0.0f, -headY + 0.01f, 0.0f);
        glRotatef(-90, 1, 0, 0);

    glColor4f(1.0f, 0.97f, 0.85f, aOuter);
    glutSolidCone(baseRadius, length, 40, 1);

    float innerScale = fmaxf(0.15f, 0.55f - exponent*0.02f);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE);
    glColor4f(1.0f, 0.95f, 0.75f, aInner);
    glutSolidCone(baseRadius*innerScale, length*0.95f, 36, 1);
    glPopMatrix();

    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);
    glEnable(GL_LIGHTING);
    glPopAttrib();
}

} // namespace StreetLamp
