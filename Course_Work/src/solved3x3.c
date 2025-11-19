#include "solved_3x3.h"
bool is_white_cross_formed(const RubiksCube_colour* cube) 
{
    const int edge_positions[8][2] = {
        {0, 1}, {0, 2}, 
        {1, 0}, {2, 0}, 
        {1, 3}, {2, 3},
        {3, 1}, {3, 2}  
    };
    for (int k = 0; k < 8; k++) {
        int i = edge_positions[k][0];
        int j = edge_positions[k][1];
        if (cube->faces[UP][i][j] != COLOR_WHITE) {
            return false;
        }
    }

    if (cube->faces[BACK][0][1] == COLOR_BLUE && cube->faces[FRONT][0][1] == COLOR_GREEN
        && cube->faces[LEFT][0][1] == COLOR_ORANGE && cube->faces[RIGHT][0][1] == COLOR_RED) {
        return true;
    }
    else
    {
        return false;
    }
}
bool find_edge_color(const RubiksCube_colour* cube, Face face, CubeColor color, int* i, int* j) 
{
    const int edge_positions[4][2] = {
        {0, 1},
        {1, 0},  
        {1, 3}, 
        {3, 1}, 
    };

    for (int k = 0; k < 4; k++) {
        int row = edge_positions[k][0];
        int col = edge_positions[k][1];
        if (cube->faces[face][row][col] == color) {
            *i = row;
            *j = col;
            return true;
        }
    }
    return false;
}

bool solved_white_cross(RotationList* rotation_list, RubiksCube_colour* rubiksCube_colour) {
        if (is_white_cross_formed(rubiksCube_colour)) 
    {
        return false;
    }
    int row, col;

        if (find_edge_color(rubiksCube_colour, DOWN, COLOR_WHITE, &row, &col)) {         if (row == 3 && col == 1 && rubiksCube_colour->faces[UP][0][1] != COLOR_WHITE) {
            add_rotation(rotation_list, "B2", rubiksCube_colour);
            return true;
        }
        else if (row == 0 && col == 1 && rubiksCube_colour->faces[UP][3][1] != COLOR_WHITE) {
            add_rotation(rotation_list, "F2", rubiksCube_colour);
            return true;
        }
        else if (row == 1 && col == 3 && rubiksCube_colour->faces[UP][1][3] != COLOR_WHITE) {
            add_rotation(rotation_list, "R2", rubiksCube_colour);
            return true;
        }
        else if (row == 1 && col == 0 && rubiksCube_colour->faces[UP][1][0] != COLOR_WHITE) {
            add_rotation(rotation_list, "L2", rubiksCube_colour);
            return true;
        }
        else
        {
            add_rotation(rotation_list, "D", rubiksCube_colour);
            return true;
        }
    }
    if (find_edge_color(rubiksCube_colour, FRONT, COLOR_WHITE, &row, &col)) {
        if (row == 3 && col == 1) {
            add_rotation(rotation_list, "F'", rubiksCube_colour);
            add_rotation(rotation_list, "U'", rubiksCube_colour);
            add_rotation(rotation_list, "R", rubiksCube_colour);
            return true;
        }
        else if (row == 0 && col == 1) {
            add_rotation(rotation_list, "F", rubiksCube_colour);
            add_rotation(rotation_list, "U'", rubiksCube_colour);
            add_rotation(rotation_list, "R", rubiksCube_colour);
            return true;
        }
        else if (row == 1 && col == 3) {
            add_rotation(rotation_list, "U'", rubiksCube_colour);
            add_rotation(rotation_list, "R", rubiksCube_colour);
            return true;
        }
        else if (row == 1 && col == 0) {
            add_rotation(rotation_list, "L'", rubiksCube_colour);
            return true;
        }
    }

    if (find_edge_color(rubiksCube_colour, LEFT, COLOR_WHITE, &row, &col)) {         if (row == 3 && col == 1) {
            add_rotation(rotation_list, "L'", rubiksCube_colour);
            add_rotation(rotation_list, "U'", rubiksCube_colour);
            add_rotation(rotation_list, "F", rubiksCube_colour);
            return true;
        }
        else if (row == 0 && col == 1) {
            add_rotation(rotation_list, "L", rubiksCube_colour);
            add_rotation(rotation_list, "U'", rubiksCube_colour);
            add_rotation(rotation_list, "F", rubiksCube_colour);
            return true;
        }
        else if (row == 1 && col == 3) {
            add_rotation(rotation_list, "U'", rubiksCube_colour);
            add_rotation(rotation_list, "F", rubiksCube_colour);
            return true;
        }
        else if (row == 1 && col == 0) {
            add_rotation(rotation_list, "B'", rubiksCube_colour);
            return true;
        }
    }

    if (find_edge_color(rubiksCube_colour, RIGHT, COLOR_WHITE, &row, &col)) {         if (row == 3 && col == 1) {
            add_rotation(rotation_list, "R'", rubiksCube_colour);
            add_rotation(rotation_list, "U'", rubiksCube_colour);
            add_rotation(rotation_list, "B", rubiksCube_colour);
            return true;
        }
        else if (row == 0 && col == 1) {
            add_rotation(rotation_list, "R", rubiksCube_colour);
            add_rotation(rotation_list, "U'", rubiksCube_colour);
            add_rotation(rotation_list, "B", rubiksCube_colour);
            return true;
        }
        else if (row == 1 && col == 3) {
            add_rotation(rotation_list, "U'", rubiksCube_colour);
            add_rotation(rotation_list, "B", rubiksCube_colour);
            return true;
        }
        else if (row == 1 && col == 0) {
            add_rotation(rotation_list, "F'", rubiksCube_colour);
            return true;
        }
    }

    if (find_edge_color(rubiksCube_colour, BACK, COLOR_WHITE, &row, &col)) {         if (row == 3 && col == 1) {
            add_rotation(rotation_list, "B", rubiksCube_colour);
            add_rotation(rotation_list, "U'", rubiksCube_colour);
            add_rotation(rotation_list, "L", rubiksCube_colour);
            return true;
        }
        else if (row == 0 && col == 1) {
            add_rotation(rotation_list, "B'", rubiksCube_colour);
            add_rotation(rotation_list, "U'", rubiksCube_colour);
            add_rotation(rotation_list, "L", rubiksCube_colour);
            return true;
        }
        else if (row == 1 && col == 3) {
            add_rotation(rotation_list, "U'", rubiksCube_colour);
            add_rotation(rotation_list, "L", rubiksCube_colour);
            return true;
        }
        else if (row == 1 && col == 0) {
            add_rotation(rotation_list, "R'", rubiksCube_colour);
            return true;
        }
    }


    
         if (rubiksCube_colour->faces[FRONT][0][1] == COLOR_BLUE) {
        add_rotation(rotation_list, "L", rubiksCube_colour);
        add_rotation(rotation_list, "R'", rubiksCube_colour);
        add_rotation(rotation_list, "U2", rubiksCube_colour);
        add_rotation(rotation_list, "L'", rubiksCube_colour);
        add_rotation(rotation_list, "R", rubiksCube_colour);
        return true;
    }
    else if (rubiksCube_colour->faces[FRONT][0][1] == COLOR_RED) {        add_rotation(rotation_list, "R'", rubiksCube_colour);
        add_rotation(rotation_list, "U'", rubiksCube_colour);
        add_rotation(rotation_list, "R", rubiksCube_colour);
        add_rotation(rotation_list, "U", rubiksCube_colour);
        add_rotation(rotation_list, "R'", rubiksCube_colour);
        return true;
    }

    else if (rubiksCube_colour->faces[FRONT][0][1] == COLOR_ORANGE) {
        add_rotation(rotation_list, "F'", rubiksCube_colour);
        add_rotation(rotation_list, "U'", rubiksCube_colour);
        add_rotation(rotation_list, "F", rubiksCube_colour);
        add_rotation(rotation_list, "U", rubiksCube_colour);
        add_rotation(rotation_list, "F'", rubiksCube_colour);
        return true;
    }
        else if (rubiksCube_colour->faces[FRONT][0][1] == COLOR_GREEN && rubiksCube_colour->faces[RIGHT][0][1] == COLOR_RED) {
        add_rotation(rotation_list, "L", rubiksCube_colour);
        add_rotation(rotation_list, "U'", rubiksCube_colour);
        add_rotation(rotation_list, "L'", rubiksCube_colour);
        add_rotation(rotation_list, "U", rubiksCube_colour);
        add_rotation(rotation_list, "L", rubiksCube_colour);
        return true;
    }
        else if (rubiksCube_colour->faces[FRONT][0][1] == COLOR_GREEN && rubiksCube_colour->faces[LEFT][0][1] == COLOR_ORANGE) {
        add_rotation(rotation_list, "B'", rubiksCube_colour);
        add_rotation(rotation_list, "U'", rubiksCube_colour);
        add_rotation(rotation_list, "B", rubiksCube_colour);
        add_rotation(rotation_list, "U", rubiksCube_colour);
        add_rotation(rotation_list, "B'", rubiksCube_colour);
        return true;
    }

    else if (rubiksCube_colour->faces[FRONT][0][1] == COLOR_GREEN && rubiksCube_colour->faces[BACK][0][1] == COLOR_BLUE) {
        add_rotation(rotation_list, "F", rubiksCube_colour);
        add_rotation(rotation_list, "B'", rubiksCube_colour);
        add_rotation(rotation_list, "U2", rubiksCube_colour);
        add_rotation(rotation_list, "F'", rubiksCube_colour);
        add_rotation(rotation_list, "B", rubiksCube_colour);
        return true;
    }
    else {
        add_rotation(rotation_list, "U", rubiksCube_colour);         return true;
    }

}

angel_Cube_type search__angle(RubiksCube_colour* rubiksCube_colour, CubeColor const_color, CubeColor color1, CubeColor color2) {


        /*
    * typedef enum {
    UFR,	    UFL,	    UBR,	    UBL,	    DFR,	    DFL,	    DBR,	    DBL,	} angel_Cube_type;

    */

        const int corners[8][9] = {

        {DOWN, 0, 0, LEFT, 3, 3, FRONT, 3, 0},    
        {DOWN, 0, 3, RIGHT, 3, 0, FRONT, 3, 3}, 
        {DOWN, 3, 3, RIGHT, 3, 3, BACK, 3, 0}, 
        {DOWN, 3, 0, LEFT, 3, 0, BACK, 3, 3}, 
        {UP, 3, 0, LEFT, 0, 3, FRONT, 0, 0}, 
        {UP, 3, 3, RIGHT, 0, 0, FRONT, 0, 3}, 
        {UP, 0, 3, RIGHT, 0, 3, BACK, 0, 0}, 
        {UP, 0, 0, LEFT, 0, 0, BACK, 0, 3},     };

        for (int k = 0; k < 8; k++) {
                int face1 = corners[k][0];
        int i1 = corners[k][1], j1 = corners[k][2];
        int face2 = corners[k][3];
        int i2 = corners[k][4], j2 = corners[k][5];
        int face3 = corners[k][6];
        int i3 = corners[k][7], j3 = corners[k][8];

                CubeColor c1 = rubiksCube_colour->faces[face1][i1][j1];
        CubeColor c2 = rubiksCube_colour->faces[face2][i2][j2];
        CubeColor c3 = rubiksCube_colour->faces[face3][i3][j3];

                        if ((c1 == const_color && ((c2 == color1 && c3 == color2) || (c2 == color2 && c3 == color1))) ||             (c2 == const_color && ((c1 == color1 && c3 == color2) || (c1 == color2 && c3 == color1))) ||
            (c3 == const_color && ((c1 == color1 && c2 == color2) || (c1 == color2 && c2 == color1)))) {
            if (k == 0) {
                return DFL;
            }
            else if (k == 1) {
                return DFR;
            }
            else if (k == 2) {
                return DBR;
            }
            else if (k == 3) {
                return DBL;
            }
            else if (k == 4) {
                return UFL;
            }
            else if (k == 5) {
                return UFR;
            }
            else if (k == 6) {
                return UBR;
            }
            else if (k == 7) {
                return UBL;
            }

        }
    }
    return  NOT_Foud_ANG; }

void DOWN_inPos(RotationList* rotation_list, RubiksCube_colour* rubiksCube_colour, angel_Cube_type* target, TargetCorner* target_corners, int k) {
    switch (*target)
    {
    case DFL:
        switch (k)
        {
        case 0:             break;
        case 1:
            add_rotation(rotation_list, "D", rubiksCube_colour);             break;
        case 2:
            add_rotation(rotation_list, "D2", rubiksCube_colour);            break;
        case 3:
            add_rotation(rotation_list, "D'", rubiksCube_colour);            break;

	default:
	break;
        }
        break;
    case DFR:
        switch (k)
        {
        case 0:
            add_rotation(rotation_list, "D'", rubiksCube_colour);            break;
        case 1:             break;
        case 2:
            add_rotation(rotation_list, "D", rubiksCube_colour);            break;
        case 3:
            add_rotation(rotation_list, "D2", rubiksCube_colour);            break;

	default:
	break;
        }
        break;
    case DBR:
        switch (k)
        {
        case 0:
            add_rotation(rotation_list, "D2", rubiksCube_colour);            break;
        case 1:
            add_rotation(rotation_list, "D'", rubiksCube_colour);            break;
        case 2:             break;
        case 3:
            add_rotation(rotation_list, "D", rubiksCube_colour);            break;

	default:
	break;
        }
        break;
    case DBL:
        switch (k)
        {
        case 0:
            add_rotation(rotation_list, "D", rubiksCube_colour);            break;
        case 1:
            add_rotation(rotation_list, "D2", rubiksCube_colour);            break;
        case 2:
            add_rotation(rotation_list, "D'", rubiksCube_colour);            break;
        case 3:             break;

	default:
	break;
        }
        break;

	default: break;
    }
    *target = search__angle(rubiksCube_colour, COLOR_WHITE, target_corners[k].color1, target_corners[k].color2);

}

void UPon_DOWN(RotationList* rotation_list, RubiksCube_colour* rubiksCube_colour, angel_Cube_type* target, TargetCorner* target_corners, int k) {     switch (*target)
    {
    case UFL:
        add_rotation(rotation_list, "L", rubiksCube_colour);
        add_rotation(rotation_list, "D", rubiksCube_colour);
        add_rotation(rotation_list, "L'", rubiksCube_colour);
        break;
    case UFR:
        add_rotation(rotation_list, "F", rubiksCube_colour);
        add_rotation(rotation_list, "D", rubiksCube_colour);
        add_rotation(rotation_list, "F'", rubiksCube_colour);
        break;
    case UBR:
        add_rotation(rotation_list, "R", rubiksCube_colour);
        add_rotation(rotation_list, "D", rubiksCube_colour);
        add_rotation(rotation_list, "R'", rubiksCube_colour);
        break;
    case UBL:
        add_rotation(rotation_list, "B", rubiksCube_colour);
        add_rotation(rotation_list, "D", rubiksCube_colour);
        add_rotation(rotation_list, "B'", rubiksCube_colour);
        break;
    default:
        break;
    }
    *target = search__angle(rubiksCube_colour, COLOR_WHITE, target_corners[k].color1, target_corners[k].color2);
}

void solved_angel_in_pos(RotationList* rotation_list, RubiksCube_colour* rubiksCube_colour, angel_Cube_type target) {
    switch (target)
    {
    case DFL:
        if (rubiksCube_colour->faces[FRONT][3][0] == COLOR_WHITE) {             add_rotation(rotation_list, "D", rubiksCube_colour);
            add_rotation(rotation_list, "L", rubiksCube_colour);
            add_rotation(rotation_list, "D'", rubiksCube_colour);
            add_rotation(rotation_list, "L'", rubiksCube_colour);
        }
        else if (rubiksCube_colour->faces[DOWN][0][0] == COLOR_WHITE) {             add_rotation(rotation_list, "L", rubiksCube_colour);
            add_rotation(rotation_list, "D2", rubiksCube_colour);
            add_rotation(rotation_list, "L'", rubiksCube_colour);
            add_rotation(rotation_list, "D'", rubiksCube_colour);
            add_rotation(rotation_list, "L", rubiksCube_colour);
            add_rotation(rotation_list, "D", rubiksCube_colour);
            add_rotation(rotation_list, "L'", rubiksCube_colour);
        }
        else if (rubiksCube_colour->faces[LEFT][3][3] == COLOR_WHITE) {             add_rotation(rotation_list, "L", rubiksCube_colour);
            add_rotation(rotation_list, "D", rubiksCube_colour);
            add_rotation(rotation_list, "L'", rubiksCube_colour);
        }
        break;
    case DFR:
        if (rubiksCube_colour->faces[RIGHT][3][0] == COLOR_WHITE) {             add_rotation(rotation_list, "D", rubiksCube_colour);
            add_rotation(rotation_list, "F", rubiksCube_colour);
            add_rotation(rotation_list, "D'", rubiksCube_colour);
            add_rotation(rotation_list, "F'", rubiksCube_colour);
        }
        else if (rubiksCube_colour->faces[DOWN][0][3] == COLOR_WHITE) {             add_rotation(rotation_list, "F", rubiksCube_colour);
            add_rotation(rotation_list, "D2", rubiksCube_colour);
            add_rotation(rotation_list, "F'", rubiksCube_colour);
            add_rotation(rotation_list, "D'", rubiksCube_colour);
            add_rotation(rotation_list, "F", rubiksCube_colour);
            add_rotation(rotation_list, "D", rubiksCube_colour);
            add_rotation(rotation_list, "F'", rubiksCube_colour);
        }
        else if (rubiksCube_colour->faces[FRONT][3][3] == COLOR_WHITE) {             add_rotation(rotation_list, "F", rubiksCube_colour);
            add_rotation(rotation_list, "D", rubiksCube_colour);
            add_rotation(rotation_list, "F'", rubiksCube_colour);
        }
        break;
    case DBR:
        if (rubiksCube_colour->faces[BACK][3][0] == COLOR_WHITE) {             add_rotation(rotation_list, "D", rubiksCube_colour);
            add_rotation(rotation_list, "R", rubiksCube_colour);
            add_rotation(rotation_list, "D'", rubiksCube_colour);
            add_rotation(rotation_list, "R'", rubiksCube_colour);
        }
        else if (rubiksCube_colour->faces[DOWN][3][3] == COLOR_WHITE) {             add_rotation(rotation_list, "R", rubiksCube_colour);
            add_rotation(rotation_list, "D2", rubiksCube_colour);
            add_rotation(rotation_list, "R'", rubiksCube_colour);
            add_rotation(rotation_list, "D'", rubiksCube_colour);
            add_rotation(rotation_list, "R", rubiksCube_colour);
            add_rotation(rotation_list, "D", rubiksCube_colour);
            add_rotation(rotation_list, "R'", rubiksCube_colour);
        }
        else if (rubiksCube_colour->faces[RIGHT][3][3] == COLOR_WHITE) {             add_rotation(rotation_list, "R", rubiksCube_colour);
            add_rotation(rotation_list, "D", rubiksCube_colour);
            add_rotation(rotation_list, "R'", rubiksCube_colour);
        }
        break;
    case DBL:
        if (rubiksCube_colour->faces[LEFT][3][0] == COLOR_WHITE) {             add_rotation(rotation_list, "D", rubiksCube_colour);
            add_rotation(rotation_list, "B", rubiksCube_colour);
            add_rotation(rotation_list, "D'", rubiksCube_colour);
            add_rotation(rotation_list, "B'", rubiksCube_colour);
        }
        else if (rubiksCube_colour->faces[DOWN][3][0] == COLOR_WHITE) {             add_rotation(rotation_list, "B", rubiksCube_colour);
            add_rotation(rotation_list, "D2", rubiksCube_colour);
            add_rotation(rotation_list, "B'", rubiksCube_colour);
            add_rotation(rotation_list, "D'", rubiksCube_colour);
            add_rotation(rotation_list, "B", rubiksCube_colour);
            add_rotation(rotation_list, "D", rubiksCube_colour);
            add_rotation(rotation_list, "B'", rubiksCube_colour);
        }
        else if (rubiksCube_colour->faces[BACK][3][3] == COLOR_WHITE) {             add_rotation(rotation_list, "B", rubiksCube_colour);
            add_rotation(rotation_list, "D", rubiksCube_colour);
            add_rotation(rotation_list, "B'", rubiksCube_colour);
        }
        break;
    default:
        break;
    }
}

bool is_corner_correctly_oriented(angel_Cube_type target, RubiksCube_colour* rubiksCube_colour) {
    switch (target) {
    case UFL:

        return rubiksCube_colour->faces[UP][3][0] == COLOR_WHITE &&
            rubiksCube_colour->faces[FRONT][0][0] == COLOR_GREEN &&
            rubiksCube_colour->faces[LEFT][0][3] == COLOR_ORANGE;
    case UFR:

        return rubiksCube_colour->faces[UP][3][3] == COLOR_WHITE &&
            rubiksCube_colour->faces[FRONT][0][3] == COLOR_GREEN &&
            rubiksCube_colour->faces[RIGHT][0][0] == COLOR_RED;
    case UBR:

        return rubiksCube_colour->faces[UP][0][3] == COLOR_WHITE &&
            rubiksCube_colour->faces[BACK][0][0] == COLOR_BLUE &&
            rubiksCube_colour->faces[RIGHT][0][3] == COLOR_RED;
    case UBL:

        return rubiksCube_colour->faces[UP][0][0] == COLOR_WHITE &&
            rubiksCube_colour->faces[BACK][0][3] == COLOR_BLUE &&
            rubiksCube_colour->faces[LEFT][0][0] == COLOR_ORANGE;
    default:
        return false;     }
}

void solved_UP(RotationList* rotation_list, RubiksCube_colour* rubiksCube_colour) { 
        TargetCorner target_corners[] = {
        {UFL, COLOR_GREEN, COLOR_ORANGE},
        {UFR, COLOR_GREEN, COLOR_RED},
        {UBR, COLOR_BLUE, COLOR_RED},
        {UBL, COLOR_BLUE, COLOR_ORANGE}
    };

        for (int k = 0; k < 4; k++) {
        angel_Cube_type target = target_corners[k].target;
        CubeColor color1 = target_corners[k].color1;
        CubeColor color2 = target_corners[k].color2;

                angel_Cube_type found = search__angle(rubiksCube_colour, COLOR_WHITE, color1, color2);

                if (found == target) {
            if (is_corner_correctly_oriented(found, rubiksCube_colour)) {
                continue;             }
                        UPon_DOWN(rotation_list, rubiksCube_colour, &found, target_corners, k);             DOWN_inPos(rotation_list, rubiksCube_colour, &found, target_corners, k);             solved_angel_in_pos(rotation_list, rubiksCube_colour, found);             continue;
        }

                switch (found) {
                    case DFL:
        case DFR:
        case DBR:
        case DBL:
            DOWN_inPos(rotation_list, rubiksCube_colour, &found, target_corners, k);             solved_angel_in_pos(rotation_list, rubiksCube_colour, found);             break;
                    case UFL:
        case UFR:
        case UBR:
        case UBL:
            UPon_DOWN(rotation_list, rubiksCube_colour, &found, target_corners, k);            DOWN_inPos(rotation_list, rubiksCube_colour, &found, target_corners, k);                         solved_angel_in_pos(rotation_list, rubiksCube_colour, found);             break;
        default:
            break;
        }
    }
    return;
}

double_color check_edge_colors(RubiksCube_colour* rubiksCube_colour, edges_Cube_type edge) {
        const struct {
        edges_Cube_type edge_type;
        int face1, face2;         int coord1[2], coord2[2];     } edge_info[] = {
        {FL, FRONT, LEFT, {1, 0}, {1, 3}},          {FR, FRONT, RIGHT, {1, 3}, {1, 0}},         {FD, FRONT, DOWN, {3, 1}, {0, 1}},          {BL, BACK, LEFT, {1, 3}, {1, 0}},           {LD, LEFT, DOWN, {3, 1}, {1, 0}},           {RB, RIGHT, BACK, {1, 3}, {1, 0}},          {RD, RIGHT, DOWN, {3, 1}, {1, 3}},          {BD, BACK, DOWN, {3, 1}, {3, 2}}        };

        for (int i = 0; i < 8; i++) {
        if (edge_info[i].edge_type == edge) {
                        CubeColor color1 = rubiksCube_colour->faces[edge_info[i].face1][edge_info[i].coord1[0]][edge_info[i].coord1[1]];
            CubeColor color2 = rubiksCube_colour->faces[edge_info[i].face2][edge_info[i].coord2[0]][edge_info[i].coord2[1]];

                        if ((color1 == COLOR_GREEN && color2 == COLOR_ORANGE) || (color1 == COLOR_ORANGE && color2 == COLOR_GREEN)) {
                return GREEN_ORANGE;
            }
            if ((color1 == COLOR_GREEN && color2 == COLOR_RED) || (color1 == COLOR_RED && color2 == COLOR_GREEN)) {
                return GREEN_RED;
            }
            if ((color1 == COLOR_YELLOW && color2 == COLOR_GREEN) || (color1 == COLOR_GREEN && color2 == COLOR_YELLOW)) {
                return YELLOW_GREEN;
            }
            if ((color1 == COLOR_BLUE && color2 == COLOR_ORANGE) || (color1 == COLOR_ORANGE && color2 == COLOR_BLUE)) {
                return BLUE_ORANGE;
            }
            if ((color1 == COLOR_YELLOW && color2 == COLOR_ORANGE) || (color1 == COLOR_ORANGE && color2 == COLOR_YELLOW)) {
                return YELLOW_ORANGE;
            }
            if ((color1 == COLOR_RED && color2 == COLOR_BLUE) || (color1 == COLOR_BLUE && color2 == COLOR_RED)) {
                return RED_BLUE;
            }
            if ((color1 == COLOR_YELLOW && color2 == COLOR_RED) || (color1 == COLOR_RED && color2 == COLOR_YELLOW)) {
                return YELLOW_RED;
            }
            if ((color1 == COLOR_YELLOW && color2 == COLOR_BLUE) || (color1 == COLOR_BLUE && color2 == COLOR_YELLOW)) {
                return YELLOW_BLUE;
            }
        }
    }
	return 0;
}
bool solved_edges_from_LD(RotationList* rotation_list, RubiksCube_colour* rubiksCube_colour) {

    if (rubiksCube_colour->faces[DOWN][2][0] == COLOR_BLUE && rubiksCube_colour->faces[LEFT][3][1] == COLOR_ORANGE) {         add_rotation(rotation_list, "D", rubiksCube_colour);
        add_rotation(rotation_list, "B", rubiksCube_colour);
        add_rotation(rotation_list, "D'", rubiksCube_colour);
        add_rotation(rotation_list, "B'", rubiksCube_colour);
        add_rotation(rotation_list, "D'", rubiksCube_colour);
        add_rotation(rotation_list, "L'", rubiksCube_colour);
        add_rotation(rotation_list, "D", rubiksCube_colour);
        add_rotation(rotation_list, "L", rubiksCube_colour);

        return true;
    }
    else if (rubiksCube_colour->faces[DOWN][2][0] == COLOR_GREEN && rubiksCube_colour->faces[LEFT][3][1] == COLOR_ORANGE) {         add_rotation(rotation_list, "D'", rubiksCube_colour);
        add_rotation(rotation_list, "F'", rubiksCube_colour);
        add_rotation(rotation_list, "D", rubiksCube_colour);
        add_rotation(rotation_list, "F", rubiksCube_colour);
        add_rotation(rotation_list, "D", rubiksCube_colour);
        add_rotation(rotation_list, "L", rubiksCube_colour);
        add_rotation(rotation_list, "D'", rubiksCube_colour);
        add_rotation(rotation_list, "L'", rubiksCube_colour);
        return true;
    }
    return false;
}

bool solved_edges_from_RD(RotationList* rotation_list, RubiksCube_colour* rubiksCube_colour) {

    if (rubiksCube_colour->faces[DOWN][1][3] == COLOR_GREEN && rubiksCube_colour->faces[RIGHT][3][1] == COLOR_RED) {         add_rotation(rotation_list, "D", rubiksCube_colour);
        add_rotation(rotation_list, "F", rubiksCube_colour);
        add_rotation(rotation_list, "D'", rubiksCube_colour);
        add_rotation(rotation_list, "F'", rubiksCube_colour);
        add_rotation(rotation_list, "D'", rubiksCube_colour);
        add_rotation(rotation_list, "R'", rubiksCube_colour);
        add_rotation(rotation_list, "D", rubiksCube_colour);
        add_rotation(rotation_list, "R", rubiksCube_colour);
        return true;
    }
    else if (rubiksCube_colour->faces[DOWN][1][3] == COLOR_BLUE && rubiksCube_colour->faces[RIGHT][3][1] == COLOR_RED) {         add_rotation(rotation_list, "D'", rubiksCube_colour);
        add_rotation(rotation_list, "B'", rubiksCube_colour);
        add_rotation(rotation_list, "D", rubiksCube_colour);
        add_rotation(rotation_list, "B", rubiksCube_colour);
        add_rotation(rotation_list, "D", rubiksCube_colour);
        add_rotation(rotation_list, "R", rubiksCube_colour);
        add_rotation(rotation_list, "D'", rubiksCube_colour);
        add_rotation(rotation_list, "R'", rubiksCube_colour);
        return true;
    }
    return false;
}

bool solved_edges_from_FD(RotationList* rotation_list, RubiksCube_colour* rubiksCube_colour) {

    if (rubiksCube_colour->faces[DOWN][0][1] == COLOR_ORANGE && rubiksCube_colour->faces[FRONT][3][1] == COLOR_GREEN) {         add_rotation(rotation_list, "D", rubiksCube_colour);
        add_rotation(rotation_list, "L", rubiksCube_colour);
        add_rotation(rotation_list, "D'", rubiksCube_colour);
        add_rotation(rotation_list, "L'", rubiksCube_colour);
        add_rotation(rotation_list, "D'", rubiksCube_colour);
        add_rotation(rotation_list, "F'", rubiksCube_colour);
        add_rotation(rotation_list, "D", rubiksCube_colour);
        add_rotation(rotation_list, "F", rubiksCube_colour);
        return true;
    }
    else if (rubiksCube_colour->faces[DOWN][0][1] == COLOR_RED && rubiksCube_colour->faces[FRONT][3][1] == COLOR_GREEN) {        add_rotation(rotation_list, "D'", rubiksCube_colour);
        add_rotation(rotation_list, "R'", rubiksCube_colour);
        add_rotation(rotation_list, "D", rubiksCube_colour);
        add_rotation(rotation_list, "R", rubiksCube_colour);
        add_rotation(rotation_list, "D", rubiksCube_colour);
        add_rotation(rotation_list, "F", rubiksCube_colour);
        add_rotation(rotation_list, "D'", rubiksCube_colour);
        add_rotation(rotation_list, "F'", rubiksCube_colour);
        return true;
    }
    return false;
}

bool solved_edges_from_BD(RotationList* rotation_list, RubiksCube_colour* rubiksCube_colour) {

    if (rubiksCube_colour->faces[DOWN][3][1] == COLOR_RED && rubiksCube_colour->faces[BACK][3][1] == COLOR_BLUE) {         add_rotation(rotation_list, "D", rubiksCube_colour);
        add_rotation(rotation_list, "R", rubiksCube_colour);
        add_rotation(rotation_list, "D'", rubiksCube_colour);
        add_rotation(rotation_list, "R'", rubiksCube_colour);
        add_rotation(rotation_list, "D'", rubiksCube_colour);
        add_rotation(rotation_list, "B'", rubiksCube_colour);
        add_rotation(rotation_list, "D", rubiksCube_colour);
        add_rotation(rotation_list, "B", rubiksCube_colour);
        return true;
    }
    else if (rubiksCube_colour->faces[DOWN][3][1] == COLOR_ORANGE && rubiksCube_colour->faces[BACK][3][1] == COLOR_BLUE) {        add_rotation(rotation_list, "D'", rubiksCube_colour);
        add_rotation(rotation_list, "L'", rubiksCube_colour);
        add_rotation(rotation_list, "D", rubiksCube_colour);
        add_rotation(rotation_list, "L", rubiksCube_colour);
        add_rotation(rotation_list, "D", rubiksCube_colour);
        add_rotation(rotation_list, "B", rubiksCube_colour);
        add_rotation(rotation_list, "D'", rubiksCube_colour);
        add_rotation(rotation_list, "B'", rubiksCube_colour);
        return true;
    }
    return false;
}


bool cheak_middle_layer(RubiksCube_colour* rubiksCube_colour) {
    return rubiksCube_colour->faces[FRONT][1][0] == COLOR_GREEN &&
        rubiksCube_colour->faces[FRONT][1][3] == COLOR_GREEN &&
        rubiksCube_colour->faces[LEFT][1][0] == COLOR_ORANGE &&
        rubiksCube_colour->faces[LEFT][1][3] == COLOR_ORANGE &&
        rubiksCube_colour->faces[BACK][1][3] == COLOR_BLUE &&
        rubiksCube_colour->faces[BACK][1][0] == COLOR_BLUE &&
        rubiksCube_colour->faces[RIGHT][1][0] == COLOR_RED &&
        rubiksCube_colour->faces[RIGHT][1][3] == COLOR_RED;
}

bool cheak_down_onYELLOW(RubiksCube_colour* rubiksCube_colour) {
        const edges_Cube_type edges[] = { FD, LD, RD, BD };

        for (int i = 0; i < 4; i++) {
        double_color colors = check_edge_colors(rubiksCube_colour, edges[i]);
                if (colors != YELLOW_GREEN && colors != YELLOW_ORANGE &&
            colors != YELLOW_RED && colors != YELLOW_BLUE) {
            return false;         }
    }

        return true;
}
void middle_mov_DOWN(RotationList* rotation_list, RubiksCube_colour* rubiksCube_colour) {
    edges_Cube_type type;

    if (rubiksCube_colour->faces[FRONT][1][3] != COLOR_GREEN && rubiksCube_colour->faces[RIGHT][1][0] != COLOR_RED) {
        type = FR;
    }
    else if (rubiksCube_colour->faces[FRONT][1][0] != COLOR_GREEN && rubiksCube_colour->faces[LEFT][1][3] != COLOR_ORANGE) {
        type = FL;
    }
    else if (rubiksCube_colour->faces[LEFT][1][0] != COLOR_ORANGE && rubiksCube_colour->faces[BACK][1][3] != COLOR_BLUE) {
        type = BL;
    }
    else if (rubiksCube_colour->faces[RIGHT][1][3] != COLOR_RED && rubiksCube_colour->faces[BACK][1][0] != COLOR_BLUE) {
        type = RB;
    }
    else {
        return;
    }

    switch (type)
    {
    case FR:
        add_rotation(rotation_list, "D", rubiksCube_colour);
        add_rotation(rotation_list, "F", rubiksCube_colour);
        add_rotation(rotation_list, "D'", rubiksCube_colour);
        add_rotation(rotation_list, "F'", rubiksCube_colour);
        add_rotation(rotation_list, "D'", rubiksCube_colour);
        add_rotation(rotation_list, "R'", rubiksCube_colour);
        add_rotation(rotation_list, "D", rubiksCube_colour);
        add_rotation(rotation_list, "R", rubiksCube_colour);
        break;
    case FL:
        add_rotation(rotation_list, "D", rubiksCube_colour);
        add_rotation(rotation_list, "L", rubiksCube_colour);
        add_rotation(rotation_list, "D'", rubiksCube_colour);
        add_rotation(rotation_list, "L'", rubiksCube_colour);
        add_rotation(rotation_list, "D'", rubiksCube_colour);
        add_rotation(rotation_list, "F'", rubiksCube_colour);
        add_rotation(rotation_list, "D", rubiksCube_colour);
        add_rotation(rotation_list, "F", rubiksCube_colour);
        break;
    case RB:
        add_rotation(rotation_list, "D", rubiksCube_colour);
        add_rotation(rotation_list, "R", rubiksCube_colour);
        add_rotation(rotation_list, "D'", rubiksCube_colour);
        add_rotation(rotation_list, "R'", rubiksCube_colour);
        add_rotation(rotation_list, "D'", rubiksCube_colour);
        add_rotation(rotation_list, "B'", rubiksCube_colour);
        add_rotation(rotation_list, "D", rubiksCube_colour);
        add_rotation(rotation_list, "B", rubiksCube_colour);
        break;
    case BL:
        add_rotation(rotation_list, "D", rubiksCube_colour);
        add_rotation(rotation_list, "B", rubiksCube_colour);
        add_rotation(rotation_list, "D'", rubiksCube_colour);
        add_rotation(rotation_list, "B'", rubiksCube_colour);
        add_rotation(rotation_list, "D'", rubiksCube_colour);
        add_rotation(rotation_list, "L'", rubiksCube_colour);
        add_rotation(rotation_list, "D", rubiksCube_colour);
        add_rotation(rotation_list, "L", rubiksCube_colour);
        break;
    default:
        break;
    }
}


bool solved_middle_layer(RotationList* rotation_list, RubiksCube_colour* rubiksCube_colour) {
    if (cheak_middle_layer(rubiksCube_colour)) 
    {
        return false;
    }

        if (cheak_down_onYELLOW(rubiksCube_colour)) {
        middle_mov_DOWN(rotation_list, rubiksCube_colour);

        return true;
    }

    if (solved_edges_from_LD(rotation_list, rubiksCube_colour)) { return true; }
    else if (solved_edges_from_RD(rotation_list, rubiksCube_colour)) { return true; }
    else if (solved_edges_from_BD(rotation_list, rubiksCube_colour)) { return true; }
    else if (solved_edges_from_FD(rotation_list, rubiksCube_colour)) { return true; }
    else { add_rotation(rotation_list, "D", rubiksCube_colour); return true; }
}

int counter_Yellow_edges_on_Down(RubiksCube_colour* rubiksCube_colour) {     int count = 0;
    int coordinates[4][2] =
    { {0,1},
      {1,0},
      {3,1},
      {2,3}
    };

    for (int k = 0; k < 4; k++) {
        if (rubiksCube_colour->faces[DOWN][coordinates[k][0]][coordinates[k][1]] == COLOR_YELLOW) {
            count++;
        }
    }
    return count;
}
bool solved_if_minus(RotationList* rotation_list, RubiksCube_colour* rubiksCube_colour, int type_point) {     if (rubiksCube_colour->faces[DOWN][2][0] == COLOR_YELLOW && rubiksCube_colour->faces[DOWN][2][3] == COLOR_YELLOW) {         add_rotation(rotation_list, "D", rubiksCube_colour);
    }

    if ((rubiksCube_colour->faces[DOWN][0][1] == COLOR_YELLOW && rubiksCube_colour->faces[DOWN][3][1] == COLOR_YELLOW) || type_point == 1) {
        add_rotation(rotation_list, "R", rubiksCube_colour);
        add_rotation(rotation_list, "F", rubiksCube_colour);
        add_rotation(rotation_list, "D", rubiksCube_colour);
        add_rotation(rotation_list, "F'", rubiksCube_colour);
        add_rotation(rotation_list, "D'", rubiksCube_colour);
        add_rotation(rotation_list, "R'", rubiksCube_colour);
        return true;
    }
    else {
        return false;
    }
}

void solved_if_tick(RotationList* rotation_list, RubiksCube_colour* rubiksCube_colour) { 
    if ((rubiksCube_colour->faces[DOWN][0][1] == COLOR_YELLOW && rubiksCube_colour->faces[DOWN][1][3] == COLOR_YELLOW)) {
        add_rotation(rotation_list, "L", rubiksCube_colour);
        add_rotation(rotation_list, "D", rubiksCube_colour);
        add_rotation(rotation_list, "B", rubiksCube_colour);
        add_rotation(rotation_list, "D'", rubiksCube_colour);
        add_rotation(rotation_list, "B'", rubiksCube_colour);
        add_rotation(rotation_list, "L'", rubiksCube_colour);
    }
    else {
        add_rotation(rotation_list, "D", rubiksCube_colour);
    }
    return;
}
void parity_solution_cross_onDOWN(RotationList* rotation_list, RubiksCube_colour* rubiksCube_colour, int count_Yellow_enges) { 
    switch (count_Yellow_enges)
    {
    case 1:
        if (rubiksCube_colour->faces[DOWN][1][0] != COLOR_YELLOW) {
            add_rotation(rotation_list, "D", rubiksCube_colour);
        }
        break;
    case 3:
        if (rubiksCube_colour->faces[DOWN][0][1] == COLOR_YELLOW) {
            add_rotation(rotation_list, "D", rubiksCube_colour);
        }
        break;
    }
    /*
    *  add_rotation(rotation_list, "l2", rubiksCube_colour);
        add_rotation(rotation_list, "B2", rubiksCube_colour);
        add_rotation(rotation_list, "D2", rubiksCube_colour);
        add_rotation(rotation_list, "r", rubiksCube_colour);
        add_rotation(rotation_list, "D2", rubiksCube_colour);
        add_rotation(rotation_list, "l'", rubiksCube_colour);
        add_rotation(rotation_list, "D2", rubiksCube_colour);
        add_rotation(rotation_list, "l", rubiksCube_colour);
        add_rotation(rotation_list, "D2", rubiksCube_colour);
        add_rotation(rotation_list, "F2", rubiksCube_colour);
        add_rotation(rotation_list, "l", rubiksCube_colour);
        add_rotation(rotation_list, "F2", rubiksCube_colour);
        add_rotation(rotation_list, "r'", rubiksCube_colour);
        add_rotation(rotation_list, "B2", rubiksCube_colour);
        add_rotation(rotation_list, "l2", rubiksCube_colour);
    */

    if ((rubiksCube_colour->faces[DOWN][1][0] == COLOR_YELLOW && count_Yellow_enges == 1)
        || (rubiksCube_colour->faces[DOWN][0][1] != COLOR_YELLOW && count_Yellow_enges == 3)) {         add_rotation(rotation_list, "l2", rubiksCube_colour);
        add_rotation(rotation_list, "L2", rubiksCube_colour);
        add_rotation(rotation_list, "B2", rubiksCube_colour);
        add_rotation(rotation_list, "D2", rubiksCube_colour);
        add_rotation(rotation_list, "r", rubiksCube_colour);
        add_rotation(rotation_list, "R", rubiksCube_colour);
        add_rotation(rotation_list, "D2", rubiksCube_colour);
        add_rotation(rotation_list, "l'", rubiksCube_colour);
        add_rotation(rotation_list, "L'", rubiksCube_colour);
        add_rotation(rotation_list, "D2", rubiksCube_colour);
        add_rotation(rotation_list, "l", rubiksCube_colour);
        add_rotation(rotation_list, "L", rubiksCube_colour);
        add_rotation(rotation_list, "D2", rubiksCube_colour);
        add_rotation(rotation_list, "F2", rubiksCube_colour);
        add_rotation(rotation_list, "l", rubiksCube_colour);
        add_rotation(rotation_list, "L", rubiksCube_colour);
        add_rotation(rotation_list, "F2", rubiksCube_colour);
        add_rotation(rotation_list, "r'", rubiksCube_colour);
        add_rotation(rotation_list, "R'", rubiksCube_colour);
        add_rotation(rotation_list, "B2", rubiksCube_colour);
        add_rotation(rotation_list, "l2", rubiksCube_colour);
        add_rotation(rotation_list, "L2", rubiksCube_colour);
    }
    return;

}

bool solved_Yellow_cross(RotationList* rotation_list, RubiksCube_colour* rubiksCube_colour) {

    int count_Yellow_enges = counter_Yellow_edges_on_Down(rubiksCube_colour);
    int type_point = 0;
    if (count_Yellow_enges == 4) {
     return false;
    }


    else if (count_Yellow_enges == 3 || count_Yellow_enges == 1) {
        parity_solution_cross_onDOWN(rotation_list, rubiksCube_colour, count_Yellow_enges);
        return true;
    }
    else if (count_Yellow_enges == 0) {
        type_point = 1;
        solved_if_minus(rotation_list, rubiksCube_colour, type_point);
        return true;
    }

    else if (count_Yellow_enges == 2) {
        type_point = 0;
        if (!solved_if_minus(rotation_list, rubiksCube_colour, type_point)) {
            solved_if_tick(rotation_list, rubiksCube_colour);
        }
        return true;
    }

	return false;
}

int counter_correct_edges_on_Down(RubiksCube_colour* rubiksCube_colour) {     int count = 0;
    if (rubiksCube_colour->faces[FRONT][3][1] == COLOR_GREEN) { count++; }
    if (rubiksCube_colour->faces[RIGHT][3][1] == COLOR_RED) { count++; }
    if (rubiksCube_colour->faces[BACK][3][1] == COLOR_BLUE) { count++; }
    if (rubiksCube_colour->faces[LEFT][3][1] == COLOR_ORANGE) { count++; }
    return count;
}
void parity_solution(RotationList* rotation_list, RubiksCube_colour* rubiksCube_colour) {     add_rotation(rotation_list, "l2", rubiksCube_colour);
    add_rotation(rotation_list, "D2", rubiksCube_colour);
    add_rotation(rotation_list, "l2", rubiksCube_colour);
    add_rotation(rotation_list, "D2", rubiksCube_colour);
    add_rotation(rotation_list, "d2", rubiksCube_colour);
    add_rotation(rotation_list, "l2", rubiksCube_colour);
    add_rotation(rotation_list, "d2", rubiksCube_colour);
    add_rotation(rotation_list, "D2", rubiksCube_colour);     return;
}

void parity_edges_onDOWN(RotationList* rotation_list, RubiksCube_colour* rubiksCube_colour) {     if ((rubiksCube_colour->faces[LEFT][3][1] == COLOR_ORANGE && rubiksCube_colour->faces[RIGHT][3][1] == COLOR_RED) ||
        (rubiksCube_colour->faces[BACK][3][1] == COLOR_BLUE && rubiksCube_colour->faces[RIGHT][3][1] == COLOR_RED)) {
        parity_solution(rotation_list, rubiksCube_colour);
    }
    else if ((rubiksCube_colour->faces[FRONT][3][1] == COLOR_GREEN && rubiksCube_colour->faces[BACK][3][1] == COLOR_BLUE) ||
        (rubiksCube_colour->faces[FRONT][3][1] == COLOR_GREEN && rubiksCube_colour->faces[RIGHT][3][1] == COLOR_RED)) {
        add_rotation(rotation_list, "D", rubiksCube_colour);
        parity_solution(rotation_list, rubiksCube_colour);
        add_rotation(rotation_list, "D'", rubiksCube_colour);
    }
    else if (rubiksCube_colour->faces[FRONT][3][1] == COLOR_GREEN && rubiksCube_colour->faces[LEFT][3][1] == COLOR_ORANGE) {
        add_rotation(rotation_list, "D2", rubiksCube_colour);
        parity_solution(rotation_list, rubiksCube_colour);
        add_rotation(rotation_list, "D2", rubiksCube_colour);
    }
    else if (rubiksCube_colour->faces[BACK][3][1] == COLOR_BLUE && rubiksCube_colour->faces[LEFT][3][1] == COLOR_ORANGE) {
        add_rotation(rotation_list, "D'", rubiksCube_colour);
        parity_solution(rotation_list, rubiksCube_colour);
        add_rotation(rotation_list, "D", rubiksCube_colour);
    }
    return;
}

void solution_edges_onDOWN(RotationList* rotation_list, RubiksCube_colour* rubiksCube_colour) {     add_rotation(rotation_list, "L", rubiksCube_colour);
    add_rotation(rotation_list, "D2", rubiksCube_colour);
    add_rotation(rotation_list, "L'", rubiksCube_colour);
    add_rotation(rotation_list, "D'", rubiksCube_colour);
    add_rotation(rotation_list, "L", rubiksCube_colour);
    add_rotation(rotation_list, "D'", rubiksCube_colour);
    add_rotation(rotation_list, "L'", rubiksCube_colour);
    add_rotation(rotation_list, "D'", rubiksCube_colour);
    return;
}

bool solved_correct_edges_on_Down(RotationList* rotation_list, RubiksCube_colour* rubiksCube_colour) {
    if (counter_correct_edges_on_Down(rubiksCube_colour) == 4) 
    {
        return false;
    }

    if (counter_correct_edges_on_Down(rubiksCube_colour) == 2) {         parity_edges_onDOWN(rotation_list, rubiksCube_colour);
        return true;
    }
    else if (counter_correct_edges_on_Down(rubiksCube_colour) == 0) {         if (rubiksCube_colour->faces[FRONT][3][1] != COLOR_GREEN || rubiksCube_colour->faces[BACK][3][1] != COLOR_BLUE
            || rubiksCube_colour->faces[LEFT][3][1] != COLOR_ORANGE || rubiksCube_colour->faces[RIGHT][3][1] != COLOR_RED) {
            add_rotation(rotation_list, "D", rubiksCube_colour);
            return true;
        }
    }
    else if (counter_correct_edges_on_Down(rubiksCube_colour) == 1) 
    {
        if (rubiksCube_colour->faces[FRONT][3][1] == COLOR_GREEN) {
            add_rotation(rotation_list, "D", rubiksCube_colour);
            solution_edges_onDOWN(rotation_list, rubiksCube_colour);
            add_rotation(rotation_list, "D'", rubiksCube_colour);
        }
        else {
            solution_edges_onDOWN(rotation_list, rubiksCube_colour);
        }
        return true;
    }

		return false;
}
bool cheak_YEllow_angle(RubiksCube_colour* rubiksCube_colour) {
    return rubiksCube_colour->faces[DOWN][0][0] == COLOR_YELLOW &&
        rubiksCube_colour->faces[DOWN][0][3] == COLOR_YELLOW &&
        rubiksCube_colour->faces[DOWN][3][3] == COLOR_YELLOW &&
        rubiksCube_colour->faces[DOWN][3][0] == COLOR_YELLOW;
}
bool solved_YEllow_angle(RotationList* rotation_list, RubiksCube_colour* rubiksCube_colour) {
    if (cheak_YEllow_angle(rubiksCube_colour)) 
    {

        CubeColor color_down = rubiksCube_colour->faces[FRONT][3][3];         if (color_down == COLOR_RED) {
            add_rotation(rotation_list, "D", rubiksCube_colour);
        }
        else if (color_down == COLOR_ORANGE) {
            add_rotation(rotation_list, "D'", rubiksCube_colour);
        }
        else if (color_down == COLOR_BLUE) {
            add_rotation(rotation_list, "D2", rubiksCube_colour);
        }

        return false;
    }



    if (rubiksCube_colour->faces[FRONT][3][3] == COLOR_YELLOW) {
        add_rotation(rotation_list, "U", rubiksCube_colour);
        add_rotation(rotation_list, "R", rubiksCube_colour);
        add_rotation(rotation_list, "U'", rubiksCube_colour);
        add_rotation(rotation_list, "R'", rubiksCube_colour);
        add_rotation(rotation_list, "U", rubiksCube_colour);
        add_rotation(rotation_list, "R", rubiksCube_colour);
        add_rotation(rotation_list, "U'", rubiksCube_colour);
        add_rotation(rotation_list, "R'", rubiksCube_colour);

    }
    else if (rubiksCube_colour->faces[RIGHT][3][0] == COLOR_YELLOW) {
        add_rotation(rotation_list, "R", rubiksCube_colour);
        add_rotation(rotation_list, "U", rubiksCube_colour);
        add_rotation(rotation_list, "R'", rubiksCube_colour);
        add_rotation(rotation_list, "U'", rubiksCube_colour);
        add_rotation(rotation_list, "R", rubiksCube_colour);
        add_rotation(rotation_list, "U", rubiksCube_colour);
        add_rotation(rotation_list, "R'", rubiksCube_colour);
        add_rotation(rotation_list, "U'", rubiksCube_colour);

    }
    else {
        add_rotation(rotation_list, "D", rubiksCube_colour);
    }
    return true;
}

int cheak_soved_position_angle_onDOWN(RubiksCube_colour* rubiksCube_colour) {     int count = 0;

    if (search__angle(rubiksCube_colour, COLOR_YELLOW, COLOR_GREEN, COLOR_ORANGE) == DFL) { count++; }
    if (search__angle(rubiksCube_colour, COLOR_YELLOW, COLOR_GREEN, COLOR_RED) == DFR) { count++; }
    if (search__angle(rubiksCube_colour, COLOR_YELLOW, COLOR_BLUE, COLOR_RED) == DBR) { count++; }
    if (search__angle(rubiksCube_colour, COLOR_YELLOW, COLOR_BLUE, COLOR_ORANGE) == DBL) { count++; }

    return count;
}

bool if_no_angle(RotationList* rotation_list, RubiksCube_colour* rubiksCube_colour) { 
    if (search__angle(rubiksCube_colour, COLOR_YELLOW, COLOR_GREEN, COLOR_ORANGE) != DFL &&
        search__angle(rubiksCube_colour, COLOR_YELLOW, COLOR_GREEN, COLOR_RED) != DFR &&
        search__angle(rubiksCube_colour, COLOR_YELLOW, COLOR_BLUE, COLOR_RED) != DBR &&
        search__angle(rubiksCube_colour, COLOR_YELLOW, COLOR_BLUE, COLOR_ORANGE) != DBL) {
        add_rotation(rotation_list, "L", rubiksCube_colour);
        add_rotation(rotation_list, "D'", rubiksCube_colour);
        add_rotation(rotation_list, "R'", rubiksCube_colour);
        add_rotation(rotation_list, "D", rubiksCube_colour);
        add_rotation(rotation_list, "L'", rubiksCube_colour);
        add_rotation(rotation_list, "D'", rubiksCube_colour);
        add_rotation(rotation_list, "R", rubiksCube_colour);
        add_rotation(rotation_list, "D", rubiksCube_colour);
        return true;
    }
    else {
        return false;
    }


}

void sollution_position_angle_onDOWN(RotationList* rotation_list, RubiksCube_colour* rubiksCube_colour, int flag_control_angles) {
        switch (flag_control_angles)
    {
    case DFL:
        add_rotation(rotation_list, "D", rubiksCube_colour);
        add_rotation(rotation_list, "L", rubiksCube_colour);
        add_rotation(rotation_list, "D'", rubiksCube_colour);
        add_rotation(rotation_list, "R'", rubiksCube_colour);
        add_rotation(rotation_list, "D", rubiksCube_colour);
        add_rotation(rotation_list, "L'", rubiksCube_colour);
        add_rotation(rotation_list, "D'", rubiksCube_colour);
        add_rotation(rotation_list, "R", rubiksCube_colour);
        break;
    case DFR:
        add_rotation(rotation_list, "D", rubiksCube_colour);
        add_rotation(rotation_list, "F", rubiksCube_colour);
        add_rotation(rotation_list, "D'", rubiksCube_colour);
        add_rotation(rotation_list, "B'", rubiksCube_colour);
        add_rotation(rotation_list, "D", rubiksCube_colour);
        add_rotation(rotation_list, "F'", rubiksCube_colour);
        add_rotation(rotation_list, "D'", rubiksCube_colour);
        add_rotation(rotation_list, "B", rubiksCube_colour);
        break;
    case DBR:
        add_rotation(rotation_list, "D", rubiksCube_colour);
        add_rotation(rotation_list, "R", rubiksCube_colour);
        add_rotation(rotation_list, "D'", rubiksCube_colour);
        add_rotation(rotation_list, "L'", rubiksCube_colour);
        add_rotation(rotation_list, "D", rubiksCube_colour);
        add_rotation(rotation_list, "R'", rubiksCube_colour);
        add_rotation(rotation_list, "D'", rubiksCube_colour);
        add_rotation(rotation_list, "L", rubiksCube_colour);
        break;
    case DBL:
        add_rotation(rotation_list, "D", rubiksCube_colour);
        add_rotation(rotation_list, "B", rubiksCube_colour);
        add_rotation(rotation_list, "D'", rubiksCube_colour);
        add_rotation(rotation_list, "F'", rubiksCube_colour);
        add_rotation(rotation_list, "D", rubiksCube_colour);
        add_rotation(rotation_list, "B'", rubiksCube_colour);
        add_rotation(rotation_list, "D'", rubiksCube_colour);
        add_rotation(rotation_list, "F", rubiksCube_colour);
        break;
    }

}

void  sollution_PLL_parity(RotationList* rotation_list, RubiksCube_colour* rubiksCube_colour) { 
    if (search__angle(rubiksCube_colour, COLOR_YELLOW, COLOR_GREEN, COLOR_ORANGE) != DFL && (search__angle(rubiksCube_colour, COLOR_YELLOW, COLOR_BLUE, COLOR_RED) != DBR
        || search__angle(rubiksCube_colour, COLOR_YELLOW, COLOR_BLUE, COLOR_ORANGE) != DBL)) {
        add_rotation(rotation_list, "f2", rubiksCube_colour);         add_rotation(rotation_list, "D2", rubiksCube_colour);
        add_rotation(rotation_list, "f2", rubiksCube_colour);
        add_rotation(rotation_list, "D2", rubiksCube_colour);
        add_rotation(rotation_list, "d2", rubiksCube_colour);
        add_rotation(rotation_list, "f2", rubiksCube_colour);
        add_rotation(rotation_list, "D2", rubiksCube_colour);
        add_rotation(rotation_list, "d2", rubiksCube_colour);
        add_rotation(rotation_list, "F", rubiksCube_colour);
        add_rotation(rotation_list, "D", rubiksCube_colour);
        add_rotation(rotation_list, "F'", rubiksCube_colour);
        add_rotation(rotation_list, "D'", rubiksCube_colour);
        add_rotation(rotation_list, "F'", rubiksCube_colour);
        add_rotation(rotation_list, "R", rubiksCube_colour);
        add_rotation(rotation_list, "F2", rubiksCube_colour);
        add_rotation(rotation_list, "D'", rubiksCube_colour);
        add_rotation(rotation_list, "F'", rubiksCube_colour);
        add_rotation(rotation_list, "D'", rubiksCube_colour);
        add_rotation(rotation_list, "F", rubiksCube_colour);
        add_rotation(rotation_list, "D", rubiksCube_colour);
        add_rotation(rotation_list, "F'", rubiksCube_colour);
        add_rotation(rotation_list, "R'", rubiksCube_colour);

    }
    else if (search__angle(rubiksCube_colour, COLOR_YELLOW, COLOR_GREEN, COLOR_ORANGE) != DFL && (search__angle(rubiksCube_colour, COLOR_YELLOW, COLOR_GREEN, COLOR_RED) != DFR ||
        search__angle(rubiksCube_colour, COLOR_YELLOW, COLOR_BLUE, COLOR_RED) != DBR)) {
        add_rotation(rotation_list, "l2", rubiksCube_colour);         add_rotation(rotation_list, "D2", rubiksCube_colour);
        add_rotation(rotation_list, "l2", rubiksCube_colour);
        add_rotation(rotation_list, "D2", rubiksCube_colour);
        add_rotation(rotation_list, "d2", rubiksCube_colour);
        add_rotation(rotation_list, "l2", rubiksCube_colour);
        add_rotation(rotation_list, "D2", rubiksCube_colour);
        add_rotation(rotation_list, "d2", rubiksCube_colour);
        add_rotation(rotation_list, "L", rubiksCube_colour);
        add_rotation(rotation_list, "D", rubiksCube_colour);
        add_rotation(rotation_list, "L'", rubiksCube_colour);
        add_rotation(rotation_list, "D'", rubiksCube_colour);
        add_rotation(rotation_list, "L'", rubiksCube_colour);
        add_rotation(rotation_list, "F", rubiksCube_colour);
        add_rotation(rotation_list, "L2", rubiksCube_colour);
        add_rotation(rotation_list, "D'", rubiksCube_colour);
        add_rotation(rotation_list, "L'", rubiksCube_colour);
        add_rotation(rotation_list, "D'", rubiksCube_colour);
        add_rotation(rotation_list, "L", rubiksCube_colour);
        add_rotation(rotation_list, "D", rubiksCube_colour);
        add_rotation(rotation_list, "L'", rubiksCube_colour);
        add_rotation(rotation_list, "F'", rubiksCube_colour);
    }
    else if (search__angle(rubiksCube_colour, COLOR_YELLOW, COLOR_BLUE, COLOR_ORANGE) != DBL && (search__angle(rubiksCube_colour, COLOR_YELLOW, COLOR_GREEN, COLOR_ORANGE) != DFL
        || search__angle(rubiksCube_colour, COLOR_YELLOW, COLOR_GREEN, COLOR_RED) != DFR)) {
        add_rotation(rotation_list, "b2", rubiksCube_colour);         add_rotation(rotation_list, "D2", rubiksCube_colour);
        add_rotation(rotation_list, "b2", rubiksCube_colour);
        add_rotation(rotation_list, "D2", rubiksCube_colour);
        add_rotation(rotation_list, "d2", rubiksCube_colour);
        add_rotation(rotation_list, "b2", rubiksCube_colour);
        add_rotation(rotation_list, "D2", rubiksCube_colour);
        add_rotation(rotation_list, "d2", rubiksCube_colour);
        add_rotation(rotation_list, "B", rubiksCube_colour);
        add_rotation(rotation_list, "D", rubiksCube_colour);
        add_rotation(rotation_list, "B'", rubiksCube_colour);
        add_rotation(rotation_list, "D'", rubiksCube_colour);
        add_rotation(rotation_list, "B'", rubiksCube_colour);
        add_rotation(rotation_list, "L", rubiksCube_colour);
        add_rotation(rotation_list, "B2", rubiksCube_colour);
        add_rotation(rotation_list, "D'", rubiksCube_colour);
        add_rotation(rotation_list, "B'", rubiksCube_colour);
        add_rotation(rotation_list, "D'", rubiksCube_colour);
        add_rotation(rotation_list, "B", rubiksCube_colour);
        add_rotation(rotation_list, "D", rubiksCube_colour);
        add_rotation(rotation_list, "B'", rubiksCube_colour);
        add_rotation(rotation_list, "L'", rubiksCube_colour);
    }
    else if (search__angle(rubiksCube_colour, COLOR_YELLOW, COLOR_BLUE, COLOR_RED) != DBR && (search__angle(rubiksCube_colour, COLOR_YELLOW, COLOR_BLUE, COLOR_ORANGE) != DBL ||
        search__angle(rubiksCube_colour, COLOR_YELLOW, COLOR_GREEN, COLOR_ORANGE) != DFL)) {
        add_rotation(rotation_list, "r2", rubiksCube_colour);         add_rotation(rotation_list, "D2", rubiksCube_colour);
        add_rotation(rotation_list, "r2", rubiksCube_colour);
        add_rotation(rotation_list, "D2", rubiksCube_colour);
        add_rotation(rotation_list, "d2", rubiksCube_colour);
        add_rotation(rotation_list, "r2", rubiksCube_colour);
        add_rotation(rotation_list, "D2", rubiksCube_colour);
        add_rotation(rotation_list, "d2", rubiksCube_colour);
        add_rotation(rotation_list, "R", rubiksCube_colour);
        add_rotation(rotation_list, "D", rubiksCube_colour);
        add_rotation(rotation_list, "R'", rubiksCube_colour);
        add_rotation(rotation_list, "D'", rubiksCube_colour);
        add_rotation(rotation_list, "R'", rubiksCube_colour);
        add_rotation(rotation_list, "B", rubiksCube_colour);
        add_rotation(rotation_list, "R2", rubiksCube_colour);
        add_rotation(rotation_list, "D'", rubiksCube_colour);
        add_rotation(rotation_list, "R'", rubiksCube_colour);
        add_rotation(rotation_list, "D'", rubiksCube_colour);
        add_rotation(rotation_list, "R", rubiksCube_colour);
        add_rotation(rotation_list, "D", rubiksCube_colour);
        add_rotation(rotation_list, "R'", rubiksCube_colour);
        add_rotation(rotation_list, "B'", rubiksCube_colour);
    }

    return;
}

bool soved_position_angle_onDOWN(RotationList* rotation_list, RubiksCube_colour* rubiksCube_colour) {
    if (cheak_soved_position_angle_onDOWN(rubiksCube_colour) == 4) { return false; }
    static int count = 0;    if (if_no_angle(rotation_list, rubiksCube_colour)) { return true; } 
    if (cheak_soved_position_angle_onDOWN(rubiksCube_colour) == 2) {
        sollution_PLL_parity(rotation_list, rubiksCube_colour);

    }

    static int flag_control_angles = 0;    if (search__angle(rubiksCube_colour, COLOR_YELLOW, COLOR_GREEN, COLOR_ORANGE) == DFL) { flag_control_angles = DFL; }
    else if (search__angle(rubiksCube_colour, COLOR_YELLOW, COLOR_GREEN, COLOR_RED) == DFR) { flag_control_angles = DFR; }
    else if (search__angle(rubiksCube_colour, COLOR_YELLOW, COLOR_BLUE, COLOR_RED) == DBR) { flag_control_angles = DBR; }
    else if (search__angle(rubiksCube_colour, COLOR_YELLOW, COLOR_BLUE, COLOR_ORANGE) == DBL) { flag_control_angles = DBL; }
    else { return false; }

    sollution_position_angle_onDOWN(rotation_list, rubiksCube_colour, flag_control_angles);
    count++;
    return true;
}