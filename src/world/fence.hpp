
#pragma once
#include <GL/freeglut.h>
#include <GL/glu.h>
#include <cmath>
#include "../ui/material_settings.hpp"

namespace Fence {

inline void metalMaterial(float tint = 0.85f) {
    float diffScale = gMatDiffScale * gDiffFence;
    float specScale = gMatSpecScale * gSpecFence;
    GLfloat amb[]  = { 0.2f*tint*diffScale, 0.2f*tint*diffScale, 0.22f*tint*diffScale, 1.0f };
    GLfloat diff[] = { 0.6f*tint*diffScale, 0.62f*tint*diffScale, 0.65f*tint*diffScale, 1.0f };
    GLfloat spc[]  = { 0.95f*specScale, 0.95f*specScale, 0.95f*specScale, 1.0f };
    float finalShine = gShinFence * gMatShininessScale;
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, amb);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, diff);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, spc);
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, finalShine);
}

inline void cylinder(float r, float h) {
    GLUquadric* q = gluNewQuadric();
    gluQuadricNormals(q, GLU_SMOOTH);
    gluCylinder(q, r, r, h, 12, 1);
    glPushMatrix(); glRotatef(180,1,0,0); gluDisk(q, 0, r, 12, 1); glPopMatrix();
    glPushMatrix(); glTranslatef(0,0, h); gluDisk(q, 0, r, 12, 1); glPopMatrix();
    gluDeleteQuadric(q);
}

inline void drawPost(float height=1.2f, float radius=0.03f) {
    glPushMatrix();
    metalMaterial();
    glRotatef(-90,1,0,0);
    cylinder(radius, height);
    glPopMatrix();
}

inline void drawRail(float length=6.0f, float radius=0.025f) {
    glPushMatrix();
    metalMaterial(0.9f);
    glRotatef(90,0,1,0); 
    cylinder(radius, length);
    glPopMatrix();
}

inline void DrawFenceRow(int posts=10, float spacing=0.7f) {
    glPushAttrib(GL_LIGHTING_BIT | GL_CURRENT_BIT | GL_ENABLE_BIT);
    glEnable(GL_LIGHTING);
    glShadeModel(GL_SMOOTH);
        #define FENCE_COLOR_R 0.8f
        #define FENCE_COLOR_G 0.6f
        #define FENCE_COLOR_B 0.3f
    
        glColor3f(FENCE_COLOR_R, FENCE_COLOR_G, FENCE_COLOR_B);
    float postHeight = 0.75f; 
    for (int i=0; i<posts; ++i) {
        glPushMatrix();
        float x = i * spacing;
        float wob = 1.0f + 0.02f*std::sin(i*0.8f);
        glTranslatef(x, 0.0f, 0.0f);
        glScalef(wob, 1.0f, wob);
        drawPost(postHeight, 0.03f);
        glPopMatrix();
    }
    for (int r = 0; r < 2; ++r) {
        float railY = (r == 0) ? 0.35f : 0.75f;
        glPushMatrix();
        glTranslatef(0.0f, railY, 0.0f);
        glColor3f(FENCE_COLOR_R, FENCE_COLOR_G, FENCE_COLOR_B);
        for (int i = 0; i < posts - 1; ++i) {
            glPushMatrix();
            float x = i * spacing;
            glTranslatef(x, 0.0f, 0.0f);
            drawRail(spacing, 0.025f);
            glPopMatrix();
        }
        glPopMatrix();
    }
    glPopAttrib();
}

} 
