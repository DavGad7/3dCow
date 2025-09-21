

#pragma once
#include <GL/freeglut.h>
#include <GL/glu.h>
#include <cmath>
#include "ui/material_settings.hpp"

namespace Tree {

inline void trunkMaterial() {
    float diffScale = gMatDiffScale * gDiffTree;
    float specScale = gMatSpecScale * gSpecTree;
    GLfloat amb[]  = {0.25f*diffScale, 0.13f*diffScale, 0.05f*diffScale, 1.0f};
    GLfloat diff[] = {0.55f*diffScale, 0.28f*diffScale, 0.10f*diffScale, 1.0f};
    GLfloat spc[]  = {0.08f*specScale, 0.05f*specScale, 0.04f*specScale, 1.0f};
    float finalShine = gShinTree * gMatShininessScale;
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT,  amb);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE,  diff);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, spc);
    glMaterialf (GL_FRONT_AND_BACK, GL_SHININESS, finalShine);
}
    
    #define TREE_TRUNK_COLOR_R 0.6f
    #define TREE_TRUNK_COLOR_G 0.4f
    #define TREE_TRUNK_COLOR_B 0.2f
    #define TREE_LEAF_COLOR_R 0.2f
    #define TREE_LEAF_COLOR_G 0.8f
    #define TREE_LEAF_COLOR_B 0.2f
    

inline void leafMaterial() {
    float diffScale = gMatDiffScale * gDiffTree;
    float specScale = gMatSpecScale * gSpecTree;
    GLfloat amb[]  = {0.10f*diffScale, 0.35f*diffScale, 0.10f*diffScale, 1.0f};
    GLfloat diff[] = {0.15f*diffScale, 0.70f*diffScale, 0.15f*diffScale, 1.0f};
    GLfloat spc[]  = {0.06f*specScale, 0.08f*specScale, 0.06f*specScale, 1.0f};
    float finalShine = gShinTree * gMatShininessScale;
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT,  amb);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE,  diff);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, spc);
    glMaterialf (GL_FRONT_AND_BACK, GL_SHININESS, finalShine);
}

inline void cylinder(float r, float h) {
    GLUquadric* q = gluNewQuadric();
    gluQuadricNormals(q, GLU_SMOOTH);
    gluCylinder(q, r, r*0.9, h, 14, 1);
    glPushMatrix(); glRotatef(180,1,0,0); gluDisk(q, 0, r, 14, 1); glPopMatrix();
    glPushMatrix(); glTranslatef(0,0,h);    gluDisk(q, 0, r*0.9, 14, 1); glPopMatrix();
    gluDeleteQuadric(q);
}

inline void DrawTree(float x=0, float z=0, float trunkH=1.5f) {
    glPushAttrib(GL_LIGHTING_BIT | GL_CURRENT_BIT | GL_ENABLE_BIT);
    glEnable(GL_LIGHTING);
    glPushMatrix();
    glTranslatef(x, 0.0f, z);
    // trunk
        glColor3f(TREE_TRUNK_COLOR_R, TREE_TRUNK_COLOR_G, TREE_TRUNK_COLOR_B);
    glPushMatrix();
    glRotatef(-90,1,0,0);
    cylinder(0.10f, trunkH);
    glPopMatrix();
    // canopy: cluster of offset spheres
        glColor3f(TREE_LEAF_COLOR_R, TREE_LEAF_COLOR_G, TREE_LEAF_COLOR_B);
    glPushMatrix();
    glTranslatef(0.0f, trunkH, 0.0f);
    const float R = 0.45f;
    glutSolidSphere(R, 18, 14);
    glPushMatrix(); glTranslatef( 0.30f, 0.10f,  0.10f); glutSolidSphere(0.35f, 16, 12); glPopMatrix();
    glPushMatrix(); glTranslatef(-0.25f, 0.05f, -0.10f); glutSolidSphere(0.32f, 16, 12); glPopMatrix();
    glPushMatrix(); glTranslatef( 0.05f, 0.20f, -0.25f); glutSolidSphere(0.30f, 16, 12); glPopMatrix();
    glPushMatrix(); glTranslatef(-0.10f, 0.22f,  0.20f); glutSolidSphere(0.28f, 16, 12); glPopMatrix();
    glPopMatrix();
    glPopMatrix();
    glPopAttrib();
}

} 
