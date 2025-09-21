

#include <GL/freeglut.h>
#include <GL/glu.h>

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

#include "ui/material_settings.hpp"
#include "world/grass.hpp"
#include "world/fence.hpp"
#include "world/street_lamp.hpp"
#include "world/tree.hpp"
#include "cow/cow.hpp"

bool  gMenuGrabbed = false;

template <class T>
static inline T clampv(T v, T lo, T hi) { return std::max(lo, std::min(hi, v)); }

static inline float wrapDeg360(float a) {
    a = std::fmod(a, 360.0f);
    if (a < 0.0f) a += 360.0f;
    return a;
}

// טווחי סליידרים
const float kAmbMin=0.f, kAmbMax=1.f;
const float kDifMin=0.f, kDifMax=1.f;
const float kSpcMin=0.f, kSpcMax=1.f;
const float kCamHMin=1.f, kCamHMax=20.f;
const float kLampIMin=0.1f, kLampIMax=1.5f;
const float kLampAngleStep  = 2.0f;
const float kLampIntensityStep = 0.01f;
const float kCamHStep  = 0.2f;
const float kLampCutoffMin = 10.0f, kLampCutoffMax = 60.0f;
const float kLampCutoffStep = 1.0f;
const float kLampExpMin = 0.0f, kLampExpMax = 50.0f;
const float kLampExpStep = 1.0f;
const float kLampXMin = -6.0f, kLampXMax = 6.0f;
const float kLampZMin = -6.0f, kLampZMax = 6.0f;
const float kLampPosStep = 0.1f;

int   gMouseLastX = -1, gMouseLastY = -1;
bool  gMouseDragging = false;

Cow   gCow;

// מצלמה
float gCamYaw = 30.0f, gCamPitch = 20.0f, gCamDist = 6.0f;
float gCamHeight = 5.0f;
bool  gCameraFirstPerson = false;
float gFPYaw = 0.0f, gFPPitch = 0.0f;

// תאורה כללית
float gLightAmbient = 0.35f, gLightDiffuse = 0.9f, gLightSpecular = 0.6f;
int   gActiveSlider = 0;

bool  gForward=false, gBackward=false, gLeft=false, gRight=false, gTurnL=false, gTurnR=false;
float gAmbient = 0.35f; // שמור לתאימות כפתורי +/-

// מנורה אינטראקטיבית
float gLampIntensity = 1.0f;
float gLampAngle = 0.0f; // מעלות
float gLampX = 2.0f, gLampZ = 1.5f;
float gLampCutoff = 45.0f;
float gLampExponent = 8.0f;

// תתי־תפריטים
bool gDropLampControls = true;
bool gDropLights = true;
bool gDropReflect = false;

// מקדמי חומרים
float gMatDiffScale = 1.0f;
float gMatSpecScale = 1.0f;
float gMatShininessScale = 1.0f;

// Ns פר־אובייקט
float gShinCow = 16.0f;
float gShinGrass = 8.0f;
float gShinTree = 12.0f;
float gShinFence = 80.0f;
float gShinLamp = 128.0f;

// Diff/Spec פר־אובייקט
float gDiffCow = 1.0f, gSpecCow = 1.0f;
float gDiffGrass = 1.0f, gSpecGrass = 1.0f;
float gDiffTree = 1.0f, gSpecTree = 1.0f;
float gDiffFence = 1.0f, gSpecFence = 1.0f;
float gDiffLamp = 1.0f, gSpecLamp = 1.0f;

bool  gShowHelp = false;

// תזמון
int   gPrevMS = 0;

static inline void DrawCaret(bool open, float cx, float cy, float s) {
    glBegin(GL_TRIANGLES);
    if (open) {
        glVertex2f(cx - s, cy - s);
        glVertex2f(cx + s, cy - s);
        glVertex2f(cx,     cy + s);
    } else {
        glVertex2f(cx - s, cy - s);
        glVertex2f(cx - s, cy + s);
        glVertex2f(cx + s, cy);
    }
    glEnd();
}

static void BuildMenuLists(std::vector<const char*>& labels, std::vector<const char*>& expls, std::vector<float>& vals) {
    labels.clear(); expls.clear(); vals.clear();
    const char* hdrLights = "Lights";
    labels.push_back(hdrLights);
    expls.push_back("Toggle to expand scene light controls");
    vals.push_back(0.0f);
    if (gDropLights) {
        labels.push_back("Ambient"); expls.push_back("Ambient: overall scene base light"); vals.push_back(clampv(gLightAmbient,  kAmbMin,  kAmbMax));
        labels.push_back("Diffuse"); expls.push_back("Diffuse: direct light color intensity"); vals.push_back(clampv(gLightDiffuse,  kDifMin,  kDifMax));
        labels.push_back("Specular"); expls.push_back("Specular: highlight strength"); vals.push_back(clampv(gLightSpecular, kSpcMin,  kSpcMax));
    }
    const char* hdrLamp = "Lamp Controls";
    labels.push_back(hdrLamp); expls.push_back("Toggle to expand lamp controls"); vals.push_back(0.0f);
    if (gDropLampControls) {
        labels.push_back("LampIntensity"); expls.push_back("Brightness of lamp's point light"); vals.push_back((clampv(gLampIntensity, kLampIMin, kLampIMax)-kLampIMin)/(kLampIMax-kLampIMin));
        labels.push_back("LampAngle"); expls.push_back("Rotate lamp head direction"); vals.push_back(wrapDeg360(gLampAngle)/360.0f);
        labels.push_back("LampCutoff"); expls.push_back("Spot cone half-angle (degrees)"); vals.push_back((clampv(gLampCutoff, kLampCutoffMin, kLampCutoffMax)-kLampCutoffMin)/(kLampCutoffMax-kLampCutoffMin));
        labels.push_back("LampExpo"); expls.push_back("Spot concentration (exponent)"); vals.push_back((clampv(gLampExponent, kLampExpMin, kLampExpMax)-kLampExpMin)/(kLampExpMax-kLampExpMin));
        labels.push_back("LampPosX"); expls.push_back("Move lamp X position"); vals.push_back((clampv(gLampX, kLampXMin, kLampXMax)-kLampXMin)/(kLampXMax-kLampXMin));
        labels.push_back("LampPosZ"); expls.push_back("Move lamp Z position"); vals.push_back((clampv(gLampZ, kLampZMin, kLampZMax)-kLampZMin)/(kLampZMax-kLampZMin));
    }
    const char* hdrReflect = "Material Reflectance";
    labels.push_back(hdrReflect); expls.push_back("Toggle to adjust object reflectance"); vals.push_back(0.0f);
    if (gDropReflect) {
        float objDiffFrac = (clampv(gMatDiffScale, 0.5f, 2.0f) - 0.5f) / (2.0f - 0.5f);
        float objSpecFrac = clampv(gMatSpecScale, 0.0f, 2.0f) / 2.0f;
        float objShinFrac = (clampv(gMatShininessScale, 0.5f, 2.0f) - 0.5f) / (2.0f - 0.5f);
        labels.push_back("ObjDiffScale"); expls.push_back("Global multiplier for object diffuse colors"); vals.push_back(objDiffFrac);
        labels.push_back("ObjSpecScale"); expls.push_back("Global multiplier for object specular strength"); vals.push_back(objSpecFrac);
        labels.push_back("ObjShinScale"); expls.push_back("Global multiplier for object shininess"); vals.push_back(objShinFrac);
        labels.push_back("ShinCow"); expls.push_back("Cow shininess (Ns)"); vals.push_back(clampv(gShinCow/128.0f, 0.0f, 1.0f));
        labels.push_back("ShinGrass"); expls.push_back("Grass shininess (Ns)"); vals.push_back(clampv(gShinGrass/128.0f, 0.0f, 1.0f));
        labels.push_back("ShinTree"); expls.push_back("Tree shininess (Ns)"); vals.push_back(clampv(gShinTree/128.0f, 0.0f, 1.0f));
        labels.push_back("ShinFence"); expls.push_back("Fence shininess (Ns)"); vals.push_back(clampv(gShinFence/128.0f, 0.0f, 1.0f));
        labels.push_back("ShinLamp"); expls.push_back("Lamp shininess (Ns)"); vals.push_back(clampv(gShinLamp/128.0f, 0.0f, 1.0f));
        labels.push_back("DiffCow"); expls.push_back("Cow diffuse multiplier"); vals.push_back(clampv(gDiffCow, 0.0f, 2.0f) / 2.0f);
        labels.push_back("SpecCow"); expls.push_back("Cow specular multiplier"); vals.push_back(clampv(gSpecCow, 0.0f, 2.0f) / 2.0f);
        labels.push_back("DiffGrass"); expls.push_back("Grass diffuse multiplier"); vals.push_back(clampv(gDiffGrass, 0.0f, 2.0f) / 2.0f);
        labels.push_back("SpecGrass"); expls.push_back("Grass specular multiplier"); vals.push_back(clampv(gSpecGrass, 0.0f, 2.0f) / 2.0f);
        labels.push_back("DiffTree"); expls.push_back("Tree diffuse multiplier"); vals.push_back(clampv(gDiffTree, 0.0f, 2.0f) / 2.0f);
        labels.push_back("SpecTree"); expls.push_back("Tree specular multiplier"); vals.push_back(clampv(gSpecTree, 0.0f, 2.0f) / 2.0f);
        labels.push_back("DiffFence"); expls.push_back("Fence diffuse multiplier"); vals.push_back(clampv(gDiffFence, 0.0f, 2.0f) / 2.0f);
        labels.push_back("SpecFence"); expls.push_back("Fence specular multiplier"); vals.push_back(clampv(gSpecFence, 0.0f, 2.0f) / 2.0f);
        labels.push_back("DiffLamp"); expls.push_back("Lamp diffuse multiplier"); vals.push_back(clampv(gDiffLamp, 0.0f, 2.0f) / 2.0f);
        labels.push_back("SpecLamp"); expls.push_back("Lamp specular multiplier"); vals.push_back(clampv(gSpecLamp, 0.0f, 2.0f) / 2.0f);
    }
}

static inline void BuildMenuLabels(std::vector<const char*>& out) {
    out.clear();
    std::vector<const char*> labels;
    std::vector<const char*> expls;
    std::vector<float> vals;
    BuildMenuLists(labels, expls, vals);
    // copy labels into out
    for (const char* L : labels) out.push_back(L);
}

// עדכון ערך סליידר לפי תווית ואחוז [0..1]
static inline void SetSliderValueByLabel(const char* label, float frac) {
    auto lerp = [](float a, float b, float t){ return a + (b-a)*t; };
    if (strcmp(label, "Ambient") == 0) {
        gLightAmbient = clampv(lerp(kAmbMin, kAmbMax, frac), kAmbMin, kAmbMax);
    } else if (strcmp(label, "Diffuse") == 0) {
        gLightDiffuse = clampv(lerp(kDifMin, kDifMax, frac), kDifMin, kDifMax);
    } else if (strcmp(label, "Specular") == 0) {
        gLightSpecular = clampv(lerp(kSpcMin, kSpcMax, frac), kSpcMin, kSpcMax);
    } else if (strcmp(label, "LampIntensity") == 0) {
        gLampIntensity = clampv(lerp(kLampIMin, kLampIMax, frac), kLampIMin, kLampIMax);
    } else if (strcmp(label, "LampAngle") == 0) {
        gLampAngle = wrapDeg360(frac * 360.0f);
    } else if (strcmp(label, "LampCutoff") == 0) {
        gLampCutoff = clampv(lerp(kLampCutoffMin, kLampCutoffMax, frac), kLampCutoffMin, kLampCutoffMax);
    } else if (strcmp(label, "LampExpo") == 0) {
        gLampExponent = clampv(lerp(kLampExpMin, kLampExpMax, frac), kLampExpMin, kLampExpMax);
    } else if (strcmp(label, "LampPosX") == 0) {
        gLampX = clampv(lerp(kLampXMin, kLampXMax, frac), kLampXMin, kLampXMax);
    } else if (strcmp(label, "LampPosZ") == 0) {
        gLampZ = clampv(lerp(kLampZMin, kLampZMax, frac), kLampZMin, kLampZMax);
    } else if (strcmp(label, "ObjDiffScale") == 0) {
        gMatDiffScale = clampv(lerp(0.5f, 2.0f, frac), 0.5f, 2.0f);
    } else if (strcmp(label, "ObjSpecScale") == 0) {
        gMatSpecScale = clampv(lerp(0.0f, 2.0f, frac), 0.0f, 2.0f);
    } else if (strcmp(label, "ObjShinScale") == 0) {
        gMatShininessScale = clampv(lerp(0.5f, 2.0f, frac), 0.5f, 2.0f);
    } else if (strcmp(label, "ShinCow") == 0) {
        gShinCow = clampv(frac * 128.0f, 1.0f, 128.0f);
    } else if (strcmp(label, "ShinGrass") == 0) {
        gShinGrass = clampv(frac * 128.0f, 1.0f, 128.0f);
    } else if (strcmp(label, "ShinTree") == 0) {
        gShinTree = clampv(frac * 128.0f, 1.0f, 128.0f);
    } else if (strcmp(label, "ShinFence") == 0) {
        gShinFence = clampv(frac * 128.0f, 1.0f, 128.0f);
    } else if (strcmp(label, "ShinLamp") == 0) {
        gShinLamp = clampv(frac * 128.0f, 1.0f, 128.0f);
    } else if (strcmp(label, "DiffCow") == 0) {
        gDiffCow = clampv(frac * 2.0f, 0.0f, 2.0f);
    } else if (strcmp(label, "SpecCow") == 0) {
        gSpecCow = clampv(frac * 2.0f, 0.0f, 2.0f);
    } else if (strcmp(label, "DiffGrass") == 0) {
        gDiffGrass = clampv(frac * 2.0f, 0.0f, 2.0f);
    } else if (strcmp(label, "SpecGrass") == 0) {
        gSpecGrass = clampv(frac * 2.0f, 0.0f, 2.0f);
    } else if (strcmp(label, "DiffTree") == 0) {
        gDiffTree = clampv(frac * 2.0f, 0.0f, 2.0f);
    } else if (strcmp(label, "SpecTree") == 0) {
        gSpecTree = clampv(frac * 2.0f, 0.0f, 2.0f);
    } else if (strcmp(label, "DiffFence") == 0) {
        gDiffFence = clampv(frac * 2.0f, 0.0f, 2.0f);
    } else if (strcmp(label, "SpecFence") == 0) {
        gSpecFence = clampv(frac * 2.0f, 0.0f, 2.0f);
    } else if (strcmp(label, "DiffLamp") == 0) {
        gDiffLamp = clampv(frac * 2.0f, 0.0f, 2.0f);
    } else if (strcmp(label, "SpecLamp") == 0) {
        gSpecLamp = clampv(frac * 2.0f, 0.0f, 2.0f);
    }
}

// הסצנה
void setLights() {
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_LIGHT1);
    glEnable(GL_LIGHT2);
    GLfloat amb[]  = { gLightAmbient, gLightAmbient, gLightAmbient, 1.0f };
    GLfloat diff[] = { gLightDiffuse, gLightDiffuse, gLightDiffuse, 1.0f };
    GLfloat spc[]  = { gLightSpecular, gLightSpecular, gLightSpecular, 1.0f };
    GLfloat pos[]  = { 0.0f, 5.0f, 0.0f, 1.0f };
    glLightfv(GL_LIGHT0, GL_AMBIENT,  amb);
    glLightfv(GL_LIGHT0, GL_DIFFUSE,  diff);
    glLightfv(GL_LIGHT0, GL_SPECULAR, spc);
    glLightfv(GL_LIGHT0, GL_POSITION, pos);
}

void drawWorld() {
    Grass::DrawInfiniteGrass(120.0f, 3.0f);

    glPushMatrix(); glTranslatef(-2.0f, 0.0f, -3.0f); Fence::DrawFenceRow(14, 0.5f); glPopMatrix();
    glPushMatrix(); glTranslatef(-2.0f, 0.0f, -3.2f); glRotatef(90,0,1,0); Fence::DrawFenceRow(10, 0.5f); glPopMatrix();

    glPushMatrix();
    glTranslatef(gLampX, 0.0f, gLampZ);
    glRotatef(gLampAngle, 0, 1, 0);
    glPushMatrix();
    glTranslatef(0.5f, 2.05f, 0.0f);
    StreetLamp::DrawLightShaft(gLampCutoff, gLampIntensity, 0.03f, 2.05f, gLampExponent);
    glPopMatrix();
    StreetLamp::DrawLampWithLight(0.0f, 0.0f, gLampIntensity, gLampCutoff, gLampExponent);
    glPopMatrix();

    Tree::DrawTree(-1.0f, 2.0f, 1.6f);
    Tree::DrawTree( 2.5f,-1.5f, 1.8f);
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    // מצלמה
    if (!gCameraFirstPerson) {
        float cy = std::max(gCamHeight, gCamDist * std::sin(gCamPitch*3.14159f/180.0f));
        float cz = gCamDist * std::cos(gCamPitch*3.14159f/180.0f);
        float cx = cz * std::sin(gCamYaw*3.14159f/180.0f);
        float cz2= cz * std::cos(gCamYaw*3.14159f/180.0f);
        gluLookAt(cx, cy, cz2, 0,0.5,0, 0,1,0);
    } else {
        float cowX = gCow.x, cowY = gCow.y + 0.55f, cowZ = gCow.z;
        float yawDeg = gCow.yawDeg;
        float yawRad = yawDeg * 3.14159f/180.0f;
        float pitchRad = gFPPitch * 3.14159f/180.0f;
        float lookDirX = std::cos(pitchRad) * std::sin(yawRad);
        float lookDirY = std::sin(pitchRad);
        float lookDirZ = std::cos(pitchRad) * std::cos(yawRad);
        float lookX = cowX + lookDirX;
        float lookY = cowY + lookDirY;
        float lookZ = cowZ + lookDirZ;
        gluLookAt(cowX, cowY, cowZ, lookX, lookY, lookZ, 0,1,0);
    }

    setLights();
    drawWorld();

    // פרה
    int ms = glutGet(GLUT_ELAPSED_TIME); float dt = (ms - gPrevMS) * 0.001f; gPrevMS = ms;
    bool moving = gForward || gBackward || gLeft || gRight || gTurnL || gTurnR;

    if (gForward)  gCow.MoveForward(dt);
    if (gBackward) gCow.MoveBackward(dt);
    if (gLeft)     gCow.StrafeRight(dt);
    if (gRight)    gCow.StrafeLeft(dt);
    if (gTurnL)    gCow.TurnRight(dt);
    if (gTurnR)    gCow.TurnLeft(dt);

    gCow.Update(dt, moving);
    gCow.Draw(dt);

    // שכבת UI
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    gluOrtho2D(0, 1280, 0, 720);
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();
    glDisable(GL_LIGHTING);
    glDisable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    float gap = 26;
    float menuW = 620;
    float menuX = 16, menuY = 16;

    // בניית רשימת תוויות + ערכים מוצגים
    std::vector<const char*> labels;
    BuildMenuLabels(labels);
    std::vector<float> vals; vals.reserve(labels.size());
    for (const char* L : labels) {
        if (strcmp(L,"Lights")==0 || strcmp(L,"Lamp Controls")==0 || strcmp(L,"Material Reflectance")==0) {
            vals.push_back(0.0f);
            continue;
        }
        if (strcmp(L,"Ambient")==0)          vals.push_back(clampv(gLightAmbient,  kAmbMin,  kAmbMax));
        else if (strcmp(L,"Diffuse")==0)     vals.push_back(clampv(gLightDiffuse,  kDifMin,  kDifMax));
        else if (strcmp(L,"Specular")==0)    vals.push_back(clampv(gLightSpecular, kSpcMin,  kSpcMax));
        else if (strcmp(L,"LampIntensity")==0) vals.push_back((clampv(gLampIntensity, kLampIMin, kLampIMax)-kLampIMin)/(kLampIMax-kLampIMin));
        else if (strcmp(L,"LampAngle")==0)     vals.push_back(wrapDeg360(gLampAngle)/360.0f);
        else if (strcmp(L,"LampCutoff")==0)    vals.push_back((clampv(gLampCutoff, kLampCutoffMin, kLampCutoffMax)-kLampCutoffMin)/(kLampCutoffMax-kLampCutoffMin));
        else if (strcmp(L,"LampExpo")==0)      vals.push_back((clampv(gLampExponent, kLampExpMin, kLampExpMax)-kLampExpMin)/(kLampExpMax-kLampExpMin));
        else if (strcmp(L,"LampPosX")==0)      vals.push_back((clampv(gLampX, kLampXMin, kLampXMax)-kLampXMin)/(kLampXMax-kLampXMin));
        else if (strcmp(L,"LampPosZ")==0)      vals.push_back((clampv(gLampZ, kLampZMin, kLampZMax)-kLampZMin)/(kLampZMax-kLampZMin));
        else if (strcmp(L,"ObjDiffScale")==0)  vals.push_back((clampv(gMatDiffScale, 0.5f, 2.0f)-0.5f)/(2.0f-0.5f));
        else if (strcmp(L,"ObjSpecScale")==0)  vals.push_back(clampv(gMatSpecScale, 0.0f, 2.0f)/2.0f);
        else if (strcmp(L,"ObjShinScale")==0)  vals.push_back((clampv(gMatShininessScale, 0.5f, 2.0f)-0.5f)/(2.0f-0.5f));
        else if (strcmp(L,"ShinCow")==0)       vals.push_back(clampv(gShinCow/128.0f, 0.0f, 1.0f));
        else if (strcmp(L,"ShinGrass")==0)     vals.push_back(clampv(gShinGrass/128.0f, 0.0f, 1.0f));
        else if (strcmp(L,"ShinTree")==0)      vals.push_back(clampv(gShinTree/128.0f, 0.0f, 1.0f));
        else if (strcmp(L,"ShinFence")==0)     vals.push_back(clampv(gShinFence/128.0f, 0.0f, 1.0f));
        else if (strcmp(L,"ShinLamp")==0)      vals.push_back(clampv(gShinLamp/128.0f, 0.0f, 1.0f));
        else if (strcmp(L,"DiffCow")==0)       vals.push_back(clampv(gDiffCow, 0.0f, 2.0f)/2.0f);
        else if (strcmp(L,"SpecCow")==0)       vals.push_back(clampv(gSpecCow, 0.0f, 2.0f)/2.0f);
        else if (strcmp(L,"DiffGrass")==0)     vals.push_back(clampv(gDiffGrass, 0.0f, 2.0f)/2.0f);
        else if (strcmp(L,"SpecGrass")==0)     vals.push_back(clampv(gSpecGrass, 0.0f, 2.0f)/2.0f);
        else if (strcmp(L,"DiffTree")==0)      vals.push_back(clampv(gDiffTree, 0.0f, 2.0f)/2.0f);
        else if (strcmp(L,"SpecTree")==0)      vals.push_back(clampv(gSpecTree, 0.0f, 2.0f)/2.0f);
        else if (strcmp(L,"DiffFence")==0)     vals.push_back(clampv(gDiffFence, 0.0f, 2.0f)/2.0f);
        else if (strcmp(L,"SpecFence")==0)     vals.push_back(clampv(gSpecFence, 0.0f, 2.0f)/2.0f);
        else if (strcmp(L,"DiffLamp")==0)      vals.push_back(clampv(gDiffLamp, 0.0f, 2.0f)/2.0f);
        else if (strcmp(L,"SpecLamp")==0)      vals.push_back(clampv(gSpecLamp, 0.0f, 2.0f)/2.0f);
        else                                   vals.push_back(0.0f);
    }

    const int nSliders = (int)labels.size();
    float menuH = 24 + nSliders * gap + 36;
    float sx = menuX+12, sy = menuY+menuH-24, sw = 280, sh = 14;

    // רקע
    glColor4f(0.18f, 0.22f, 0.32f, 0.7f);
    glBegin(GL_QUADS);
        glVertex2f(menuX, menuY);
        glVertex2f(menuX+menuW, menuY);
        glVertex2f(menuX+menuW, menuY+menuH);
        glVertex2f(menuX, menuY+menuH);
    glEnd();

    // רשומות
    for (int i=0; i<nSliders; ++i) {
        const char* L = labels[i];
        bool isHeader = (strcmp(L,"Lights")==0 || strcmp(L,"Lamp Controls")==0 || strcmp(L,"Material Reflectance")==0);
        float v = vals[i];
        if (!isHeader) {
            glColor4f(0.25f,0.25f,0.25f,0.7f); glRectf(sx,sy-i*gap, sx+sw,sy+sh-i*gap);
            glColor4f(0.6f,0.8f,0.6f,0.85f);   glRectf(sx,sy-i*gap, sx+sw*v,sy+sh-i*gap);
            if (gActiveSlider==i+1) { glColor4f(1,0.5,0,0.9f); glRectf(sx+sw*v-3,sy-2-i*gap,sx+sw*v+3,sy+sh+2-i*gap); }
        } else {
            glColor4f(0.22f,0.28f,0.38f,0.95f); glRectf(sx,sy-i*gap, sx+sw,sy+sh-i*gap);
            float cx = sx + 6.0f;
            float cy = sy - i*gap + sh*0.5f;
            float s  = 5.0f;
            glDisable(GL_LIGHTING);
            glColor3f(1.0f, 0.95f, 0.7f);
            bool open = (strcmp(L,"Lights")==0) ? gDropLights : (strcmp(L,"Lamp Controls")==0) ? gDropLampControls : gDropReflect;
            DrawCaret(open, cx, cy, s);
            glEnable(GL_LIGHTING);
        }

        // שם
        glColor3f(1,1,1);
        glRasterPos2f(sx+sw+12, sy+2-i*gap);
        for (const char* p=L; *p; ++p) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, *p);

        // תצוגת ערך קצרה
        char buf[64] = {0};
        if (!isHeader) {
            if      (strcmp(L,"LampPosX")==0) snprintf(buf, sizeof(buf), "%.2f", gLampX);
            else if (strcmp(L,"LampPosZ")==0) snprintf(buf, sizeof(buf), "%.2f", gLampZ);
            else if (strcmp(L,"LampAngle")==0)snprintf(buf, sizeof(buf), "%.0f", gLampAngle);
            else if (strcmp(L,"LampIntensity")==0) snprintf(buf, sizeof(buf), "%.2f", gLampIntensity);
            else if (strcmp(L,"LampCutoff")==0)    snprintf(buf, sizeof(buf), "%.0f", gLampCutoff);
            else if (strcmp(L,"LampExpo")==0)      snprintf(buf, sizeof(buf), "%.0f", gLampExponent);
            else if (strcmp(L,"ObjDiffScale")==0)  snprintf(buf, sizeof(buf), "%.2f", gMatDiffScale);
            else if (strcmp(L,"ObjSpecScale")==0)  snprintf(buf, sizeof(buf), "%.2f", gMatSpecScale);
            else if (strcmp(L,"ObjShinScale")==0)  snprintf(buf, sizeof(buf), "%.2f", gMatShininessScale);
            else if (strcmp(L,"ShinCow")==0)       snprintf(buf, sizeof(buf), "%.0f", gShinCow);
            else if (strcmp(L,"ShinGrass")==0)     snprintf(buf, sizeof(buf), "%.0f", gShinGrass);
            else if (strcmp(L,"ShinTree")==0)      snprintf(buf, sizeof(buf), "%.0f", gShinTree);
            else if (strcmp(L,"ShinFence")==0)     snprintf(buf, sizeof(buf), "%.0f", gShinFence);
            else if (strcmp(L,"ShinLamp")==0)      snprintf(buf, sizeof(buf), "%.0f", gShinLamp);
            else if (strncmp(L,"Diff",4)==0 || strncmp(L,"Spec",4)==0) {
                if      (strcmp(L,"DiffCow")==0)    snprintf(buf, sizeof(buf), "%.2f", gDiffCow);
                else if (strcmp(L,"SpecCow")==0)    snprintf(buf, sizeof(buf), "%.2f", gSpecCow);
                else if (strcmp(L,"DiffGrass")==0)  snprintf(buf, sizeof(buf), "%.2f", gDiffGrass);
                else if (strcmp(L,"SpecGrass")==0)  snprintf(buf, sizeof(buf), "%.2f", gSpecGrass);
                else if (strcmp(L,"DiffTree")==0)   snprintf(buf, sizeof(buf), "%.2f", gDiffTree);
                else if (strcmp(L,"SpecTree")==0)   snprintf(buf, sizeof(buf), "%.2f", gSpecTree);
                else if (strcmp(L,"DiffFence")==0)  snprintf(buf, sizeof(buf), "%.2f", gDiffFence);
                else if (strcmp(L,"SpecFence")==0)  snprintf(buf, sizeof(buf), "%.2f", gSpecFence);
                else if (strcmp(L,"DiffLamp")==0)   snprintf(buf, sizeof(buf), "%.2f", gDiffLamp);
                else if (strcmp(L,"SpecLamp")==0)   snprintf(buf, sizeof(buf), "%.2f", gSpecLamp);
            } else {
                snprintf(buf, sizeof(buf), "%.2f", vals[i]);
            }
        }
        glRasterPos2f(sx+sw+120, sy+2-i*gap);
        for (const char* p=buf; *p; ++p) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, *p);
    }

    // כותרת
    glColor3f(1,0.95f,0.7f);
    glRasterPos2f(menuX+12, menuY+menuH-10);
    const char* title = "הגדרות";
    for (const char* p=title; *p; ++p) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, *p);

    // כפתור עזרה
    float helpX = menuX+menuW-90, helpY = menuY+menuH-28, helpW = 70, helpH = 24;
    glColor4f(0.3f,0.3f,0.5f,0.8f);
    glBegin(GL_QUADS);
        glVertex2f(helpX, helpY);
        glVertex2f(helpX+helpW, helpY);
        glVertex2f(helpX+helpW, helpY+helpH);
        glVertex2f(helpX, helpY+helpH);
    glEnd();
    glColor3f(1,1,1);
    glRasterPos2f(helpX+12, helpY+5);
    const char* helpLabel = "HELP";
    for (const char* p=helpLabel; *p; ++p) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, *p);

    // חלון עזרה
    if (gShowHelp) {
        float dropX = helpX, dropY = helpY-140, dropW = 260, dropH = 140;
        glColor4f(0.1f,0.1f,0.2f,0.95f);
        glBegin(GL_QUADS);
            glVertex2f(dropX, dropY);
            glVertex2f(dropX+dropW, dropY);
            glVertex2f(dropX+dropW, dropY+dropH);
            glVertex2f(dropX, dropY+dropH);
        glEnd();
        glColor3f(1,1,0.8f);
        float textY = dropY+dropH-18;
        const char* helpLines[] = {
            "Controls:",
            "You need to be in English on your keyboard for these to work",
            "TAB - Next slider in menu",
            "Arrows - Adjust selected slider",
            "V - Toggle camera/cow view",
            "Z/X - Camera height",
            "WASD (camera mode) - Move/rotate camera",
            "Mouse drag (camera mode) - Rotate camera",
            "WASD (cow mode) - Move cow",
            "Q/E - Rotate cow",
            "I/K/J/L - Move cow's head",
            "U/O - Move cow's tail",
            "T - Toggle tail auto-wag",
            "ESC - Quit"
        };
        for (int i=0; i<13; ++i) {
            glRasterPos2f(dropX+12, textY-i*12);
            for (const char* p=helpLines[i]; *p; ++p) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_10, *p);
        }
    }

    glDisable(GL_BLEND);
    glEnable(GL_DEPTH_TEST);
    glMatrixMode(GL_PROJECTION); glPopMatrix();
    glMatrixMode(GL_MODELVIEW);  glPopMatrix();
    glutSwapBuffers();
}
//שימוש בעכבר
void menuMouse(int button, int state, int x, int y) {
    if (button != GLUT_LEFT_BUTTON || state != GLUT_DOWN) return;

    float gap = 26; float menuW = 620; float menuX = 16, menuY = 16;

    std::vector<const char*> labels;
    BuildMenuLabels(labels);

    int nSliders = (int)labels.size();
    float menuH = 24 + nSliders*gap + 36;

    // מיפוי לפיקסלים
    int winW = glutGet(GLUT_WINDOW_WIDTH);
    int winH = glutGet(GLUT_WINDOW_HEIGHT);
    if (winW <= 0 || winH <= 0) return;

    float orthoX = x * (1280.0f / (float)winW);
    float orthoY = (float)(winH - y) * (720.0f / (float)winH);

    // כפתור עזרה
    float helpX = menuX+menuW-90, helpY = menuY+menuH-28, helpW = 70, helpH = 24;
    if (orthoX >= helpX && orthoX <= helpX + helpW && orthoY >= helpY && orthoY <= helpY + helpH) {
        gShowHelp = !gShowHelp; glutPostRedisplay(); return;
    }

    // תחומי תפריט
    if (orthoX < menuX || orthoX > menuX + menuW) return;
    if (orthoY < menuY || orthoY > menuY + menuH) return;

    float sy = menuY + menuH - 24;
    int clickedRow = (int)std::floor((sy - orthoY) / gap + 0.5f);
    if (clickedRow < 0 || clickedRow >= nSliders) return;

    const char* label = labels[clickedRow];
    if (strcmp(label, "Lights") == 0)              { gDropLights = !gDropLights; glutPostRedisplay(); return; }
    if (strcmp(label, "Lamp Controls") == 0)       { gDropLampControls = !gDropLampControls; glutPostRedisplay(); return; }
    if (strcmp(label, "Material Reflectance") == 0){ gDropReflect = !gDropReflect; glutPostRedisplay(); return; }

    // התחלת גרירה על הסליידר
    float sx = menuX+12, sw = 280;
    float rowY = sy - clickedRow*gap;
    float winX0 = sx * (float)winW / 1280.0f;
    float winX1 = (sx+sw) * (float)winW / 1280.0f;
    float winRowTop    = winH - (rowY + 14) * (float)winH / 720.0f;
    float winRowBottom = winH - (rowY)      * (float)winH / 720.0f;

    if (x >= (int)winX0 && x <= (int)winX1 && y >= (int)winRowTop && y <= (int)winRowBottom) {
        gActiveSlider = clickedRow+1;
        gMenuGrabbed  = true;
        float frac;
        if      (x <= (int)winX0) frac = 0.0f;
        else if (x >= (int)winX1) frac = 1.0f;
        else                      frac = (x - winX0) / (winX1 - winX0);
    frac = clampv(frac, 0.0f, 1.0f);
    SetSliderValueByLabel(label, frac);
        glutPostRedisplay();
        return;
    }
}

// שינוי גודל חלון
void reshape(int w, int h) {
    glViewport(0,0,w,h);
    glMatrixMode(GL_PROJECTION); glLoadIdentity();
    gluPerspective(60.0, (double)w/h, 0.05, 400.0);
    glMatrixMode(GL_MODELVIEW);
}

void idle() { glutPostRedisplay(); }

// מקלדת
void keyboard(unsigned char k, int, int) {
    switch(k) {
        case 9: { // TAB
            std::vector<const char*> labels; BuildMenuLabels(labels);
            int n = (int)labels.size();
            gActiveSlider = (gActiveSlider+1) % (n+1);
            break;
        }
        case 'v': case 'V':
            gCameraFirstPerson = !gCameraFirstPerson;
            if (gCameraFirstPerson) gFPPitch = 0.0f;
            break;
        case 'z': case 'Z': gCamHeight = std::max(kCamHMin, gCamHeight - kCamHStep); break;
        case 'x': case 'X': gCamHeight = std::min(kCamHMax, gCamHeight + kCamHStep); break;

        case 'w': case 'W': gForward = true; break;
        case 's': case 'S': gBackward = true; break;
        case 'a': case 'A': gLeft = true; break;
        case 'd': case 'D': gRight = true; break;
        case 'q': case 'Q': gTurnL = true; break;
        case 'e': case 'E': gTurnR = true; break;

        case 'i': case 'I': gCow.HeadPitch( 2.0f); break;
        case 'k': case 'K': gCow.HeadPitch(-2.0f); break;
        case 'j': case 'J': gCow.HeadYaw(-2.0f); break;
        case 'l': case 'L': gCow.HeadYaw( 2.0f); break;
        case 'u': case 'U': gCow.TailYaw(-3.0f); gCow.tailAuto=false; break;
        case 'o': case 'O': gCow.TailYaw( 3.0f); gCow.tailAuto=false; break;
        case 't': case 'T': gCow.tailAuto = !gCow.tailAuto; break;

        case '+': gAmbient = std::min(1.0f, gAmbient+0.05f); break;
        case '-': gAmbient = std::max(0.0f, gAmbient-0.05f); break;

        case 27:  std::exit(0); break; // ESC
    }
}

// עכבר – סיבוב מצלמה/פרה וגרירת סליידר
void mouse(int button, int state, int x, int y) {
    if (button == GLUT_LEFT_BUTTON) {
        if (state == GLUT_DOWN) {
            gMouseDragging = true;
            gMouseLastX = x; gMouseLastY = y;
        } else {
            gMouseDragging = false;
            gMenuGrabbed = false;
        }
    }
    menuMouse(button, state, x, y);
}

void motion(int x, int y) {
    if (!gMouseDragging) return;
    int dx = x - gMouseLastX;
    int dy = y - gMouseLastY;

    if (gMenuGrabbed && gActiveSlider > 0) {
        float menuX = 16, menuW = 620; float sx = menuX+12, sw = 280;
        int winW = glutGet(GLUT_WINDOW_WIDTH);
        float winX0 = sx * (float)winW / 1280.0f;
        float winX1 = (sx+sw) * (float)winW / 1280.0f;
        float frac = (x - winX0) / (winX1 - winX0);
        frac = clampv(frac, 0.0f, 1.0f);

        std::vector<const char*> labels; BuildMenuLabels(labels);
        int idx = gActiveSlider - 1;
        if (idx >= 0 && idx < (int)labels.size()) {
            SetSliderValueByLabel(labels[idx], frac);
            glutPostRedisplay();
        }
    } else {
        if (!gCameraFirstPerson) {
            gCamYaw   -= dx * 0.5f;
            gCamPitch -= dy * 0.5f;
            gCamPitch = std::max(-89.0f, std::min(89.0f, gCamPitch));
        } else {
            gCow.yawDeg -= dx * 0.5f;
            gFPPitch    -= dy * 0.5f;
            gFPPitch = std::max(-89.0f, std::min(89.0f, gFPPitch));
        }
        glutPostRedisplay();
    }
    gMouseLastX = x; gMouseLastY = y;
}

// חיצים – שינוי ערכי סליידרים
void special(int k, int, int) {
    std::vector<const char*> labels; BuildMenuLabels(labels);
    if (gActiveSlider < 1 || gActiveSlider > (int)labels.size()) return;
    const char* activeLabel = labels[gActiveSlider-1];

    if (strcmp(activeLabel, "Ambient") == 0) {
        if (k==GLUT_KEY_LEFT)  gLightAmbient  = clampv(gLightAmbient -0.01f, kAmbMin, kAmbMax);
        if (k==GLUT_KEY_RIGHT) gLightAmbient  = clampv(gLightAmbient +0.01f, kAmbMin, kAmbMax);
    } else if (strcmp(activeLabel, "Diffuse") == 0) {
        if (k==GLUT_KEY_LEFT)  gLightDiffuse  = clampv(gLightDiffuse -0.01f, kDifMin, kDifMax);
        if (k==GLUT_KEY_RIGHT) gLightDiffuse  = clampv(gLightDiffuse +0.01f, kDifMin, kDifMax);
    } else if (strcmp(activeLabel, "Specular") == 0) {
        if (k==GLUT_KEY_LEFT)  gLightSpecular = clampv(gLightSpecular-0.01f, kSpcMin, kSpcMax);
        if (k==GLUT_KEY_RIGHT) gLightSpecular = clampv(gLightSpecular+0.01f, kSpcMin, kSpcMax);
    } else if (strcmp(activeLabel, "LampIntensity") == 0) {
        if (k==GLUT_KEY_LEFT)  gLampIntensity = clampv(gLampIntensity -kLampIntensityStep, kLampIMin, kLampIMax);
        if (k==GLUT_KEY_RIGHT) gLampIntensity = clampv(gLampIntensity +kLampIntensityStep, kLampIMin, kLampIMax);
    } else if (strcmp(activeLabel, "LampAngle") == 0) {
        if (k==GLUT_KEY_LEFT)  gLampAngle = wrapDeg360(gLampAngle - kLampAngleStep);
        if (k==GLUT_KEY_RIGHT) gLampAngle = wrapDeg360(gLampAngle + kLampAngleStep);
    } else if (strcmp(activeLabel, "LampCutoff") == 0) {
        if (k==GLUT_KEY_LEFT)  gLampCutoff = clampv(gLampCutoff - kLampCutoffStep, kLampCutoffMin, kLampCutoffMax);
        if (k==GLUT_KEY_RIGHT) gLampCutoff = clampv(gLampCutoff + kLampCutoffStep, kLampCutoffMin, kLampCutoffMax);
    } else if (strcmp(activeLabel, "LampExpo") == 0) {
        if (k==GLUT_KEY_LEFT)  gLampExponent = clampv(gLampExponent - kLampExpStep, kLampExpMin, kLampExpMax);
        if (k==GLUT_KEY_RIGHT) gLampExponent = clampv(gLampExponent + kLampExpStep, kLampExpMin, kLampExpMax);
    } else if (strcmp(activeLabel, "LampPosZ") == 0) {
        if (k==GLUT_KEY_LEFT)  gLampZ = clampv(gLampZ - kLampPosStep, kLampZMin, kLampZMax);
        if (k==GLUT_KEY_RIGHT) gLampZ = clampv(gLampZ + kLampPosStep, kLampZMin, kLampZMax);
    } else if (strcmp(activeLabel, "ObjDiffScale") == 0) {
        if (k==GLUT_KEY_LEFT)  gMatDiffScale = clampv(gMatDiffScale - 0.05f, 0.5f, 2.0f);
        if (k==GLUT_KEY_RIGHT) gMatDiffScale = clampv(gMatDiffScale + 0.05f, 0.5f, 2.0f);
    } else if (strcmp(activeLabel, "ObjSpecScale") == 0) {
        if (k==GLUT_KEY_LEFT)  gMatSpecScale = clampv(gMatSpecScale - 0.05f, 0.0f, 2.0f);
        if (k==GLUT_KEY_RIGHT) gMatSpecScale = clampv(gMatSpecScale + 0.05f, 0.0f, 2.0f);
    } else if (strcmp(activeLabel, "ObjShinScale") == 0) {
        if (k==GLUT_KEY_LEFT)  gMatShininessScale = clampv(gMatShininessScale - 0.05f, 0.5f, 2.0f);
        if (k==GLUT_KEY_RIGHT) gMatShininessScale = clampv(gMatShininessScale + 0.05f, 0.5f, 2.0f);
    } else if (strcmp(activeLabel, "ShinCow") == 0) {
        if (k==GLUT_KEY_LEFT)  gShinCow = clampv(gShinCow - 1.0f, 1.0f, 128.0f);
        if (k==GLUT_KEY_RIGHT) gShinCow = clampv(gShinCow + 1.0f, 1.0f, 128.0f);
    } else if (strcmp(activeLabel, "ShinGrass") == 0) {
        if (k==GLUT_KEY_LEFT)  gShinGrass = clampv(gShinGrass - 1.0f, 1.0f, 128.0f);
        if (k==GLUT_KEY_RIGHT) gShinGrass = clampv(gShinGrass + 1.0f, 1.0f, 128.0f);
    } else if (strcmp(activeLabel, "ShinTree") == 0) {
        if (k==GLUT_KEY_LEFT)  gShinTree = clampv(gShinTree - 1.0f, 1.0f, 128.0f);
        if (k==GLUT_KEY_RIGHT) gShinTree = clampv(gShinTree + 1.0f, 1.0f, 128.0f);
    } else if (strcmp(activeLabel, "ShinFence") == 0) {
        if (k==GLUT_KEY_LEFT)  gShinFence = clampv(gShinFence - 1.0f, 1.0f, 128.0f);
        if (k==GLUT_KEY_RIGHT) gShinFence = clampv(gShinFence + 1.0f, 1.0f, 128.0f);
    } else if (strcmp(activeLabel, "ShinLamp") == 0) {
        if (k==GLUT_KEY_LEFT)  gShinLamp = clampv(gShinLamp - 1.0f, 1.0f, 128.0f);
        if (k==GLUT_KEY_RIGHT) gShinLamp = clampv(gShinLamp + 1.0f, 1.0f, 128.0f);
    } else if (strcmp(activeLabel, "DiffCow") == 0) {
        if (k==GLUT_KEY_LEFT)  gDiffCow = clampv(gDiffCow - 0.05f, 0.0f, 2.0f);
        if (k==GLUT_KEY_RIGHT) gDiffCow = clampv(gDiffCow + 0.05f, 0.0f, 2.0f);
    } else if (strcmp(activeLabel, "SpecCow") == 0) {
        if (k==GLUT_KEY_LEFT)  gSpecCow = clampv(gSpecCow - 0.05f, 0.0f, 2.0f);
        if (k==GLUT_KEY_RIGHT) gSpecCow = clampv(gSpecCow + 0.05f, 0.0f, 2.0f);
    } else if (strcmp(activeLabel, "DiffGrass") == 0) {
        if (k==GLUT_KEY_LEFT)  gDiffGrass = clampv(gDiffGrass - 0.05f, 0.0f, 2.0f);
        if (k==GLUT_KEY_RIGHT) gDiffGrass = clampv(gDiffGrass + 0.05f, 0.0f, 2.0f);
    } else if (strcmp(activeLabel, "SpecGrass") == 0) {
        if (k==GLUT_KEY_LEFT)  gSpecGrass = clampv(gSpecGrass - 0.05f, 0.0f, 2.0f);
        if (k==GLUT_KEY_RIGHT) gSpecGrass = clampv(gSpecGrass + 0.05f, 0.0f, 2.0f);
    } else if (strcmp(activeLabel, "DiffTree") == 0) {
        if (k==GLUT_KEY_LEFT)  gDiffTree = clampv(gDiffTree - 0.05f, 0.0f, 2.0f);
        if (k==GLUT_KEY_RIGHT) gDiffTree = clampv(gDiffTree + 0.05f, 0.0f, 2.0f);
    } else if (strcmp(activeLabel, "SpecTree") == 0) {
        if (k==GLUT_KEY_LEFT)  gSpecTree = clampv(gSpecTree - 0.05f, 0.0f, 2.0f);
        if (k==GLUT_KEY_RIGHT) gSpecTree = clampv(gSpecTree + 0.05f, 0.0f, 2.0f);
    } else if (strcmp(activeLabel, "DiffFence") == 0) {
        if (k==GLUT_KEY_LEFT)  gDiffFence = clampv(gDiffFence - 0.05f, 0.0f, 2.0f);
        if (k==GLUT_KEY_RIGHT) gDiffFence = clampv(gDiffFence + 0.05f, 0.0f, 2.0f);
    } else if (strcmp(activeLabel, "SpecFence") == 0) {
        if (k==GLUT_KEY_LEFT)  gSpecFence = clampv(gSpecFence - 0.05f, 0.0f, 2.0f);
        if (k==GLUT_KEY_RIGHT) gSpecFence = clampv(gSpecFence + 0.05f, 0.0f, 2.0f);
    } else if (strcmp(activeLabel, "DiffLamp") == 0) {
        if (k==GLUT_KEY_LEFT)  gDiffLamp = clampv(gDiffLamp - 0.05f, 0.0f, 2.0f);
        if (k==GLUT_KEY_RIGHT) gDiffLamp = clampv(gDiffLamp + 0.05f, 0.0f, 2.0f);
    } else if (strcmp(activeLabel, "SpecLamp") == 0) {
        if (k==GLUT_KEY_LEFT)  gSpecLamp = clampv(gSpecLamp - 0.05f, 0.0f, 2.0f);
        if (k==GLUT_KEY_RIGHT) gSpecLamp = clampv(gSpecLamp + 0.05f, 0.0f, 2.0f);
    }

    if (k == GLUT_KEY_F1) { gShowHelp = !gShowHelp; glutPostRedisplay(); }
}

void keyboardUp(unsigned char k, int, int){
    switch(k){
        case 'w': case 'W': gForward=false; break;
        case 's': case 'S': gBackward=false; break;
        case 'a': case 'A': gLeft=false; break;
        case 'd': case 'D': gRight=false; break;
        case 'q': case 'Q': gTurnL=false; break;
        case 'e': case 'E': gTurnR=false; break;
    }
}

// ========= main =========
int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_DEPTH | GLUT_RGBA);
    glutInitWindowSize(1280, 720);
    glutCreateWindow("Cartoon Cow Meadow");
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_COLOR_MATERIAL);
    glShadeModel(GL_SMOOTH);
    glEnable(GL_NORMALIZE);

    gPrevMS = glutGet(GLUT_ELAPSED_TIME);

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutIdleFunc(idle);
    glutKeyboardFunc(keyboard);
    glutKeyboardUpFunc(keyboardUp);
    glutSpecialFunc(special);
    glutMouseFunc(mouse);
    glutMotionFunc(motion);

    glutMainLoop();
    return 0;
}
