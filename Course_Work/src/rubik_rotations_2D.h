#ifndef RUBIK_ROTATIONS_2D_H
#define RUBIK_ROTATIONS_2D_H
#include "rubik_types.h"
#include <string.h>
void rotate_face_clockwise(CubeColor face[4][4]);
void rotate_face_counter_clockwise(CubeColor face[4][4]);
void apply_rotate_R(RubiksCube_colour* cube);
void apply_rotate_Rb(RubiksCube_colour* cube);
void apply_rotate_R2(RubiksCube_colour* cube);
void apply_rotate_r(RubiksCube_colour* cube);
void apply_rotate_rb(RubiksCube_colour* cube);
void apply_rotate_r2(RubiksCube_colour* cube);
void apply_rotate_L(RubiksCube_colour* cube);
void apply_rotate_Lb(RubiksCube_colour* cube);
void apply_rotate_L2(RubiksCube_colour* cube);
void apply_rotate_l(RubiksCube_colour* cube);
void apply_rotate_lb(RubiksCube_colour* cube);
void apply_rotate_l2(RubiksCube_colour* cube);
void apply_rotate_U(RubiksCube_colour* cube);
void apply_rotate_Ub(RubiksCube_colour* cube);
void apply_rotate_U2(RubiksCube_colour* cube);
void apply_rotate_u(RubiksCube_colour* cube);
void apply_rotate_ub(RubiksCube_colour* cube);
void apply_rotate_u2(RubiksCube_colour* cube);
void apply_rotate_D(RubiksCube_colour* cube);
void apply_rotate_Db(RubiksCube_colour* cube);
void apply_rotate_D2(RubiksCube_colour* cube);
void apply_rotate_d(RubiksCube_colour* cube);
void apply_rotate_db(RubiksCube_colour* cube);
void apply_rotate_d2(RubiksCube_colour* cube);
void apply_rotate_F(RubiksCube_colour* cube);
void apply_rotate_Fb(RubiksCube_colour* cube);
void apply_rotate_F2(RubiksCube_colour* cube);
void apply_rotate_f(RubiksCube_colour* cube);
void apply_rotate_fb(RubiksCube_colour* cube);
void apply_rotate_f2(RubiksCube_colour* cube);
void apply_rotate_B(RubiksCube_colour* cube);
void apply_rotate_Bb(RubiksCube_colour* cube);
void apply_rotate_B2(RubiksCube_colour* cube);
void apply_rotate_b(RubiksCube_colour* cube);
void apply_rotate_bb(RubiksCube_colour* cube);
void apply_rotate_b2(RubiksCube_colour* cube);
void apply_rotation_by_name(RubiksCube_colour* cube, const char* rotation_name);
#endif