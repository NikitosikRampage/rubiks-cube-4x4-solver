#include"rubik_rotations_2D.h"
void rotate_face_clockwise(CubeColor face[4][4]) {
    CubeColor temp[4][4];
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            temp[i][j] = face[4 - 1 - j][i];
        }
    }
    memcpy(face, temp, sizeof(temp));
}
void rotate_face_counter_clockwise(CubeColor face[4][4]) {
    CubeColor temp[4][4];
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            temp[i][j] = face[j][4 - 1 - i];
        }
    }
    memcpy(face, temp, sizeof(temp));
}
void apply_rotate_R(RubiksCube_colour* cube) 
{
    rotate_face_clockwise(cube->faces[RIGHT]);
    CubeColor temp[4];
    for (int i = 0; i < 4; i++) {
        temp[i] = cube->faces[UP][i][3];
        cube->faces[UP][i][3] = cube->faces[FRONT][i][3];
        cube->faces[FRONT][i][3] = cube->faces[DOWN][i][3];
        cube->faces[DOWN][i][3] = cube->faces[BACK][3 - i][0];
        cube->faces[BACK][3 - i][0] = temp[i];
    }
}
void apply_rotate_Rb(RubiksCube_colour* cube) 
{
    rotate_face_counter_clockwise(cube->faces[RIGHT]);
    CubeColor temp[4];
    for (int i = 0; i < 4; i++) {
        temp[i] = cube->faces[UP][i][3];
        cube->faces[UP][i][3] = cube->faces[BACK][3 - i][0];
        cube->faces[BACK][3 - i][0] = cube->faces[DOWN][i][3];
        cube->faces[DOWN][i][3] = cube->faces[FRONT][i][3];
        cube->faces[FRONT][i][3] = temp[i];
    }
}
void apply_rotate_R2(RubiksCube_colour* cube) 
{
    apply_rotate_R(cube);
    apply_rotate_R(cube);
}
void apply_rotate_r(RubiksCube_colour* cube) 
{
    CubeColor temp[4];
    for (int i = 0; i < 4; i++) {
        temp[i] = cube->faces[UP][i][2];
        cube->faces[UP][i][2] = cube->faces[FRONT][i][2];
        cube->faces[FRONT][i][2] = cube->faces[DOWN][i][2];
        cube->faces[DOWN][i][2] = cube->faces[BACK][3 - i][1];
        cube->faces[BACK][3 - i][1] = temp[i];
    }
}
void apply_rotate_rb(RubiksCube_colour* cube) 
{
    CubeColor temp[4];
    for (int i = 0; i < 4; i++) {
        temp[i] = cube->faces[UP][i][2];
        cube->faces[UP][i][2] = cube->faces[BACK][3 - i][1];
        cube->faces[BACK][3 - i][1] = cube->faces[DOWN][i][2];
        cube->faces[DOWN][i][2] = cube->faces[FRONT][i][2];
        cube->faces[FRONT][i][2] = temp[i];
    }
}
void apply_rotate_r2(RubiksCube_colour* cube) 
{
    apply_rotate_r(cube);
    apply_rotate_r(cube);
}
void apply_rotate_L(RubiksCube_colour* cube) 
{
    rotate_face_clockwise(cube->faces[LEFT]);
    CubeColor temp[4];
    for (int i = 0; i < 4; i++) {
        temp[i] = cube->faces[UP][i][0];
        cube->faces[UP][i][0] = cube->faces[BACK][3 - i][3];
        cube->faces[BACK][3 - i][3] = cube->faces[DOWN][i][0];
        cube->faces[DOWN][i][0] = cube->faces[FRONT][i][0];
        cube->faces[FRONT][i][0] = temp[i];
    }
}
void apply_rotate_Lb(RubiksCube_colour* cube) 
{
    rotate_face_counter_clockwise(cube->faces[LEFT]);
    CubeColor temp[4];
    for (int i = 0; i < 4; i++) {
        temp[i] = cube->faces[UP][i][0];
        cube->faces[UP][i][0] = cube->faces[FRONT][i][0];
        cube->faces[FRONT][i][0] = cube->faces[DOWN][i][0];
        cube->faces[DOWN][i][0] = cube->faces[BACK][3 - i][3];
        cube->faces[BACK][3 - i][3] = temp[i];
    }
}
void apply_rotate_L2(RubiksCube_colour* cube) 
{
    apply_rotate_L(cube);
    apply_rotate_L(cube);
}
void apply_rotate_l(RubiksCube_colour* cube) 
{
    CubeColor temp[4];
    for (int i = 0; i < 4; i++) {
        temp[i] = cube->faces[UP][i][1];
        cube->faces[UP][i][1] = cube->faces[BACK][3 - i][2];
        cube->faces[BACK][3 - i][2] = cube->faces[DOWN][i][1];
        cube->faces[DOWN][i][1] = cube->faces[FRONT][i][1];
        cube->faces[FRONT][i][1] = temp[i];
    }
}
void apply_rotate_lb(RubiksCube_colour* cube) 
{
    CubeColor temp[4];
    for (int i = 0; i < 4; i++) {
        temp[i] = cube->faces[UP][i][1];
        cube->faces[UP][i][1] = cube->faces[FRONT][i][1];
        cube->faces[FRONT][i][1] = cube->faces[DOWN][i][1];
        cube->faces[DOWN][i][1] = cube->faces[BACK][3 - i][2];
        cube->faces[BACK][3 - i][2] = temp[i];
    }
}
void apply_rotate_l2(RubiksCube_colour* cube) 
{
    apply_rotate_l(cube);
    apply_rotate_l(cube);
}
void apply_rotate_U(RubiksCube_colour* cube) 
{
    rotate_face_clockwise(cube->faces[UP]);
    CubeColor temp[4];
    for (int i = 0; i < 4; i++) {
        temp[i] = cube->faces[FRONT][0][i];
        cube->faces[FRONT][0][i] = cube->faces[RIGHT][0][i];
        cube->faces[RIGHT][0][i] = cube->faces[BACK][0][i];
        cube->faces[BACK][0][i] = cube->faces[LEFT][0][i];
        cube->faces[LEFT][0][i] = temp[i];
    }
}
void apply_rotate_Ub(RubiksCube_colour* cube) 
{
    rotate_face_counter_clockwise(cube->faces[UP]);
    CubeColor temp[4];
    for (int i = 0; i < 4; i++) {
        temp[i] = cube->faces[FRONT][0][i];
        cube->faces[FRONT][0][i] = cube->faces[LEFT][0][i];
        cube->faces[LEFT][0][i] = cube->faces[BACK][0][i];
        cube->faces[BACK][0][i] = cube->faces[RIGHT][0][i];
        cube->faces[RIGHT][0][i] = temp[i];
    }
}
void apply_rotate_U2(RubiksCube_colour* cube) 
{
    apply_rotate_U(cube);
    apply_rotate_U(cube);
}
void apply_rotate_u(RubiksCube_colour* cube) 
{
    CubeColor temp[4];
    for (int i = 0; i < 4; i++) {
        temp[i] = cube->faces[FRONT][1][i];
        cube->faces[FRONT][1][i] = cube->faces[RIGHT][1][i];
        cube->faces[RIGHT][1][i] = cube->faces[BACK][1][i];
        cube->faces[BACK][1][i] = cube->faces[LEFT][1][i];
        cube->faces[LEFT][1][i] = temp[i];
    }
}
void apply_rotate_ub(RubiksCube_colour* cube)
{
    CubeColor temp[4];
    for (int i = 0; i < 4; i++) {
        temp[i] = cube->faces[FRONT][1][i];
        cube->faces[FRONT][1][i] = cube->faces[LEFT][1][i];
        cube->faces[LEFT][1][i] = cube->faces[BACK][1][i];
        cube->faces[BACK][1][i] = cube->faces[RIGHT][1][i];
        cube->faces[RIGHT][1][i] = temp[i];
    }
}
void apply_rotate_u2(RubiksCube_colour* cube) 
{
    apply_rotate_u(cube);
    apply_rotate_u(cube);
}
void apply_rotate_D(RubiksCube_colour* cube) 
{
    rotate_face_clockwise(cube->faces[DOWN]);
    CubeColor temp[4];
    for (int i = 0; i < 4; i++) {
        temp[i] = cube->faces[FRONT][3][i];
        cube->faces[FRONT][3][i] = cube->faces[LEFT][3][i];
        cube->faces[LEFT][3][i] = cube->faces[BACK][3][i];
        cube->faces[BACK][3][i] = cube->faces[RIGHT][3][i];
        cube->faces[RIGHT][3][i] = temp[i];
    }
}
void apply_rotate_Db(RubiksCube_colour* cube) 
{
    rotate_face_counter_clockwise(cube->faces[DOWN]);
    CubeColor temp[4];
    for (int i = 0; i < 4; i++) {
        temp[i] = cube->faces[FRONT][3][i];
        cube->faces[FRONT][3][i] = cube->faces[RIGHT][3][i];
        cube->faces[RIGHT][3][i] = cube->faces[BACK][3][i];
        cube->faces[BACK][3][i] = cube->faces[LEFT][3][i];
        cube->faces[LEFT][3][i] = temp[i];
    }
}
void apply_rotate_D2(RubiksCube_colour* cube) 
{
    apply_rotate_D(cube);
    apply_rotate_D(cube);
}
void apply_rotate_d(RubiksCube_colour* cube)
{
    CubeColor temp[4];
    for (int i = 0; i < 4; i++) {
        temp[i] = cube->faces[FRONT][2][i];
        cube->faces[FRONT][2][i] = cube->faces[LEFT][2][i];
        cube->faces[LEFT][2][i] = cube->faces[BACK][2][i];
        cube->faces[BACK][2][i] = cube->faces[RIGHT][2][i];
        cube->faces[RIGHT][2][i] = temp[i];
    }
}
void apply_rotate_db(RubiksCube_colour* cube) 
{
    CubeColor temp[4];
    for (int i = 0; i < 4; i++) {
        temp[i] = cube->faces[FRONT][2][i];
        cube->faces[FRONT][2][i] = cube->faces[RIGHT][2][i];
        cube->faces[RIGHT][2][i] = cube->faces[BACK][2][i];
        cube->faces[BACK][2][i] = cube->faces[LEFT][2][i];
        cube->faces[LEFT][2][i] = temp[i];
    }
}
void apply_rotate_d2(RubiksCube_colour* cube) {
    apply_rotate_d(cube);
    apply_rotate_d(cube);
}
void apply_rotate_F(RubiksCube_colour* cube) 
{
    rotate_face_clockwise(cube->faces[FRONT]);
    CubeColor temp[4];
    for (int i = 0; i < 4; i++) {
        temp[i] = cube->faces[UP][3][i];
        cube->faces[UP][3][i] = cube->faces[LEFT][3 - i][3];
        cube->faces[LEFT][3 - i][3] = cube->faces[DOWN][0][3 - i];
        cube->faces[DOWN][0][3 - i] = cube->faces[RIGHT][i][0];
        cube->faces[RIGHT][i][0] = temp[i];
    }
}
void apply_rotate_Fb(RubiksCube_colour* cube) 
{
    rotate_face_counter_clockwise(cube->faces[FRONT]);
    CubeColor temp[4];
    for (int i = 0; i < 4; i++) {
        temp[i] = cube->faces[UP][3][i];
        cube->faces[UP][3][i] = cube->faces[RIGHT][i][0];
        cube->faces[RIGHT][i][0] = cube->faces[DOWN][0][3 - i];
        cube->faces[DOWN][0][3 - i] = cube->faces[LEFT][3 - i][3];
        cube->faces[LEFT][3 - i][3] = temp[i];
    }
}
void apply_rotate_F2(RubiksCube_colour* cube) {
    apply_rotate_F(cube);
    apply_rotate_F(cube);
}
void apply_rotate_f(RubiksCube_colour* cube) {
    CubeColor temp[4];
    for (int i = 0; i < 4; i++) {
        temp[i] = cube->faces[UP][2][i];
        cube->faces[UP][2][i] = cube->faces[LEFT][3 - i][2];
        cube->faces[LEFT][3 - i][2] = cube->faces[DOWN][1][3 - i];
        cube->faces[DOWN][1][3 - i] = cube->faces[RIGHT][i][1];
        cube->faces[RIGHT][i][1] = temp[i];
    }
}
void apply_rotate_fb(RubiksCube_colour* cube) {
    CubeColor temp[4];
    for (int i = 0; i < 4; i++) {
        temp[i] = cube->faces[UP][2][i];
        cube->faces[UP][2][i] = cube->faces[RIGHT][i][1];
        cube->faces[RIGHT][i][1] = cube->faces[DOWN][1][3 - i];
        cube->faces[DOWN][1][3 - i] = cube->faces[LEFT][3 - i][2];
        cube->faces[LEFT][3 - i][2] = temp[i];
    }
}
void apply_rotate_f2(RubiksCube_colour* cube) {
    apply_rotate_f(cube);
    apply_rotate_f(cube);
}
void apply_rotate_B(RubiksCube_colour* cube) 
{
    rotate_face_clockwise(cube->faces[BACK]);
    CubeColor temp[4];
    for (int i = 0; i < 4; i++) {
        temp[i] = cube->faces[UP][0][i];
        cube->faces[UP][0][i] = cube->faces[RIGHT][i][3];
        cube->faces[RIGHT][i][3] = cube->faces[DOWN][3][3 - i];
        cube->faces[DOWN][3][3 - i] = cube->faces[LEFT][3 - i][0];
        cube->faces[LEFT][3 - i][0] = temp[i];
    }
}
void apply_rotate_Bb(RubiksCube_colour* cube) 
{
    rotate_face_counter_clockwise(cube->faces[BACK]);
    CubeColor temp[4];
    for (int i = 0; i < 4; i++) {
        temp[i] = cube->faces[UP][0][i];
        cube->faces[UP][0][i] = cube->faces[LEFT][3 - i][0];
        cube->faces[LEFT][3 - i][0] = cube->faces[DOWN][3][3 - i];
        cube->faces[DOWN][3][3 - i] = cube->faces[RIGHT][i][3];
        cube->faces[RIGHT][i][3] = temp[i];
    }
}
void apply_rotate_B2(RubiksCube_colour* cube) {
    apply_rotate_B(cube);
    apply_rotate_B(cube);
}
void apply_rotate_b(RubiksCube_colour* cube) {
    CubeColor temp[4];
    for (int i = 0; i < 4; i++) {
        temp[i] = cube->faces[UP][1][i];
        cube->faces[UP][1][i] = cube->faces[RIGHT][i][2];
        cube->faces[RIGHT][i][2] = cube->faces[DOWN][2][3 - i];
        cube->faces[DOWN][2][3 - i] = cube->faces[LEFT][3 - i][1];
        cube->faces[LEFT][3 - i][1] = temp[i];
    }
}
void apply_rotate_bb(RubiksCube_colour* cube) {
    CubeColor temp[4];
    for (int i = 0; i < 4; i++) {
        temp[i] = cube->faces[UP][1][i];
        cube->faces[UP][1][i] = cube->faces[LEFT][3 - i][1];
        cube->faces[LEFT][3 - i][1] = cube->faces[DOWN][2][3 - i];
        cube->faces[DOWN][2][3 - i] = cube->faces[RIGHT][i][2];
        cube->faces[RIGHT][i][2] = temp[i];
    }
}
void apply_rotate_b2(RubiksCube_colour* cube) {
    apply_rotate_b(cube);
    apply_rotate_b(cube);
}
void apply_rotation_by_name(RubiksCube_colour* cube, const char* rotation_name) {
    if (strcmp(rotation_name, "R") == 0) apply_rotate_R(cube);
    else if (strcmp(rotation_name, "R'") == 0) apply_rotate_Rb(cube);
    else if (strcmp(rotation_name, "R2") == 0) apply_rotate_R2(cube);
    else if (strcmp(rotation_name, "r") == 0) apply_rotate_r(cube);
    else if (strcmp(rotation_name, "r'") == 0) apply_rotate_rb(cube);
    else if (strcmp(rotation_name, "r2") == 0) apply_rotate_r2(cube);
    else if (strcmp(rotation_name, "L") == 0) apply_rotate_L(cube);
    else if (strcmp(rotation_name, "L'") == 0) apply_rotate_Lb(cube);
    else if (strcmp(rotation_name, "L2") == 0) apply_rotate_L2(cube);
    else if (strcmp(rotation_name, "l") == 0) apply_rotate_l(cube);
    else if (strcmp(rotation_name, "l'") == 0) apply_rotate_lb(cube);
    else if (strcmp(rotation_name, "l2") == 0) apply_rotate_l2(cube);
    else if (strcmp(rotation_name, "U") == 0) apply_rotate_U(cube);
    else if (strcmp(rotation_name, "U'") == 0) apply_rotate_Ub(cube);
    else if (strcmp(rotation_name, "U2") == 0) apply_rotate_U2(cube);
    else if (strcmp(rotation_name, "u") == 0) apply_rotate_u(cube);
    else if (strcmp(rotation_name, "u'") == 0) apply_rotate_ub(cube);
    else if (strcmp(rotation_name, "u2") == 0) apply_rotate_u2(cube);
    else if (strcmp(rotation_name, "D") == 0) apply_rotate_D(cube);
    else if (strcmp(rotation_name, "D'") == 0) apply_rotate_Db(cube);
    else if (strcmp(rotation_name, "D2") == 0) apply_rotate_D2(cube);
    else if (strcmp(rotation_name, "d") == 0) apply_rotate_d(cube);
    else if (strcmp(rotation_name, "d'") == 0) apply_rotate_db(cube);
    else if (strcmp(rotation_name, "d2") == 0) apply_rotate_d2(cube);
    else if (strcmp(rotation_name, "F") == 0) apply_rotate_F(cube);
    else if (strcmp(rotation_name, "F'") == 0) apply_rotate_Fb(cube);
    else if (strcmp(rotation_name, "F2") == 0) apply_rotate_F2(cube);
    else if (strcmp(rotation_name, "f") == 0) apply_rotate_f(cube);
    else if (strcmp(rotation_name, "f'") == 0) apply_rotate_fb(cube);
    else if (strcmp(rotation_name, "f2") == 0) apply_rotate_f2(cube);
    else if (strcmp(rotation_name, "B") == 0) apply_rotate_B(cube);
    else if (strcmp(rotation_name, "B'") == 0) apply_rotate_Bb(cube);
    else if (strcmp(rotation_name, "B2") == 0) apply_rotate_B2(cube);
    else if (strcmp(rotation_name, "b") == 0) apply_rotate_b(cube);
    else if (strcmp(rotation_name, "b'") == 0) apply_rotate_bb(cube);
    else if (strcmp(rotation_name, "b2") == 0) apply_rotate_b2(cube);
}
