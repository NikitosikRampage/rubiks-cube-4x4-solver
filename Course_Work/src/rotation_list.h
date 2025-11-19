#ifndef ROTATION_LIST_H
#define ROTATION_LIST_H
#include "rubik_types.h"
#include "rubik_rotations_2D.h"


void init_rotation_list(RotationList* list);
void add_rotation(RotationList* list, const char* rotation_name, RubiksCube_colour* cube);
void free_rotation_list(RotationList* list);

#endif 
