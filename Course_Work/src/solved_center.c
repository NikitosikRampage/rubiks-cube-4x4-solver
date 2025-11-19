#include"solved_center.h"

bool is_center_solved(const RubiksCube_colour* rubiksCube_colour, CubeColor color, Face face) {
    for (int row = 1; row <= 2; row++) {
        for (int col = 1; col <= 2; col++) {
            if (rubiksCube_colour->faces[face][row][col] != color) {
                return false;
            }
        }
    }
    return true;
}

bool find_center_on_face(const RubiksCube_colour* rubiksCube_colour, Face face, CubeColor color) {
    for (int r = 1; r <= 2; r++) {
        for (int c = 1; c <= 2; c++) {
            if (rubiksCube_colour->faces[face][r][c] == color) {
                return true;
            }
        }
    }
    return false;
}

bool cheak_color_point(const RubiksCube_colour* rubiksCube_colour, const int* row, const int* col, Face face, CubeColor color) {
    if (rubiksCube_colour->faces[face][*row][*col] != color) {
        return true;
    }
    else {
        return false;
    }
}

bool generate_next_white_center_move(RotationList* rotation_list, RubiksCube_colour* rubiksCube_colour) {
    if (is_center_solved(rubiksCube_colour, COLOR_WHITE, UP)) 
    {
        return false;
    }


    if (find_center_on_face(rubiksCube_colour, FRONT, COLOR_WHITE)) {
        if (rubiksCube_colour->faces[FRONT][2][2] == COLOR_WHITE) {
            if (rubiksCube_colour->faces[UP][1][1] != COLOR_WHITE) {
                add_rotation(rotation_list, "R", rubiksCube_colour);
                add_rotation(rotation_list, "r", rubiksCube_colour);
                add_rotation(rotation_list, "U", rubiksCube_colour);
                add_rotation(rotation_list, "R'", rubiksCube_colour);
                add_rotation(rotation_list, "r'", rubiksCube_colour);
                return true;
            }
            else {

                add_rotation(rotation_list, "U", rubiksCube_colour);
                return true;
            }
        }
        else {
            add_rotation(rotation_list, "F", rubiksCube_colour);
            return true;
        }
    }

    if (find_center_on_face(rubiksCube_colour, LEFT, COLOR_WHITE)) { 
        if (rubiksCube_colour->faces[LEFT][2][2] == COLOR_WHITE) {
            if (rubiksCube_colour->faces[UP][1][2] != COLOR_WHITE) {
                add_rotation(rotation_list, "F", rubiksCube_colour);
                add_rotation(rotation_list, "f", rubiksCube_colour);
                add_rotation(rotation_list, "U", rubiksCube_colour);
                add_rotation(rotation_list, "F'", rubiksCube_colour);
                add_rotation(rotation_list, "f'", rubiksCube_colour);
                return true;
            }
            else {

                add_rotation(rotation_list, "U", rubiksCube_colour);
                return true;
            }
        }
        else {
            add_rotation(rotation_list, "L", rubiksCube_colour);
            return true;
        }
    }

    if (find_center_on_face(rubiksCube_colour, RIGHT, COLOR_WHITE)) {
        if (rubiksCube_colour->faces[RIGHT][2][2] == COLOR_WHITE) {
            if (rubiksCube_colour->faces[UP][2][1] != COLOR_WHITE) {
                add_rotation(rotation_list, "B", rubiksCube_colour);
                add_rotation(rotation_list, "b", rubiksCube_colour);
                add_rotation(rotation_list, "U", rubiksCube_colour);
                add_rotation(rotation_list, "B'", rubiksCube_colour);
                add_rotation(rotation_list, "b'", rubiksCube_colour);
                return true;
            }
            else {

                add_rotation(rotation_list, "U", rubiksCube_colour);
                return true;
            }
        }
        else {
            add_rotation(rotation_list, "R", rubiksCube_colour);
            return true;
        }
    }

    if (find_center_on_face(rubiksCube_colour, BACK, COLOR_WHITE)) {
        if (rubiksCube_colour->faces[BACK][2][2] == COLOR_WHITE) {
            if (rubiksCube_colour->faces[UP][2][2] != COLOR_WHITE) {
                add_rotation(rotation_list, "L", rubiksCube_colour);
                add_rotation(rotation_list, "l", rubiksCube_colour);
                add_rotation(rotation_list, "U", rubiksCube_colour);
                add_rotation(rotation_list, "L'", rubiksCube_colour);
                add_rotation(rotation_list, "l'", rubiksCube_colour);
                return true;
            }
            else {

                add_rotation(rotation_list, "U", rubiksCube_colour);
                return true;
            }
        }
        else {
            add_rotation(rotation_list, "B", rubiksCube_colour);
            return true;
        }
    }

    if (find_center_on_face(rubiksCube_colour, DOWN, COLOR_WHITE)) {
        if (rubiksCube_colour->faces[DOWN][2][2] == COLOR_WHITE) {
            if (rubiksCube_colour->faces[UP][1][1] != COLOR_WHITE) {
                add_rotation(rotation_list, "R2", rubiksCube_colour);
                add_rotation(rotation_list, "r2", rubiksCube_colour);
                add_rotation(rotation_list, "U", rubiksCube_colour);
                add_rotation(rotation_list, "R2", rubiksCube_colour);
                add_rotation(rotation_list, "r2", rubiksCube_colour);
                return true;
            }
            else {

                add_rotation(rotation_list, "U", rubiksCube_colour);
                return true;
            }
        }
        else {
            add_rotation(rotation_list, "D", rubiksCube_colour);
            return true;
        }
    }

	return false;
}

bool generate_next_Yellow_center_move(RotationList* rotation_list, RubiksCube_colour* rubiksCube_colour) {
    if (is_center_solved(rubiksCube_colour, COLOR_YELLOW, DOWN)) 
    { 
        return false;
    }


    if (find_center_on_face(rubiksCube_colour, LEFT, COLOR_YELLOW)) {
        if (rubiksCube_colour->faces[LEFT][2][2] == COLOR_YELLOW) {
            if (rubiksCube_colour->faces[DOWN][2][1] != COLOR_YELLOW) {
                add_rotation(rotation_list, "F'", rubiksCube_colour);
                add_rotation(rotation_list, "f'", rubiksCube_colour);
                add_rotation(rotation_list, "D", rubiksCube_colour);
                add_rotation(rotation_list, "F", rubiksCube_colour);
                add_rotation(rotation_list, "f", rubiksCube_colour);
                return true;
            }
            else {
                add_rotation(rotation_list, "D", rubiksCube_colour);
                return true;
            }
        }
        else {
            add_rotation(rotation_list, "L", rubiksCube_colour);
            return true;
        }
    }

    if (find_center_on_face(rubiksCube_colour, RIGHT, COLOR_YELLOW)) {
        if (rubiksCube_colour->faces[RIGHT][1][1] == COLOR_YELLOW) {
            if (rubiksCube_colour->faces[DOWN][2][1] != COLOR_YELLOW) {
                add_rotation(rotation_list, "F", rubiksCube_colour);
                add_rotation(rotation_list, "f", rubiksCube_colour);
                add_rotation(rotation_list, "D", rubiksCube_colour);
                add_rotation(rotation_list, "F'", rubiksCube_colour);
                add_rotation(rotation_list, "f'", rubiksCube_colour);
                return true;
            }
            else {
                add_rotation(rotation_list, "D", rubiksCube_colour);
                return true;
            }
        }
        else {
            add_rotation(rotation_list, "R", rubiksCube_colour);
            return true;
        }
    }

    if (find_center_on_face(rubiksCube_colour, FRONT, COLOR_YELLOW)) {
        if (rubiksCube_colour->faces[FRONT][2][2] == COLOR_YELLOW) {
            if (rubiksCube_colour->faces[DOWN][1][1] != COLOR_YELLOW) {
                add_rotation(rotation_list, "R'", rubiksCube_colour);
                add_rotation(rotation_list, "r'", rubiksCube_colour);
                add_rotation(rotation_list, "D", rubiksCube_colour);
                add_rotation(rotation_list, "R", rubiksCube_colour);
                add_rotation(rotation_list, "r", rubiksCube_colour);
                return true;
            }
            else {
                add_rotation(rotation_list, "D", rubiksCube_colour);
                return true;
            }
        }
        else {
            add_rotation(rotation_list, "F", rubiksCube_colour);
            return true;
        }
    }

    if (find_center_on_face(rubiksCube_colour, BACK, COLOR_YELLOW)) {
        if (rubiksCube_colour->faces[BACK][2][2] == COLOR_YELLOW) {
            if (rubiksCube_colour->faces[DOWN][2][2] != COLOR_YELLOW) {
                add_rotation(rotation_list, "L'", rubiksCube_colour);
                add_rotation(rotation_list, "l'", rubiksCube_colour);
                add_rotation(rotation_list, "D", rubiksCube_colour);
                add_rotation(rotation_list, "L", rubiksCube_colour);
                add_rotation(rotation_list, "l", rubiksCube_colour);
                return true;
            }
            else {
                add_rotation(rotation_list, "D", rubiksCube_colour);
                return true;
            }
        }
        else {
            add_rotation(rotation_list, "B", rubiksCube_colour);
            return true;
        }
    }
    if (find_center_on_face(rubiksCube_colour, UP, COLOR_YELLOW)) {
        if (rubiksCube_colour->faces[UP][2][2] == COLOR_YELLOW) {
            if (rubiksCube_colour->faces[DOWN][1][1] != COLOR_YELLOW) {
                add_rotation(rotation_list, "R2", rubiksCube_colour);
                add_rotation(rotation_list, "r2", rubiksCube_colour);
                add_rotation(rotation_list, "D", rubiksCube_colour);
                add_rotation(rotation_list, "R2", rubiksCube_colour);
                add_rotation(rotation_list, "r2", rubiksCube_colour);
                return true;
            }
            else {
                add_rotation(rotation_list, "D", rubiksCube_colour);
                return true;
            }
        }
        else {
            add_rotation(rotation_list, "U", rubiksCube_colour);
            return true;
        }
    }
return false;
}


bool generate_next_BLUE_center_move(RotationList* rotation_list, RubiksCube_colour* rubiksCube_colour) {
    if (is_center_solved(rubiksCube_colour, COLOR_BLUE, BACK)) 
    {
        return false;
    }


    if (find_center_on_face(rubiksCube_colour, LEFT, COLOR_BLUE)) {
        if (rubiksCube_colour->faces[LEFT][1][2] == COLOR_BLUE) {
            if (rubiksCube_colour->faces[BACK][2][1] != COLOR_BLUE) {
                add_rotation(rotation_list, "U", rubiksCube_colour);
                add_rotation(rotation_list, "u", rubiksCube_colour);
                add_rotation(rotation_list, "B", rubiksCube_colour);
                add_rotation(rotation_list, "U'", rubiksCube_colour);
                add_rotation(rotation_list, "u'", rubiksCube_colour);
                return true;
            }
            else {
                add_rotation(rotation_list, "B", rubiksCube_colour);
                return true;
            }
        }
        else {
            add_rotation(rotation_list, "L", rubiksCube_colour);
            return true;
        }
    }
    if (find_center_on_face(rubiksCube_colour, UP, COLOR_BLUE)) {
        if (rubiksCube_colour->faces[UP][2][2] == COLOR_BLUE) {
            if (rubiksCube_colour->faces[BACK][2][2] != COLOR_BLUE) {
                add_rotation(rotation_list, "R", rubiksCube_colour);
                add_rotation(rotation_list, "r", rubiksCube_colour);
                add_rotation(rotation_list, "B", rubiksCube_colour);
                add_rotation(rotation_list, "R'", rubiksCube_colour);
                add_rotation(rotation_list, "r'", rubiksCube_colour);
                return true;
            }
            else {
                add_rotation(rotation_list, "B", rubiksCube_colour);
                return true;
            }
        }
        else {
            add_rotation(rotation_list, "U", rubiksCube_colour);
            return true;
        }
    }

    if (find_center_on_face(rubiksCube_colour, DOWN, COLOR_BLUE)) {
        if (rubiksCube_colour->faces[DOWN][1][1] == COLOR_BLUE) {
            if (rubiksCube_colour->faces[BACK][1][1] != COLOR_BLUE) {
                add_rotation(rotation_list, "L", rubiksCube_colour);
                add_rotation(rotation_list, "l", rubiksCube_colour);
                add_rotation(rotation_list, "B", rubiksCube_colour);
                add_rotation(rotation_list, "L'", rubiksCube_colour);
                add_rotation(rotation_list, "l'", rubiksCube_colour);
                return true;
            }
            else {
                add_rotation(rotation_list, "B", rubiksCube_colour);
                return true;
            }
        }
        else {
            add_rotation(rotation_list, "D", rubiksCube_colour);
            return true;
        }
    }

    if (find_center_on_face(rubiksCube_colour, FRONT, COLOR_BLUE)) {
        if (rubiksCube_colour->faces[FRONT][2][2] == COLOR_BLUE) {
            if (rubiksCube_colour->faces[BACK][2][2] != COLOR_BLUE) {
                add_rotation(rotation_list, "R2", rubiksCube_colour);
                add_rotation(rotation_list, "r2", rubiksCube_colour);
                add_rotation(rotation_list, "B", rubiksCube_colour);
                add_rotation(rotation_list, "R2'", rubiksCube_colour);
                add_rotation(rotation_list, "r2'", rubiksCube_colour);
                return true;
            }
            else {
                add_rotation(rotation_list, "B", rubiksCube_colour);
                return true;
            }
        }
        else {
            add_rotation(rotation_list, "F", rubiksCube_colour);
            return true;
        }
    }

    if (find_center_on_face(rubiksCube_colour, RIGHT, COLOR_BLUE)) {
        if (rubiksCube_colour->faces[RIGHT][1][2] == COLOR_BLUE) {
            if (rubiksCube_colour->faces[BACK][2][1] != COLOR_BLUE) {
                add_rotation(rotation_list, "U'", rubiksCube_colour);
                add_rotation(rotation_list, "u'", rubiksCube_colour);
                add_rotation(rotation_list, "B", rubiksCube_colour);
                add_rotation(rotation_list, "U", rubiksCube_colour);
                add_rotation(rotation_list, "u", rubiksCube_colour);
                return true;
            }
            else {
                add_rotation(rotation_list, "B", rubiksCube_colour);
                return true;
            }
        }
        else {
            add_rotation(rotation_list, "R", rubiksCube_colour);
            return true;
        }
    }

	return false;
}

bool generate_next_GREEN_center_move(RotationList* rotation_list, RubiksCube_colour* rubiksCube_colour) {
    if (is_center_solved(rubiksCube_colour, COLOR_GREEN, FRONT)) 
    {
        return false;
    }

    if (find_center_on_face(rubiksCube_colour, LEFT, COLOR_GREEN)) {
        if (rubiksCube_colour->faces[LEFT][1][2] == COLOR_GREEN) {
            if (rubiksCube_colour->faces[FRONT][2][1] != COLOR_GREEN) {
                add_rotation(rotation_list, "U'", rubiksCube_colour);
                add_rotation(rotation_list, "u'", rubiksCube_colour);
                add_rotation(rotation_list, "F", rubiksCube_colour);
                add_rotation(rotation_list, "U", rubiksCube_colour);
                add_rotation(rotation_list, "u", rubiksCube_colour);
                return true;
            }
            else {
                add_rotation(rotation_list, "F", rubiksCube_colour);
                return true;
            }
        }
        else {
            add_rotation(rotation_list, "L", rubiksCube_colour);
            return true;
        }
    }

    if (find_center_on_face(rubiksCube_colour, RIGHT, COLOR_GREEN)) {
        if (rubiksCube_colour->faces[RIGHT][1][2] == COLOR_GREEN) {
            if (rubiksCube_colour->faces[FRONT][2][1] != COLOR_GREEN) {
                add_rotation(rotation_list, "U", rubiksCube_colour);
                add_rotation(rotation_list, "u", rubiksCube_colour);
                add_rotation(rotation_list, "F", rubiksCube_colour);
                add_rotation(rotation_list, "U'", rubiksCube_colour);
                add_rotation(rotation_list, "u'", rubiksCube_colour);
                return true;
            }
            else {
                add_rotation(rotation_list, "F", rubiksCube_colour);
                return true;
            }
        }
        else {
            add_rotation(rotation_list, "R", rubiksCube_colour);
            return true;
        }
    }

    if (find_center_on_face(rubiksCube_colour, BACK, COLOR_GREEN)) {
        if (rubiksCube_colour->faces[BACK][2][2] == COLOR_GREEN) {
            if (rubiksCube_colour->faces[FRONT][2][2] != COLOR_GREEN) {
                add_rotation(rotation_list, "R2", rubiksCube_colour);
                add_rotation(rotation_list, "r2", rubiksCube_colour);
                add_rotation(rotation_list, "B", rubiksCube_colour);
                add_rotation(rotation_list, "R2", rubiksCube_colour);
                add_rotation(rotation_list, "r2", rubiksCube_colour);
                return true;
            }
            else {
                add_rotation(rotation_list, "F", rubiksCube_colour);
                return true;
            }
        }
        else {
            add_rotation(rotation_list, "B", rubiksCube_colour);
            return true;
        }
    }
    if (find_center_on_face(rubiksCube_colour, UP, COLOR_GREEN)) {
        if (rubiksCube_colour->faces[UP][1][2] == COLOR_GREEN) {
            if (rubiksCube_colour->faces[FRONT][2][1] != COLOR_GREEN) {
                add_rotation(rotation_list, "R'", rubiksCube_colour);
                add_rotation(rotation_list, "r'", rubiksCube_colour);
                add_rotation(rotation_list, "F'", rubiksCube_colour);
                add_rotation(rotation_list, "R", rubiksCube_colour);
                add_rotation(rotation_list, "r", rubiksCube_colour);
                return true;
            }
            else {
                add_rotation(rotation_list, "F", rubiksCube_colour);
                return true;
            }
        }
        else {
            add_rotation(rotation_list, "U", rubiksCube_colour);
            return true;
        }
    }


    if (find_center_on_face(rubiksCube_colour, DOWN, COLOR_GREEN)) {
        if (rubiksCube_colour->faces[DOWN][2][2] == COLOR_GREEN) {
            if (rubiksCube_colour->faces[FRONT][1][1] != COLOR_GREEN) {
                add_rotation(rotation_list, "R", rubiksCube_colour);
                add_rotation(rotation_list, "r", rubiksCube_colour);
                add_rotation(rotation_list, "F", rubiksCube_colour);
                add_rotation(rotation_list, "R'", rubiksCube_colour);
                add_rotation(rotation_list, "r'", rubiksCube_colour);
                return true;
            }
            else {
                add_rotation(rotation_list, "F", rubiksCube_colour);
                return true;
            }
        }
        else {
            add_rotation(rotation_list, "D", rubiksCube_colour);
            return true;
        }
    }

	return false;
}

bool generate_next_ORANGE_center_move(RotationList* rotation_list, RubiksCube_colour* rubiksCube_colour) {
    if (is_center_solved(rubiksCube_colour, COLOR_ORANGE, LEFT)) 
    {
        return false;
    }



    if (find_center_on_face(rubiksCube_colour, RIGHT, COLOR_ORANGE)) {
        if (rubiksCube_colour->faces[RIGHT][1][2] == COLOR_ORANGE) {
            if (rubiksCube_colour->faces[LEFT][2][1] != COLOR_ORANGE) {
                add_rotation(rotation_list, "U2", rubiksCube_colour);
                add_rotation(rotation_list, "u2", rubiksCube_colour);
                add_rotation(rotation_list, "L", rubiksCube_colour);
                add_rotation(rotation_list, "U2", rubiksCube_colour);
                add_rotation(rotation_list, "u2", rubiksCube_colour);
                return true;
            }
            else {
                add_rotation(rotation_list, "L", rubiksCube_colour);
                return true;
            }
        }
        else {
            add_rotation(rotation_list, "R", rubiksCube_colour);
            return true;
        }
    }
    if (find_center_on_face(rubiksCube_colour, FRONT, COLOR_ORANGE)) { 
        if (rubiksCube_colour->faces[FRONT][1][2] == COLOR_ORANGE) {
            if (rubiksCube_colour->faces[LEFT][2][1] != COLOR_ORANGE) {
                add_rotation(rotation_list, "U", rubiksCube_colour);
                add_rotation(rotation_list, "u", rubiksCube_colour);
                add_rotation(rotation_list, "L", rubiksCube_colour);
                add_rotation(rotation_list, "U'", rubiksCube_colour);
                add_rotation(rotation_list, "u'", rubiksCube_colour);
                return true;
            }
            else {
                add_rotation(rotation_list, "L", rubiksCube_colour);
                return true;
            }
        }
        else {
            add_rotation(rotation_list, "F", rubiksCube_colour);
            return true;
        }
    }
    if (find_center_on_face(rubiksCube_colour, BACK, COLOR_ORANGE)) {
        if (rubiksCube_colour->faces[BACK][2][1] == COLOR_ORANGE) {
            if (rubiksCube_colour->faces[LEFT][1][2] != COLOR_ORANGE) {
                add_rotation(rotation_list, "D", rubiksCube_colour);
                add_rotation(rotation_list, "d", rubiksCube_colour);
                add_rotation(rotation_list, "L", rubiksCube_colour);
                add_rotation(rotation_list, "D'", rubiksCube_colour);
                add_rotation(rotation_list, "d'", rubiksCube_colour);
                return true;
            }
            else {
                add_rotation(rotation_list, "L", rubiksCube_colour);
                return true;
            }
        }
        else {
            add_rotation(rotation_list, "B", rubiksCube_colour);
            return true;
        }
    }
    if (find_center_on_face(rubiksCube_colour, DOWN, COLOR_ORANGE)) {
        if (rubiksCube_colour->faces[DOWN][1][2] == COLOR_ORANGE) {
            if (rubiksCube_colour->faces[LEFT][1][1] != COLOR_ORANGE) {
                add_rotation(rotation_list, "F", rubiksCube_colour);
                add_rotation(rotation_list, "f", rubiksCube_colour);
                add_rotation(rotation_list, "L", rubiksCube_colour);
                add_rotation(rotation_list, "F'", rubiksCube_colour);
                add_rotation(rotation_list, "f'", rubiksCube_colour);
                return true;
            }
            else {
                add_rotation(rotation_list, "L", rubiksCube_colour);
                return true;
            }
        }
        else {
            add_rotation(rotation_list, "D", rubiksCube_colour);
            return true;
        }
    }

    if (find_center_on_face(rubiksCube_colour, UP, COLOR_ORANGE)) {
        if (rubiksCube_colour->faces[UP][1][2] == COLOR_ORANGE) {
            if (rubiksCube_colour->faces[LEFT][2][2] != COLOR_ORANGE) {
                add_rotation(rotation_list, "B", rubiksCube_colour);
                add_rotation(rotation_list, "b", rubiksCube_colour);
                add_rotation(rotation_list, "L", rubiksCube_colour);
                add_rotation(rotation_list, "B'", rubiksCube_colour);
                add_rotation(rotation_list, "b'", rubiksCube_colour);
                return true;
            }
            else {
                add_rotation(rotation_list, "L", rubiksCube_colour);
                return true;
            }
        }
        else {
            add_rotation(rotation_list, "U", rubiksCube_colour);
            return true;
        }
    }

	return false;
}
