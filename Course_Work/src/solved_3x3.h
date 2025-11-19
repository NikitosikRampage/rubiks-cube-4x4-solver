#ifndef  SOLVED_3x3_H
#define SOLVED_3x3_H

#include "rubik_types.h"
#include <stdbool.h>
#include "rotation_list.h"

bool is_white_cross_formed(const RubiksCube_colour* cube);
bool find_edge_color(const RubiksCube_colour* cube, Face face, CubeColor color, int* i, int* j);
bool solved_white_cross(RotationList* rotation_list, RubiksCube_colour* rubiksCube_colour);
angel_Cube_type search__angle(RubiksCube_colour* rubiksCube_colour, CubeColor const_color, CubeColor color1, CubeColor color2);
void DOWN_inPos(RotationList* rotation_list, RubiksCube_colour* rubiksCube_colour, angel_Cube_type* target, TargetCorner* target_corners, int k);
void UPon_DOWN(RotationList* rotation_list, RubiksCube_colour* rubiksCube_colour, angel_Cube_type* target, TargetCorner* target_corners, int k);
void solved_angel_in_pos(RotationList* rotation_list, RubiksCube_colour* rubiksCube_colour, angel_Cube_type target);
bool is_corner_correctly_oriented(angel_Cube_type target, RubiksCube_colour* rubiksCube_colour);
void solved_UP(RotationList* rotation_list, RubiksCube_colour* rubiksCube_colour);
double_color check_edge_colors(RubiksCube_colour* rubiksCube_colour, edges_Cube_type edge);
bool solved_edges_from_LD(RotationList* rotation_list, RubiksCube_colour* rubiksCube_colour);
bool solved_edges_from_RD(RotationList* rotation_list, RubiksCube_colour* rubiksCube_colour);
bool solved_edges_from_FD(RotationList* rotation_list, RubiksCube_colour* rubiksCube_colour);
bool solved_edges_from_BD(RotationList* rotation_list, RubiksCube_colour* rubiksCube_colour);
bool cheak_middle_layer(RubiksCube_colour* rubiksCube_colour);
bool cheak_down_onYELLOW(RubiksCube_colour* rubiksCube_colour);
void middle_mov_DOWN(RotationList* rotation_list, RubiksCube_colour* rubiksCube_colour);
bool solved_middle_layer(RotationList* rotation_list, RubiksCube_colour* rubiksCube_colour);
int counter_Yellow_edges_on_Down(RubiksCube_colour* rubiksCube_colour);
bool solved_if_minus(RotationList* rotation_list, RubiksCube_colour* rubiksCube_colour, int type_point);
void solved_if_tick(RotationList* rotation_list, RubiksCube_colour* rubiksCube_colour);
void parity_solution_cross_onDOWN(RotationList* rotation_list, RubiksCube_colour* rubiksCube_colour, int count_Yellow_enges);
bool solved_Yellow_cross(RotationList* rotation_list, RubiksCube_colour* rubiksCube_colour);
int counter_correct_edges_on_Down(RubiksCube_colour* rubiksCube_colour);
void parity_solution(RotationList* rotation_list, RubiksCube_colour* rubiksCube_colour);
void parity_edges_onDOWN(RotationList* rotation_list, RubiksCube_colour* rubiksCube_colour);
void solution_edges_onDOWN(RotationList* rotation_list, RubiksCube_colour* rubiksCube_colour);
bool solved_correct_edges_on_Down(RotationList* rotation_list, RubiksCube_colour* rubiksCube_colour);
bool cheak_YEllow_angle(RubiksCube_colour* rubiksCube_colour);
bool solved_YEllow_angle(RotationList* rotation_list, RubiksCube_colour* rubiksCube_colour);
int cheak_soved_position_angle_onDOWN(RubiksCube_colour* rubiksCube_colour);
bool if_no_angle(RotationList* rotation_list, RubiksCube_colour* rubiksCube_colour);
void sollution_position_angle_onDOWN(RotationList* rotation_list, RubiksCube_colour* rubiksCube_colour, int flag_control_angles);
void sollution_PLL_parity(RotationList* rotation_list, RubiksCube_colour* rubiksCube_colour);
bool soved_position_angle_onDOWN(RotationList* rotation_list, RubiksCube_colour* rubiksCube_colour);


#endif 