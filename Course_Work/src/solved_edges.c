#include "solved_edges.h"

bool areEdgesSolved(const RubiksCube_colour* cube) 
{
    if (cube->faces[UP][0][1] != cube->faces[UP][0][2] ||
        cube->faces[UP][1][0] != cube->faces[UP][2][0] || 
        cube->faces[UP][1][3] != cube->faces[UP][2][3] || 
        cube->faces[UP][3][1] != cube->faces[UP][3][2]) {  
        return false;
    }

    if (cube->faces[DOWN][0][1] != cube->faces[DOWN][0][2] ||  
        cube->faces[DOWN][1][0] != cube->faces[DOWN][2][0] ||
        cube->faces[DOWN][1][3] != cube->faces[DOWN][2][3] ||
        cube->faces[DOWN][3][1] != cube->faces[DOWN][3][2]) {
        return false;
    }

    if (cube->faces[FRONT][0][1] != cube->faces[FRONT][0][2] ||  
        cube->faces[FRONT][1][0] != cube->faces[FRONT][2][0] ||  
        cube->faces[FRONT][1][3] != cube->faces[FRONT][2][3] ||  
        cube->faces[FRONT][3][1] != cube->faces[FRONT][3][2] ||  

        cube->faces[BACK][0][1] != cube->faces[BACK][0][2] ||    
        cube->faces[BACK][1][0] != cube->faces[BACK][2][0] ||   
        cube->faces[BACK][1][3] != cube->faces[BACK][2][3] || 
        cube->faces[BACK][3][1] != cube->faces[BACK][3][2] || 

        cube->faces[LEFT][0][1] != cube->faces[LEFT][0][2] ||  
        cube->faces[LEFT][1][0] != cube->faces[LEFT][2][0] || 
        cube->faces[LEFT][1][3] != cube->faces[LEFT][2][3] ||
        cube->faces[LEFT][3][1] != cube->faces[LEFT][3][2] ||

        cube->faces[RIGHT][0][1] != cube->faces[RIGHT][0][2] || 
        cube->faces[RIGHT][1][0] != cube->faces[RIGHT][2][0] ||
        cube->faces[RIGHT][1][3] != cube->faces[RIGHT][2][3] || 
        cube->faces[RIGHT][3][1] != cube->faces[RIGHT][3][2]) 
    { 
        return false;
    }
    return true;
}

bool solved_edges_FR_FL(RotationList* rotation_list, RubiksCube_colour* rubiksCube_colour) {

    if ((rubiksCube_colour->faces[FRONT][1][0] == rubiksCube_colour->faces[FRONT][1][3]
        && rubiksCube_colour->faces[LEFT][1][3] == rubiksCube_colour->faces[RIGHT][1][0]) ||
        (rubiksCube_colour->faces[FRONT][2][0] == rubiksCube_colour->faces[FRONT][2][3]
            && rubiksCube_colour->faces[LEFT][2][3] == rubiksCube_colour->faces[RIGHT][2][0])
        ) {
        add_rotation(rotation_list, "D", rubiksCube_colour); 
        add_rotation(rotation_list, "d", rubiksCube_colour);
        add_rotation(rotation_list, "R", rubiksCube_colour);
        add_rotation(rotation_list, "F'", rubiksCube_colour);
        add_rotation(rotation_list, "U", rubiksCube_colour);
        add_rotation(rotation_list, "R'", rubiksCube_colour);
        add_rotation(rotation_list, "F", rubiksCube_colour);
        add_rotation(rotation_list, "D'", rubiksCube_colour);
        add_rotation(rotation_list, "d'", rubiksCube_colour);
        return true;
    }
    else if ((rubiksCube_colour->faces[FRONT][1][0] == rubiksCube_colour->faces[RIGHT][2][0] && rubiksCube_colour->faces[FRONT][2][3] == rubiksCube_colour->faces[LEFT][1][3])
        || (rubiksCube_colour->faces[FRONT][2][0] == rubiksCube_colour->faces[RIGHT][1][0] && rubiksCube_colour->faces[FRONT][1][3] == rubiksCube_colour->faces[LEFT][2][3])) {
        add_rotation(rotation_list, "R", rubiksCube_colour); 
        add_rotation(rotation_list, "F'", rubiksCube_colour);
        add_rotation(rotation_list, "U", rubiksCube_colour);
        add_rotation(rotation_list, "F", rubiksCube_colour);

        add_rotation(rotation_list, "D", rubiksCube_colour);
        add_rotation(rotation_list, "d", rubiksCube_colour);
        add_rotation(rotation_list, "R", rubiksCube_colour);
        add_rotation(rotation_list, "F'", rubiksCube_colour);
        add_rotation(rotation_list, "U", rubiksCube_colour);
        add_rotation(rotation_list, "R'", rubiksCube_colour);
        add_rotation(rotation_list, "F", rubiksCube_colour);
        add_rotation(rotation_list, "D'", rubiksCube_colour);
        add_rotation(rotation_list, "d'", rubiksCube_colour);

        return true;
    }
    else {
        return false;
    }
}

bool solved_edges_FU_FD(RotationList* rotation_list, RubiksCube_colour* rubiksCube_colour) {

    if ((rubiksCube_colour->faces[FRONT][0][1] == rubiksCube_colour->faces[FRONT][3][1]
        && rubiksCube_colour->faces[DOWN][0][1] == rubiksCube_colour->faces[UP][3][1]) ||
        (rubiksCube_colour->faces[FRONT][0][2] == rubiksCube_colour->faces[FRONT][3][2]
            && rubiksCube_colour->faces[DOWN][0][2] == rubiksCube_colour->faces[UP][3][2])
        ) {
        add_rotation(rotation_list, "R", rubiksCube_colour);
        add_rotation(rotation_list, "r", rubiksCube_colour);
        add_rotation(rotation_list, "U", rubiksCube_colour);
        add_rotation(rotation_list, "F'", rubiksCube_colour);
        add_rotation(rotation_list, "L", rubiksCube_colour);
        add_rotation(rotation_list, "U'", rubiksCube_colour);
        add_rotation(rotation_list, "F", rubiksCube_colour);
        add_rotation(rotation_list, "R'", rubiksCube_colour);
        add_rotation(rotation_list, "r'", rubiksCube_colour);
        return true;
    }
    else if ((rubiksCube_colour->faces[FRONT][0][1] == rubiksCube_colour->faces[DOWN][0][2] && rubiksCube_colour->faces[FRONT][3][2] == rubiksCube_colour->faces[UP][3][1])
        || (rubiksCube_colour->faces[FRONT][0][2] == rubiksCube_colour->faces[DOWN][0][1] && rubiksCube_colour->faces[FRONT][3][1] == rubiksCube_colour->faces[UP][3][2])) {
        add_rotation(rotation_list, "D", rubiksCube_colour);
        add_rotation(rotation_list, "F'", rubiksCube_colour);
        add_rotation(rotation_list, "R", rubiksCube_colour);
        add_rotation(rotation_list, "F", rubiksCube_colour);

        add_rotation(rotation_list, "R", rubiksCube_colour);
        add_rotation(rotation_list, "r", rubiksCube_colour);
        add_rotation(rotation_list, "U", rubiksCube_colour);
        add_rotation(rotation_list, "F'", rubiksCube_colour);
        add_rotation(rotation_list, "L", rubiksCube_colour);
        add_rotation(rotation_list, "U'", rubiksCube_colour);
        add_rotation(rotation_list, "F", rubiksCube_colour);
        add_rotation(rotation_list, "R'", rubiksCube_colour);
        add_rotation(rotation_list, "r'", rubiksCube_colour);
        return true;
    }
    else {
        return false;
    }
}

bool solved_edges_RB_BL(RotationList* rotation_list, RubiksCube_colour* rubiksCube_colour) {

    if ((rubiksCube_colour->faces[RIGHT][1][3] == rubiksCube_colour->faces[LEFT][1][0] 
        && rubiksCube_colour->faces[BACK][1][0] == rubiksCube_colour->faces[BACK][1][3]) ||
        (rubiksCube_colour->faces[RIGHT][2][3] == rubiksCube_colour->faces[LEFT][2][0]
            && rubiksCube_colour->faces[BACK][2][0] == rubiksCube_colour->faces[BACK][2][3])
        ) {
        add_rotation(rotation_list, "D", rubiksCube_colour);
        add_rotation(rotation_list, "d", rubiksCube_colour);
        add_rotation(rotation_list, "L", rubiksCube_colour);
        add_rotation(rotation_list, "B'", rubiksCube_colour);
        add_rotation(rotation_list, "U", rubiksCube_colour);
        add_rotation(rotation_list, "L'", rubiksCube_colour);
        add_rotation(rotation_list, "B", rubiksCube_colour);
        add_rotation(rotation_list, "D'", rubiksCube_colour);
        add_rotation(rotation_list, "d'", rubiksCube_colour);

        return true;
    }
    else if ((rubiksCube_colour->faces[BACK][2][3] == rubiksCube_colour->faces[RIGHT][1][3] && rubiksCube_colour->faces[LEFT][2][0] == rubiksCube_colour->faces[BACK][1][0])
        || (rubiksCube_colour->faces[BACK][1][3] == rubiksCube_colour->faces[RIGHT][2][3] && rubiksCube_colour->faces[LEFT][1][0] == rubiksCube_colour->faces[BACK][2][0])) {
        add_rotation(rotation_list, "L", rubiksCube_colour);
        add_rotation(rotation_list, "B'", rubiksCube_colour);
        add_rotation(rotation_list, "U", rubiksCube_colour);
        add_rotation(rotation_list, "B", rubiksCube_colour);
        add_rotation(rotation_list, "D", rubiksCube_colour);
        add_rotation(rotation_list, "d", rubiksCube_colour);
        add_rotation(rotation_list, "L", rubiksCube_colour);
        add_rotation(rotation_list, "B'", rubiksCube_colour);
        add_rotation(rotation_list, "U", rubiksCube_colour);
        add_rotation(rotation_list, "L'", rubiksCube_colour);
        add_rotation(rotation_list, "B", rubiksCube_colour);
        add_rotation(rotation_list, "D'", rubiksCube_colour);
        add_rotation(rotation_list, "d'", rubiksCube_colour);
        return true;
    }
    else {
        return false;
    }
}

bool solved_edges_BU_BD(RotationList* rotation_list, RubiksCube_colour* rubiksCube_colour) {

    if ((rubiksCube_colour->faces[UP][0][1] == rubiksCube_colour->faces[DOWN][3][1] &&
        rubiksCube_colour->faces[BACK][3][2] == rubiksCube_colour->faces[BACK][0][2]) ||
        (rubiksCube_colour->faces[UP][0][2] == rubiksCube_colour->faces[DOWN][3][2] &&
            rubiksCube_colour->faces[BACK][0][1] == rubiksCube_colour->faces[BACK][3][1])) {
        add_rotation(rotation_list, "R", rubiksCube_colour);
        add_rotation(rotation_list, "r", rubiksCube_colour);
        add_rotation(rotation_list, "D", rubiksCube_colour);
        add_rotation(rotation_list, "B'", rubiksCube_colour);
        add_rotation(rotation_list, "L", rubiksCube_colour);
        add_rotation(rotation_list, "D'", rubiksCube_colour);
        add_rotation(rotation_list, "B", rubiksCube_colour);
        add_rotation(rotation_list, "R'", rubiksCube_colour);
        add_rotation(rotation_list, "r'", rubiksCube_colour);

        return true;
    }
    else if ((rubiksCube_colour->faces[UP][0][1] == rubiksCube_colour->faces[BACK][3][1] &&
        rubiksCube_colour->faces[DOWN][3][2] == rubiksCube_colour->faces[BACK][0][2]) ||
        (rubiksCube_colour->faces[UP][0][2] == rubiksCube_colour->faces[BACK][3][2] &&
            rubiksCube_colour->faces[BACK][0][1] == rubiksCube_colour->faces[DOWN][3][1])) {
        add_rotation(rotation_list, "D", rubiksCube_colour);
        add_rotation(rotation_list, "B'", rubiksCube_colour);
        add_rotation(rotation_list, "L", rubiksCube_colour);
        add_rotation(rotation_list, "B", rubiksCube_colour);
        add_rotation(rotation_list, "R", rubiksCube_colour);
        add_rotation(rotation_list, "r", rubiksCube_colour);
        add_rotation(rotation_list, "D", rubiksCube_colour);
        add_rotation(rotation_list, "B'", rubiksCube_colour);
        add_rotation(rotation_list, "L", rubiksCube_colour);
        add_rotation(rotation_list, "D'", rubiksCube_colour);
        add_rotation(rotation_list, "B", rubiksCube_colour);
        add_rotation(rotation_list, "R'", rubiksCube_colour);
        add_rotation(rotation_list, "r'", rubiksCube_colour);

        return true;
    }
    else {
        return false;
    }
}

bool solved_edges_RB_FR(RotationList* rotation_list, RubiksCube_colour* rubiksCube_colour) {

    if ((rubiksCube_colour->faces[RIGHT][1][0] == rubiksCube_colour->faces[RIGHT][1][3]
        && rubiksCube_colour->faces[BACK][1][0] == rubiksCube_colour->faces[FRONT][1][3]) ||
        (rubiksCube_colour->faces[RIGHT][2][0] == rubiksCube_colour->faces[RIGHT][2][3]
            && rubiksCube_colour->faces[BACK][2][0] == rubiksCube_colour->faces[FRONT][2][3])
        ) {
        add_rotation(rotation_list, "D", rubiksCube_colour);
        add_rotation(rotation_list, "d", rubiksCube_colour);
        add_rotation(rotation_list, "B", rubiksCube_colour);
        add_rotation(rotation_list, "R'", rubiksCube_colour);
        add_rotation(rotation_list, "U", rubiksCube_colour);
        add_rotation(rotation_list, "B'", rubiksCube_colour);
        add_rotation(rotation_list, "R", rubiksCube_colour);
        add_rotation(rotation_list, "D'", rubiksCube_colour);
        add_rotation(rotation_list, "d'", rubiksCube_colour);

        return true;
    }
    else if ((rubiksCube_colour->faces[FRONT][1][3] == rubiksCube_colour->faces[RIGHT][2][3] && rubiksCube_colour->faces[RIGHT][1][0] == rubiksCube_colour->faces[BACK][2][0])
        || (rubiksCube_colour->faces[FRONT][2][3] == rubiksCube_colour->faces[RIGHT][1][3] && rubiksCube_colour->faces[RIGHT][2][0] == rubiksCube_colour->faces[BACK][0][1])) {
        add_rotation(rotation_list, "B", rubiksCube_colour);
        add_rotation(rotation_list, "R'", rubiksCube_colour);
        add_rotation(rotation_list, "U", rubiksCube_colour);
        add_rotation(rotation_list, "R", rubiksCube_colour);

        add_rotation(rotation_list, "D", rubiksCube_colour);
        add_rotation(rotation_list, "d", rubiksCube_colour);
        add_rotation(rotation_list, "B", rubiksCube_colour);
        add_rotation(rotation_list, "R'", rubiksCube_colour);
        add_rotation(rotation_list, "U", rubiksCube_colour);
        add_rotation(rotation_list, "B'", rubiksCube_colour);
        add_rotation(rotation_list, "R", rubiksCube_colour);
        add_rotation(rotation_list, "D'", rubiksCube_colour);
        add_rotation(rotation_list, "d'", rubiksCube_colour);

        return true;
    }
    else {
        return false;
    }
}


bool solved_edges_BL_FL(RotationList* rotation_list, RubiksCube_colour* rubiksCube_colour) {

    if ((rubiksCube_colour->faces[LEFT][1][0] == rubiksCube_colour->faces[LEFT][1][3]
        && rubiksCube_colour->faces[BACK][1][3] == rubiksCube_colour->faces[FRONT][1][0]) ||
        (rubiksCube_colour->faces[LEFT][2][0] == rubiksCube_colour->faces[LEFT][2][3]
            && rubiksCube_colour->faces[BACK][2][3] == rubiksCube_colour->faces[FRONT][2][0])
        ) {
        add_rotation(rotation_list, "D", rubiksCube_colour);
        add_rotation(rotation_list, "d", rubiksCube_colour);
        add_rotation(rotation_list, "F", rubiksCube_colour);
        add_rotation(rotation_list, "L'", rubiksCube_colour);
        add_rotation(rotation_list, "U", rubiksCube_colour);
        add_rotation(rotation_list, "F'", rubiksCube_colour);
        add_rotation(rotation_list, "L", rubiksCube_colour);
        add_rotation(rotation_list, "D'", rubiksCube_colour);
        add_rotation(rotation_list, "d'", rubiksCube_colour);
        return true;
    }
    else if ((rubiksCube_colour->faces[FRONT][2][0] == rubiksCube_colour->faces[LEFT][1][0] && rubiksCube_colour->faces[LEFT][1][3] == rubiksCube_colour->faces[BACK][1][3])
        || (rubiksCube_colour->faces[FRONT][1][0] == rubiksCube_colour->faces[LEFT][2][0] && rubiksCube_colour->faces[LEFT][1][3] == rubiksCube_colour->faces[BACK][2][3])) {
        add_rotation(rotation_list, "F", rubiksCube_colour);
        add_rotation(rotation_list, "L'", rubiksCube_colour);
        add_rotation(rotation_list, "U", rubiksCube_colour);
        add_rotation(rotation_list, "L", rubiksCube_colour);

        add_rotation(rotation_list, "D", rubiksCube_colour);
        add_rotation(rotation_list, "d", rubiksCube_colour);
        add_rotation(rotation_list, "F", rubiksCube_colour);
        add_rotation(rotation_list, "L'", rubiksCube_colour);
        add_rotation(rotation_list, "U", rubiksCube_colour);
        add_rotation(rotation_list, "F'", rubiksCube_colour);
        add_rotation(rotation_list, "L", rubiksCube_colour);
        add_rotation(rotation_list, "D'", rubiksCube_colour);
        add_rotation(rotation_list, "d'", rubiksCube_colour);
        return true;
    }
    else {
        return false;
    }
}

bool solved_edges_RU_RD(RotationList* rotation_list, RubiksCube_colour* rubiksCube_colour) {

    if ((rubiksCube_colour->faces[UP][1][3] == rubiksCube_colour->faces[DOWN][2][3]
        && rubiksCube_colour->faces[RIGHT][0][2] == rubiksCube_colour->faces[RIGHT][3][2]) ||
        (rubiksCube_colour->faces[UP][2][3] == rubiksCube_colour->faces[DOWN][1][3]
            && rubiksCube_colour->faces[RIGHT][0][1] == rubiksCube_colour->faces[RIGHT][3][1])
        ) {
        add_rotation(rotation_list, "B", rubiksCube_colour);
        add_rotation(rotation_list, "b", rubiksCube_colour);
        add_rotation(rotation_list, "U", rubiksCube_colour);
        add_rotation(rotation_list, "R'", rubiksCube_colour);
        add_rotation(rotation_list, "F", rubiksCube_colour);
        add_rotation(rotation_list, "U'", rubiksCube_colour);
        add_rotation(rotation_list, "R", rubiksCube_colour);
        add_rotation(rotation_list, "B'", rubiksCube_colour);
        add_rotation(rotation_list, "b'", rubiksCube_colour);
        return true;
    }
    else if ((rubiksCube_colour->faces[UP][1][3] == rubiksCube_colour->faces[RIGHT][3][1] && rubiksCube_colour->faces[RIGHT][0][2] == rubiksCube_colour->faces[DOWN][1][3])
        || (rubiksCube_colour->faces[UP][2][3] == rubiksCube_colour->faces[RIGHT][3][2] && rubiksCube_colour->faces[RIGHT][0][1] == rubiksCube_colour->faces[DOWN][2][3])) {
        add_rotation(rotation_list, "D", rubiksCube_colour);
        add_rotation(rotation_list, "R'", rubiksCube_colour);
        add_rotation(rotation_list, "B", rubiksCube_colour);
        add_rotation(rotation_list, "R", rubiksCube_colour);

        add_rotation(rotation_list, "B", rubiksCube_colour);
        add_rotation(rotation_list, "b", rubiksCube_colour);
        add_rotation(rotation_list, "U", rubiksCube_colour);
        add_rotation(rotation_list, "R'", rubiksCube_colour);
        add_rotation(rotation_list, "F", rubiksCube_colour);
        add_rotation(rotation_list, "U'", rubiksCube_colour);
        add_rotation(rotation_list, "R", rubiksCube_colour);
        add_rotation(rotation_list, "B'", rubiksCube_colour);
        add_rotation(rotation_list, "b'", rubiksCube_colour);
        return true;
    }
    else {
        return false;
    }
}

bool solved_edges_LU_LD(RotationList* rotation_list, RubiksCube_colour* rubiksCube_colour) {

    if ((rubiksCube_colour->faces[UP][1][0] == rubiksCube_colour->faces[DOWN][2][0]
        && rubiksCube_colour->faces[LEFT][0][1] == rubiksCube_colour->faces[LEFT][3][1]) ||
        (rubiksCube_colour->faces[UP][2][0] == rubiksCube_colour->faces[DOWN][1][0]
            && rubiksCube_colour->faces[LEFT][3][2] == rubiksCube_colour->faces[LEFT][0][2])
        ) {
        add_rotation(rotation_list, "B", rubiksCube_colour);
        add_rotation(rotation_list, "b", rubiksCube_colour);
        add_rotation(rotation_list, "D", rubiksCube_colour);
        add_rotation(rotation_list, "L'", rubiksCube_colour);
        add_rotation(rotation_list, "F", rubiksCube_colour);
        add_rotation(rotation_list, "D'", rubiksCube_colour);
        add_rotation(rotation_list, "L", rubiksCube_colour);
        add_rotation(rotation_list, "B'", rubiksCube_colour);
        add_rotation(rotation_list, "b'", rubiksCube_colour);
        return true;
    }
    else if ((rubiksCube_colour->faces[UP][1][0] == rubiksCube_colour->faces[LEFT][3][2] && rubiksCube_colour->faces[LEFT][1][0] == rubiksCube_colour->faces[DOWN][1][0])
        || (rubiksCube_colour->faces[UP][2][0] == rubiksCube_colour->faces[LEFT][3][1] && rubiksCube_colour->faces[LEFT][0][2] == rubiksCube_colour->faces[DOWN][2][0])) {
        add_rotation(rotation_list, "D", rubiksCube_colour);
        add_rotation(rotation_list, "L'", rubiksCube_colour);
        add_rotation(rotation_list, "F", rubiksCube_colour);
        add_rotation(rotation_list, "L", rubiksCube_colour);

        add_rotation(rotation_list, "B", rubiksCube_colour);
        add_rotation(rotation_list, "b", rubiksCube_colour);
        add_rotation(rotation_list, "D", rubiksCube_colour);
        add_rotation(rotation_list, "L'", rubiksCube_colour);
        add_rotation(rotation_list, "F", rubiksCube_colour);
        add_rotation(rotation_list, "D'", rubiksCube_colour);
        add_rotation(rotation_list, "L", rubiksCube_colour);
        add_rotation(rotation_list, "B'", rubiksCube_colour);
        add_rotation(rotation_list, "b'", rubiksCube_colour);
        return true;
    }
    else {
        return false;
    }
}
bool solved_edges_LU_RU(RotationList* rotation_list, RubiksCube_colour* rubiksCube_colour) {

    if ((rubiksCube_colour->faces[UP][1][0] == rubiksCube_colour->faces[UP][1][3]
        && rubiksCube_colour->faces[LEFT][0][1] == rubiksCube_colour->faces[RIGHT][0][2]) ||
        (rubiksCube_colour->faces[UP][2][0] == rubiksCube_colour->faces[UP][2][3]
            && rubiksCube_colour->faces[LEFT][0][2] == rubiksCube_colour->faces[RIGHT][0][1])
        ) {
        add_rotation(rotation_list, "F", rubiksCube_colour);
        add_rotation(rotation_list, "f", rubiksCube_colour);
        add_rotation(rotation_list, "R", rubiksCube_colour);
        add_rotation(rotation_list, "U'", rubiksCube_colour);
        add_rotation(rotation_list, "B", rubiksCube_colour);
        add_rotation(rotation_list, "R'", rubiksCube_colour);
        add_rotation(rotation_list, "U", rubiksCube_colour);
        add_rotation(rotation_list, "F'", rubiksCube_colour);
        add_rotation(rotation_list, "f'", rubiksCube_colour);
        return true;
    }
    else if ((rubiksCube_colour->faces[UP][1][0] == rubiksCube_colour->faces[RIGHT][0][1] && rubiksCube_colour->faces[LEFT][0][1] == rubiksCube_colour->faces[UP][2][3])
        || (rubiksCube_colour->faces[UP][2][0] == rubiksCube_colour->faces[RIGHT][0][2] && rubiksCube_colour->faces[LEFT][0][2] == rubiksCube_colour->faces[UP][1][3])) {
        add_rotation(rotation_list, "R", rubiksCube_colour); 
        add_rotation(rotation_list, "U'", rubiksCube_colour);
        add_rotation(rotation_list, "B", rubiksCube_colour);
        add_rotation(rotation_list, "U", rubiksCube_colour);

        add_rotation(rotation_list, "F", rubiksCube_colour);
        add_rotation(rotation_list, "f", rubiksCube_colour);
        add_rotation(rotation_list, "R", rubiksCube_colour);
        add_rotation(rotation_list, "U'", rubiksCube_colour);
        add_rotation(rotation_list, "B", rubiksCube_colour);
        add_rotation(rotation_list, "R'", rubiksCube_colour);
        add_rotation(rotation_list, "U", rubiksCube_colour);
        add_rotation(rotation_list, "F'", rubiksCube_colour);
        add_rotation(rotation_list, "f'", rubiksCube_colour);
        return true;
    }
    else {
        return false;
    }
}

bool solved_edges_BU_FU(RotationList* rotation_list, RubiksCube_colour* rubiksCube_colour) {

    if ((rubiksCube_colour->faces[UP][0][1] == rubiksCube_colour->faces[UP][3][1]
        && rubiksCube_colour->faces[FRONT][0][1] == rubiksCube_colour->faces[BACK][0][2]) ||
        (rubiksCube_colour->faces[UP][0][2] == rubiksCube_colour->faces[UP][3][2]
            && rubiksCube_colour->faces[FRONT][0][2] == rubiksCube_colour->faces[BACK][0][1])
        ) {
        add_rotation(rotation_list, "R", rubiksCube_colour);
        add_rotation(rotation_list, "r", rubiksCube_colour);
        add_rotation(rotation_list, "B", rubiksCube_colour);
        add_rotation(rotation_list, "U'", rubiksCube_colour);
        add_rotation(rotation_list, "L", rubiksCube_colour);
        add_rotation(rotation_list, "B'", rubiksCube_colour);
        add_rotation(rotation_list, "U", rubiksCube_colour);
        add_rotation(rotation_list, "R'", rubiksCube_colour);
        add_rotation(rotation_list, "r'", rubiksCube_colour);
        return true;
    }
    else if ((rubiksCube_colour->faces[UP][0][1] == rubiksCube_colour->faces[FRONT][0][2] && rubiksCube_colour->faces[BACK][0][2] == rubiksCube_colour->faces[UP][3][2])
        || (rubiksCube_colour->faces[UP][0][2] == rubiksCube_colour->faces[FRONT][0][1] && rubiksCube_colour->faces[BACK][0][1] == rubiksCube_colour->faces[UP][3][1])) {
        add_rotation(rotation_list, "B", rubiksCube_colour);
        add_rotation(rotation_list, "U'", rubiksCube_colour);
        add_rotation(rotation_list, "L", rubiksCube_colour);
        add_rotation(rotation_list, "U", rubiksCube_colour);
        add_rotation(rotation_list, "R", rubiksCube_colour);
        add_rotation(rotation_list, "r", rubiksCube_colour);
        add_rotation(rotation_list, "B", rubiksCube_colour);
        add_rotation(rotation_list, "U'", rubiksCube_colour);
        add_rotation(rotation_list, "L", rubiksCube_colour);
        add_rotation(rotation_list, "B'", rubiksCube_colour);
        add_rotation(rotation_list, "U", rubiksCube_colour);
        add_rotation(rotation_list, "R'", rubiksCube_colour);
        add_rotation(rotation_list, "r'", rubiksCube_colour);
        return true;
    }
    else {
        return false;
    }
}

bool solved_edges_FD_BD(RotationList* rotation_list, RubiksCube_colour* rubiksCube_colour) {

    if ((rubiksCube_colour->faces[FRONT][3][1] == rubiksCube_colour->faces[BACK][3][2]
        && rubiksCube_colour->faces[DOWN][0][1] == rubiksCube_colour->faces[DOWN][3][1]) ||
        (rubiksCube_colour->faces[DOWN][0][2] == rubiksCube_colour->faces[DOWN][3][2]
            && rubiksCube_colour->faces[FRONT][3][2] == rubiksCube_colour->faces[BACK][3][1])
        ) {
        add_rotation(rotation_list, "R", rubiksCube_colour);
        add_rotation(rotation_list, "r", rubiksCube_colour);
        add_rotation(rotation_list, "F", rubiksCube_colour);
        add_rotation(rotation_list, "D'", rubiksCube_colour);
        add_rotation(rotation_list, "L", rubiksCube_colour);
        add_rotation(rotation_list, "F'", rubiksCube_colour);
        add_rotation(rotation_list, "D", rubiksCube_colour);
        add_rotation(rotation_list, "R'", rubiksCube_colour);
        add_rotation(rotation_list, "r'", rubiksCube_colour);
        return true;
    }
    else if ((rubiksCube_colour->faces[FRONT][3][1] == rubiksCube_colour->faces[DOWN][3][2] && rubiksCube_colour->faces[DOWN][0][1] == rubiksCube_colour->faces[BACK][3][1])
        || (rubiksCube_colour->faces[FRONT][3][2] == rubiksCube_colour->faces[DOWN][3][1] && rubiksCube_colour->faces[DOWN][0][2] == rubiksCube_colour->faces[BACK][3][2])) {
        add_rotation(rotation_list, "F", rubiksCube_colour); 
        add_rotation(rotation_list, "D'", rubiksCube_colour);
        add_rotation(rotation_list, "L", rubiksCube_colour);
        add_rotation(rotation_list, "D", rubiksCube_colour);

        add_rotation(rotation_list, "R", rubiksCube_colour);
        add_rotation(rotation_list, "r", rubiksCube_colour);
        add_rotation(rotation_list, "F", rubiksCube_colour);
        add_rotation(rotation_list, "D'", rubiksCube_colour);
        add_rotation(rotation_list, "L", rubiksCube_colour);
        add_rotation(rotation_list, "F'", rubiksCube_colour);
        add_rotation(rotation_list, "D", rubiksCube_colour);
        add_rotation(rotation_list, "R'", rubiksCube_colour);
        add_rotation(rotation_list, "r'", rubiksCube_colour);
        return true;
    }
    else {
        return false;
    }
}

bool solved_edges_LD_RD(RotationList* rotation_list, RubiksCube_colour* rubiksCube_colour) {

    if ((rubiksCube_colour->faces[LEFT][3][1] == rubiksCube_colour->faces[RIGHT][3][2]
        && rubiksCube_colour->faces[DOWN][2][0] == rubiksCube_colour->faces[DOWN][2][3]) ||
        (rubiksCube_colour->faces[DOWN][1][0] == rubiksCube_colour->faces[DOWN][1][3]
            && rubiksCube_colour->faces[LEFT][3][2] == rubiksCube_colour->faces[RIGHT][3][1])
        ) {
        add_rotation(rotation_list, "F", rubiksCube_colour);
        add_rotation(rotation_list, "f", rubiksCube_colour);
        add_rotation(rotation_list, "L", rubiksCube_colour);
        add_rotation(rotation_list, "D'", rubiksCube_colour);
        add_rotation(rotation_list, "B", rubiksCube_colour);
        add_rotation(rotation_list, "L'", rubiksCube_colour);
        add_rotation(rotation_list, "D", rubiksCube_colour);
        add_rotation(rotation_list, "F'", rubiksCube_colour);
        add_rotation(rotation_list, "f'", rubiksCube_colour);
        return true;
    }
    else if ((rubiksCube_colour->faces[LEFT][3][1] == rubiksCube_colour->faces[DOWN][1][3] && rubiksCube_colour->faces[DOWN][2][0] == rubiksCube_colour->faces[RIGHT][3][1])
        || (rubiksCube_colour->faces[LEFT][3][2] == rubiksCube_colour->faces[DOWN][2][3] && rubiksCube_colour->faces[DOWN][1][0] == rubiksCube_colour->faces[RIGHT][3][2])) {
        add_rotation(rotation_list, "L", rubiksCube_colour); 
        add_rotation(rotation_list, "D'", rubiksCube_colour);
        add_rotation(rotation_list, "B", rubiksCube_colour);
        add_rotation(rotation_list, "D", rubiksCube_colour);

        add_rotation(rotation_list, "F", rubiksCube_colour);
        add_rotation(rotation_list, "f", rubiksCube_colour);
        add_rotation(rotation_list, "L", rubiksCube_colour);
        add_rotation(rotation_list, "D'", rubiksCube_colour);
        add_rotation(rotation_list, "B", rubiksCube_colour);
        add_rotation(rotation_list, "L'", rubiksCube_colour);
        add_rotation(rotation_list, "D", rubiksCube_colour);
        add_rotation(rotation_list, "F'", rubiksCube_colour);
        add_rotation(rotation_list, "f'", rubiksCube_colour);
        return true;
    }
    else {
        return false;
    }
}



bool solved_edges_on_face(RubiksCube_colour* rubiksCube_colour, Face face) {
    switch (face)
    {
    case UP:
        if ((rubiksCube_colour->faces[UP][3][1] == rubiksCube_colour->faces[UP][3][2] && rubiksCube_colour->faces[FRONT][0][1] == rubiksCube_colour->faces[FRONT][0][2]) && 
            (rubiksCube_colour->faces[UP][1][3] == rubiksCube_colour->faces[UP][2][3] && rubiksCube_colour->faces[RIGHT][0][1] == rubiksCube_colour->faces[RIGHT][0][2]) &&
            (rubiksCube_colour->faces[UP][1][0] == rubiksCube_colour->faces[UP][2][0] && rubiksCube_colour->faces[LEFT][0][1] == rubiksCube_colour->faces[LEFT][0][2]) && 
            (rubiksCube_colour->faces[UP][0][1] == rubiksCube_colour->faces[UP][0][2] && rubiksCube_colour->faces[BACK][0][1] == rubiksCube_colour->faces[BACK][0][2])) { 
            return true;
        }
        else { return false; }
    case FRONT:
        if ((rubiksCube_colour->faces[UP][3][1] == rubiksCube_colour->faces[UP][3][2] && rubiksCube_colour->faces[FRONT][0][1] == rubiksCube_colour->faces[FRONT][0][2]) && 
            (rubiksCube_colour->faces[FRONT][1][0] == rubiksCube_colour->faces[FRONT][2][0] && rubiksCube_colour->faces[LEFT][1][3] == rubiksCube_colour->faces[LEFT][2][3]) &&
            (rubiksCube_colour->faces[FRONT][1][3] == rubiksCube_colour->faces[FRONT][2][3] && rubiksCube_colour->faces[RIGHT][1][0] == rubiksCube_colour->faces[RIGHT][2][0]) && 
            (rubiksCube_colour->faces[FRONT][3][1] == rubiksCube_colour->faces[FRONT][3][2] && rubiksCube_colour->faces[DOWN][0][1] == rubiksCube_colour->faces[DOWN][0][2])) { 
            return true;
        }
        else { return false; }
    case LEFT:
        if ((rubiksCube_colour->faces[LEFT][1][0] == rubiksCube_colour->faces[LEFT][2][0] && rubiksCube_colour->faces[BACK][1][3] == rubiksCube_colour->faces[BACK][2][3]) && 
            (rubiksCube_colour->faces[DOWN][1][0] == rubiksCube_colour->faces[DOWN][2][0] && rubiksCube_colour->faces[LEFT][3][1] == rubiksCube_colour->faces[LEFT][3][2]) &&
            (rubiksCube_colour->faces[FRONT][1][0] == rubiksCube_colour->faces[FRONT][2][0] && rubiksCube_colour->faces[LEFT][1][3] == rubiksCube_colour->faces[LEFT][2][3]) &&
            (rubiksCube_colour->faces[UP][1][0] == rubiksCube_colour->faces[UP][2][0] && rubiksCube_colour->faces[LEFT][0][1] == rubiksCube_colour->faces[LEFT][0][2])) {
            return true;
        }
        else { return false; }
    case RIGHT:
        if ((rubiksCube_colour->faces[UP][1][3] == rubiksCube_colour->faces[UP][2][3] && rubiksCube_colour->faces[RIGHT][0][1] == rubiksCube_colour->faces[RIGHT][0][2]) &&
            (rubiksCube_colour->faces[FRONT][1][3] == rubiksCube_colour->faces[FRONT][2][3] && rubiksCube_colour->faces[RIGHT][1][0] == rubiksCube_colour->faces[RIGHT][2][0]) && 
            (rubiksCube_colour->faces[RIGHT][1][3] == rubiksCube_colour->faces[RIGHT][2][3] && rubiksCube_colour->faces[BACK][1][0] == rubiksCube_colour->faces[BACK][2][0]) &&
            (rubiksCube_colour->faces[DOWN][1][3] == rubiksCube_colour->faces[DOWN][2][3] && rubiksCube_colour->faces[RIGHT][3][1] == rubiksCube_colour->faces[RIGHT][3][2])) { 
            return true;;
        }
        else { return false; }
    case BACK:
        if ((rubiksCube_colour->faces[UP][0][1] == rubiksCube_colour->faces[UP][0][2] && rubiksCube_colour->faces[BACK][0][1] == rubiksCube_colour->faces[BACK][0][2]) && 
            (rubiksCube_colour->faces[LEFT][1][0] == rubiksCube_colour->faces[LEFT][2][0] && rubiksCube_colour->faces[BACK][1][3] == rubiksCube_colour->faces[BACK][2][3]) && 
            (rubiksCube_colour->faces[RIGHT][1][3] == rubiksCube_colour->faces[RIGHT][2][3] && rubiksCube_colour->faces[BACK][1][0] == rubiksCube_colour->faces[BACK][2][0]) &&
            (rubiksCube_colour->faces[DOWN][3][1] == rubiksCube_colour->faces[DOWN][3][2] && rubiksCube_colour->faces[BACK][3][1] == rubiksCube_colour->faces[BACK][3][2])) {  
            return true;
        }
        else { return false; }
    case DOWN:
        if ((rubiksCube_colour->faces[FRONT][3][1] == rubiksCube_colour->faces[FRONT][3][2] && rubiksCube_colour->faces[DOWN][0][1] == rubiksCube_colour->faces[DOWN][0][2]) && 
            (rubiksCube_colour->faces[DOWN][1][3] == rubiksCube_colour->faces[DOWN][2][3] && rubiksCube_colour->faces[RIGHT][3][1] == rubiksCube_colour->faces[RIGHT][3][2]) && 
            (rubiksCube_colour->faces[DOWN][1][0] == rubiksCube_colour->faces[DOWN][2][0] && rubiksCube_colour->faces[LEFT][3][1] == rubiksCube_colour->faces[LEFT][3][2]) && 
            (rubiksCube_colour->faces[DOWN][3][1] == rubiksCube_colour->faces[DOWN][3][2] && rubiksCube_colour->faces[BACK][3][1] == rubiksCube_colour->faces[BACK][3][2])) {  
            return true;
        }
        else { return false; }
    default:
        return false;
    }
}

bool operation_edges(RotationList* rotation_list, RubiksCube_colour* rubiksCube_colour) {

    static int flag = 0;
    if (areEdgesSolved(rubiksCube_colour)) { return false; }
    if (solved_edges_FR_FL(rotation_list, rubiksCube_colour)) { return true; }
    if (solved_edges_FU_FD(rotation_list, rubiksCube_colour)) { return true; }
    if (solved_edges_RB_BL(rotation_list, rubiksCube_colour)) { return true; }
    if (solved_edges_BU_BD(rotation_list, rubiksCube_colour)) { return true; }
    if (solved_edges_RB_FR(rotation_list, rubiksCube_colour)) { return true; }
    if (solved_edges_BL_FL(rotation_list, rubiksCube_colour)) { return true; }
    if (solved_edges_RU_RD(rotation_list, rubiksCube_colour)) { return true; }
    if (solved_edges_LU_LD(rotation_list, rubiksCube_colour)) { return true; }
    if (solved_edges_LU_RU(rotation_list, rubiksCube_colour)) { return true; }
    if (solved_edges_BU_FU(rotation_list, rubiksCube_colour)) { return true; }
    if (solved_edges_FD_BD(rotation_list, rubiksCube_colour)) { return true; }
    if (solved_edges_LD_RD(rotation_list, rubiksCube_colour)) { return true; }

    if (solved_edges_on_face(rubiksCube_colour, UP)) {
        if (!solved_edges_on_face(rubiksCube_colour, FRONT) && !solved_edges_on_face(rubiksCube_colour, BACK)) {
            add_rotation(rotation_list, "F", rubiksCube_colour);
            return true;
        }
    }

    if (solved_edges_on_face(rubiksCube_colour, FRONT) && solved_edges_on_face(rubiksCube_colour, UP) && !solved_edges_on_face(rubiksCube_colour, BACK))
    {
        add_rotation(rotation_list, "D", rubiksCube_colour);
        add_rotation(rotation_list, "L", rubiksCube_colour);
        return true;
    }

    if (solved_edges_on_face(rubiksCube_colour, BACK) && solved_edges_on_face(rubiksCube_colour, DOWN))
    {
        if (flag == 0) {
            add_rotation(rotation_list, "U", rubiksCube_colour);
            flag = 1;
            return true;
        }
        else {
            add_rotation(rotation_list, "F", rubiksCube_colour);
            flag = 0;
            return true;
        }
    }


    if (solved_edges_on_face(rubiksCube_colour, LEFT) && solved_edges_on_face(rubiksCube_colour, RIGHT)) {
        add_rotation(rotation_list, "U", rubiksCube_colour);
        return true;
    }

    if (solved_edges_on_face(rubiksCube_colour, RIGHT)) {
        add_rotation(rotation_list, "L'", rubiksCube_colour);
        add_rotation(rotation_list, "F", rubiksCube_colour);
        return true;
    }

    if (flag == 0) {
        add_rotation(rotation_list, "D", rubiksCube_colour);
        flag = 1;
        return true;
    }
    else {
        add_rotation(rotation_list, "B", rubiksCube_colour);
        flag = 0;
        return true;
    }
}