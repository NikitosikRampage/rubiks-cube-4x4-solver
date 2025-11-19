#ifndef SOLVED_CENTER_H
#define SOLVED_CENTER_H
#include "rubik_types.h"
#include <stdbool.h>
#include "rotation_list.h"


bool is_center_solved(const RubiksCube_colour* rubiksCube_colour, CubeColor color, Face face);
bool find_center_on_face(const RubiksCube_colour* rubiksCube_colour, Face face, CubeColor color);
bool cheak_color_point(const RubiksCube_colour* rubiksCube_colour, const int* row, const int* col, Face face, CubeColor color);
bool generate_next_white_center_move(RotationList* rotation_list, RubiksCube_colour* rubiksCube_colour);
bool generate_next_Yellow_center_move(RotationList* rotation_list, RubiksCube_colour* rubiksCube_colour);
bool generate_next_BLUE_center_move(RotationList* rotation_list, RubiksCube_colour* rubiksCube_colour);
bool generate_next_GREEN_center_move(RotationList* rotation_list, RubiksCube_colour* rubiksCube_colour);
bool generate_next_ORANGE_center_move(RotationList* rotation_list, RubiksCube_colour* rubiksCube_colour);


#endif 
