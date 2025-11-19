#ifndef  SOLVED_EDGES_H
#define SOLVED_EDGES_H

#include "rubik_types.h"
#include <stdbool.h>
#include "rotation_list.h"
bool areEdgesSolved(const RubiksCube_colour* cube);
bool solved_edges_FR_FL(RotationList* rotation_list, RubiksCube_colour* rubiksCube_colour);
bool solved_edges_FU_FD(RotationList* rotation_list, RubiksCube_colour* rubiksCube_colour);
bool solved_edges_RB_BL(RotationList* rotation_list, RubiksCube_colour* rubiksCube_colour);
bool solved_edges_BU_BD(RotationList* rotation_list, RubiksCube_colour* rubiksCube_colour);
bool solved_edges_RB_FR(RotationList* rotation_list, RubiksCube_colour* rubiksCube_colour);
bool solved_edges_BL_FL(RotationList* rotation_list, RubiksCube_colour* rubiksCube_colour);
bool solved_edges_RU_RD(RotationList* rotation_list, RubiksCube_colour* rubiksCube_colour);
bool solved_edges_LU_LD(RotationList* rotation_list, RubiksCube_colour* rubiksCube_colour);
bool solved_edges_LU_RU(RotationList* rotation_list, RubiksCube_colour* rubiksCube_colour);
bool solved_edges_BU_FU(RotationList* rotation_list, RubiksCube_colour* rubiksCube_colour);
bool solved_edges_FD_BD(RotationList* rotation_list, RubiksCube_colour* rubiksCube_colour);
bool solved_edges_LD_RD(RotationList* rotation_list, RubiksCube_colour* rubiksCube_colour);
bool solved_edges_on_face(RubiksCube_colour* rubiksCube_colour, Face face);
bool operation_edges(RotationList* rotation_list, RubiksCube_colour* rubiksCube_colour);




#endif