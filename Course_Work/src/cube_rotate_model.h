#ifndef CUBE_ROTATE_MODEL_H
#define CUBE_ROTATE_MODEL_H
#include "rubik_types.h"
#include <cglm/cglm.h>
#include <math.h>
#define CUBES_COUNT 64
void rotateZ(float angle, individual_cube_color* Cube, float* type);
void rotateY(float angle, individual_cube_color* Cube, float* type);
void rotateX(float angle, individual_cube_color* Cube, float* type);
#endif
