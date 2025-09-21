#define GRASS_COLOR_R 0.3f
#define GRASS_COLOR_G 0.9f
#define GRASS_COLOR_B 0.3f


#pragma once
#include <GL/freeglut.h>
#include <GL/glu.h>
#include <cmath>

namespace Grass {

#include "../ui/material_settings.hpp"

inline void materialColor(float r, float g, float b, float shininess = 8.0f) {
    float diffScale = gMatDiffScale * gDiffGrass;
    float specScale = gMatSpecScale * gSpecGrass;
    GLfloat ambient[]  = { r*0.3f*diffScale, g*0.3f*diffScale, b*0.3f*diffScale, 1.0f };
    GLfloat diffuse[]  = { r*diffScale, g*diffScale, b*diffScale, 1.0f };
    GLfloat specular[] = { 0.08f*specScale, 0.08f*specScale, 0.08f*specScale, 1.0f };
    float finalShine = gShinGrass * gMatShininessScale;
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT,  ambient);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE,  diffuse);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, specular);
    glMaterialf (GL_FRONT_AND_BACK, GL_SHININESS, finalShine);
}

inline void drawGrassTile(float x0, float z0, float x1, float z1, bool alt) {
    // Add subtle dark texture effect to some tiles
    int ix = (int)std::floor(x0);
    int iz = (int)std::floor(z0);
    bool darkBlock = ((ix/2 + iz/2) % 4 == 0); // checker pattern, every 4th block
    float darken = darkBlock ? -0.10f : 0.0f;
    float g1 = alt ? 0.68f : 0.62f;
    float k = 0.02f * std::sin((x0+z0)*0.2f);
    materialColor(0.10f+k+darken, g1+k+darken, 0.10f+k+darken);
    glBegin(GL_QUADS);
    glNormal3f(0,1,0);
    glVertex3f(x0, 0.0f, z0);
    glVertex3f(x1, 0.0f, z0);
    glVertex3f(x1, 0.0f, z1);
    glVertex3f(x0, 0.0f, z1);
    glEnd();
    glDisable(GL_LIGHTING);
    glColor3f(0.0f, 0.25f+darken, 0.0f);
    glBegin(GL_LINE_LOOP);
    glVertex3f(x0, 0.001f, z0);
    glVertex3f(x1, 0.001f, z0);
    glVertex3f(x1, 0.001f, z1);
    glVertex3f(x0, 0.001f, z1);
    glEnd();
    glEnable(GL_LIGHTING);
}

inline void DrawInfiniteGrass(float halfExtent = 500.0f, float tileSize = 5.0f) {
    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_LIGHTING_BIT | GL_POLYGON_BIT);
    glEnable(GL_LIGHTING);
    glShadeModel(GL_SMOOTH);
    int tiles = int((halfExtent*2.0f)/tileSize);
    float start = -halfExtent;
    bool altRow = false;
    for (int i = 0; i < tiles; ++i) {
        bool alt = altRow;
        float z0 = start + i*tileSize;
        float z1 = z0 + tileSize;
        for (int j = 0; j < tiles; ++j) {
            float x0 = start + j*tileSize;
            float x1 = x0 + tileSize;
            drawGrassTile(x0, z0, x1, z1, alt);
            alt = !alt;
        }
        altRow = !altRow;
    }
    glDisable(GL_LIGHTING);
    glLineWidth(2.0f);
    glColor4f(0.0f, 0.5f, 0.0f, 0.75f);
    glBegin(GL_LINE_LOOP);
    for (int a=0; a<180; ++a) {
        float th = a * 3.1415926f * 2.0f / 180.0f;
        glVertex3f(std::cos(th)*halfExtent, 0.002f, std::sin(th)*halfExtent);
    }
    glEnd();
    glPopAttrib();
}

}
