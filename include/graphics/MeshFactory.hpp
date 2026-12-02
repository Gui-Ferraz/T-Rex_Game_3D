#pragma once

#include "graphics/Mesh.hpp"

Mesh createCubeMesh();
Mesh createPlaneMesh(float width, float depth);
Mesh createSphereMesh(float radius, int segments, int rings);