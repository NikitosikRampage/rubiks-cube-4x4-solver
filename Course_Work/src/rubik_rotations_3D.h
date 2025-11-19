#ifndef RUBIK_ROTATIONS_3D_H
#define RUBIK_ROTATIONS_3D_H
#define CUBES_COUNT 64
#include <stdbool.h>
#include <string.h>
#include "rubik_types.h"
void rotate_R(individual_cube_color* Cube, float* type_Angel, float* rotationAngle, bool* isRotatingX, float* type, float* targetAngle);
void rotate_Rb(individual_cube_color* Cube, float* type_Angel, float* rotationAngle, bool* isRotatingX, float* type, float* targetAngle);
void rotate_R2(individual_cube_color* Cube, float* type_Angel, float* rotationAngle, bool* isRotatingX, float* type, float* targetAngle);
void rotate_r(individual_cube_color* Cube, float* type_Angel, float* rotationAngle, bool* isRotatingX, float* type, float* targetAngle);
void rotate_rb(individual_cube_color* Cube, float* type_Angel, float* rotationAngle, bool* isRotatingX, float* type, float* targetAngle);
void rotate_r2(individual_cube_color* Cube, float* type_Angel, float* rotationAngle, bool* isRotatingX, float* type, float* targetAngle);
void rotate_Lb(individual_cube_color* Cube, float* type_Angel, float* rotationAngle, bool* isRotatingX, float* type, float* targetAngle);
void rotate_L(individual_cube_color* Cube, float* type_Angel, float* rotationAngle, bool* isRotatingX, float* type, float* targetAngle);
void rotate_L2(individual_cube_color* Cube, float* type_Angel, float* rotationAngle, bool* isRotatingX, float* type, float* targetAngle);
void rotate_lb(individual_cube_color* Cube, float* type_Angel, float* rotationAngle, bool* isRotatingX, float* type, float* targetAngle);
void rotate_l(individual_cube_color* Cube, float* type_Angel, float* rotationAngle, bool* isRotatingX, float* type, float* targetAngle);
void rotate_l2(individual_cube_color* Cube, float* type_Angel, float* rotationAngle, bool* isRotatingX, float* type, float* targetAngle);
void rotate_U(individual_cube_color* Cube, float* type_Angel, float* rotationAngle, bool* isRotatingY, float* type, float* targetAngle);
void rotate_Ub(individual_cube_color* Cube, float* type_Angel, float* rotationAngle, bool* isRotatingY, float* type, float* targetAngle);
void rotate_U2(individual_cube_color* Cube, float* type_Angel, float* rotationAngle, bool* isRotatingY, float* type, float* targetAngle);
void rotate_u(individual_cube_color* Cube, float* type_Angel, float* rotationAngle, bool* isRotatingY, float* type, float* targetAngle);
void rotate_ub(individual_cube_color* Cube, float* type_Angel, float* rotationAngle, bool* isRotatingY, float* type, float* targetAngle);
void rotate_u2(individual_cube_color* Cube, float* type_Angel, float* rotationAngle, bool* isRotatingY, float* type, float* targetAngle);
void rotate_Db(individual_cube_color* Cube, float* type_Angel, float* rotationAngle, bool* isRotatingY, float* type, float* targetAngle);
void rotate_D(individual_cube_color* Cube, float* type_Angel, float* rotationAngle, bool* isRotatingY, float* type, float* targetAngle);
void rotate_D2(individual_cube_color* Cube, float* type_Angel, float* rotationAngle, bool* isRotatingY, float* type, float* targetAngle);
void rotate_db(individual_cube_color* Cube, float* type_Angel, float* rotationAngle, bool* isRotatingY, float* type, float* targetAngle);
void rotate_d(individual_cube_color* Cube, float* type_Angel, float* rotationAngle, bool* isRotatingY, float* type, float* targetAngle);
void rotate_d2(individual_cube_color* Cube, float* type_Angel, float* rotationAngle, bool* isRotatingY, float* type, float* targetAngle);
void rotate_F(individual_cube_color* Cube, float* type_Angel, float* rotationAngle, bool* isRotatingZ, float* type, float* targetAngle);
void rotate_Fb(individual_cube_color* Cube, float* type_Angel, float* rotationAngle, bool* isRotatingZ, float* type, float* targetAngle);
void rotate_F2(individual_cube_color* Cube, float* type_Angel, float* rotationAngle, bool* isRotatingZ, float* type, float* targetAngle);
void rotate_f(individual_cube_color* Cube, float* type_Angel, float* rotationAngle, bool* isRotatingZ, float* type, float* targetAngle);
void rotate_fb(individual_cube_color* Cube, float* type_Angel, float* rotationAngle, bool* isRotatingZ, float* type, float* targetAngle);
void rotate_f2(individual_cube_color* Cube, float* type_Angel, float* rotationAngle, bool* isRotatingZ, float* type, float* targetAngle);
void rotate_Bb(individual_cube_color* Cube, float* type_Angel, float* rotationAngle, bool* isRotatingZ, float* type, float* targetAngle);
void rotate_B(individual_cube_color* Cube, float* type_Angel, float* rotationAngle, bool* isRotatingZ, float* type, float* targetAngle);
void rotate_B2(individual_cube_color* Cube, float* type_Angel, float* rotationAngle, bool* isRotatingZ, float* type, float* targetAngle);
void rotate_bb(individual_cube_color* Cube, float* type_Angel, float* rotationAngle, bool* isRotatingZ, float* type, float* targetAngle);
void rotate_b(individual_cube_color* Cube, float* type_Angel, float* rotationAngle, bool* isRotatingZ, float* type, float* targetAngle);
void rotate_b2(individual_cube_color* Cube, float* type_Angel, float* rotationAngle, bool* isRotatingZ, float* type, float* targetAngle);
void updateCubeColorsAfterRotation(int axis, individual_cube_color* Cube, float* type_Angel, float* type, float* targetAngle);
void execute_rotation_by_name(individual_cube_color* Cube, RubiksCube_colour* rubiksCube_colour,
    float* type_Angel, float* rotationAngle, bool* isRotatingX, bool* isRotatingY, bool* isRotatingZ,
    float* type, float* targetAngle, const char* rotation_name);
#endif