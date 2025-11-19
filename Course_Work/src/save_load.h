#ifndef  SAVE_LOAD_H
#define SAVE_LOAD_H
#define _CRT_SECURE_NO_WARNINGS
#include <stdlib.h>
#include "rubik_types.h"
#include <string.h>
#include "rotation_list.h"
#include <errno.h>
#define CUBES_COUNT 64
CubeColor vec3_to_cube_color(vec3 color);
void cube_color_to_vec3(CubeColor c, vec3 out);
void init_rubiks_cube_from_cube(RubiksCube_colour* rubiksCube_colour, individual_cube_color* cube);
void apply_rubiksCube_to_Cube(const RubiksCube_colour* rubiksCube_colour, individual_cube_color* Cube);
char* my_strdup(const char* s);
static void append_rotation(RotationList* list, const char* name);
void save_cube_state_to_file(const char* filename, RubiksCube_colour* rub, RotationList* rotation_list);
bool load_cube_state_from_file(const char* filename, RubiksCube_colour* rub, RotationList* rotation_list, int* stopped_index);
#endif 