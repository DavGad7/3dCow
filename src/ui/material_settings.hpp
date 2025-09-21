// material_settings.hpp — shared externs for per-object shininess and material scales
#pragma once

// Global multipliers (kept for compatibility)
extern float gMatDiffScale;
extern float gMatSpecScale;
extern float gMatShininessScale;

// Per-object shininess (Ns)
extern float gShinCow;
extern float gShinGrass;
extern float gShinTree;
extern float gShinFence;
extern float gShinLamp;

// Per-object diffuse/specular multipliers (per-object reflectance controls)
extern float gDiffCow;
extern float gSpecCow;
extern float gDiffGrass;
extern float gSpecGrass;
extern float gDiffTree;
extern float gSpecTree;
extern float gDiffFence;
extern float gSpecFence;
extern float gDiffLamp;
extern float gSpecLamp;
