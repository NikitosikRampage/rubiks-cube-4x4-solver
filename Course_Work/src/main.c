#define _CRT_SECURE_NO_WARNINGS
#include <stdlib.h>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <cglm/cglm.h>
#include <math.h>
#include <stdbool.h>
#include <string.h>
#include <time.h>
#include <stdio.h>
#include <ft2build.h>
#include FT_FREETYPE_H
#include "cube_rotate_model.h"
#include "rubik_rotations_3D.h"
#include "rubik_rotations_2D.h"
#include "rotation_list.h"
#include "rubik_types.h"
#include "solved_center.h"
#include "solved_edges.h"
#include "solved_3x3.h"
#include "render_text.h"
#include "button.h"
#include "save_load.h"
#define CUBES_COUNT 64


unsigned int draw_Cube(GLFWwindow* window, individual_cube_color* Squares, TextRenderData* text_data, RotationList* rotation_list);

void get_reverse_rotation_name(const char* rotation_name, char* reverse_name) {
    size_t len = strlen(rotation_name);

    if (len == 1) {
        reverse_name[0] = rotation_name[0]; 
        reverse_name[1] = '\'';             
        reverse_name[2] = '\0';          
    }
    else if (len == 2 && rotation_name[1] == '\'') {
        reverse_name[0] = rotation_name[0];
        reverse_name[1] = '\0';
    }
    else if (len == 2 && rotation_name[1] == '2') {
        reverse_name[0] = rotation_name[0]; 
        reverse_name[1] = '2';
        reverse_name[2] = '\0';
    }
    else {
        reverse_name[0] = rotation_name[0];
        reverse_name[1] = (len > 1) ? rotation_name[1] : '\0';
        reverse_name[2] = '\0';
    }
}

void print_rubiks_cube(const RubiksCube_colour* rubiksCube_colour) {
    const char* face_names[6] = { "B (Back)","F (Front)","L (Left)", "R (Right)","U (Up)", "D (Down)" };
    const char* color_names[COLOR_COUNT] = { "W", "Y", "G", "B", "R", "O", "Grey" };

    for (int face = 0; face < 6; face++) {
        printf("\nFace %s:\n", face_names[face]);
        for (int row = 0; row < 4; row++) {
            for (int col = 0; col < 4; col++) {
                printf("%s ", color_names[rubiksCube_colour->faces[face][row][col]]);
            }
            printf("\n");
        }
    }
}





void solved_all_Cube(RotationList* rotation_list, RubiksCube_colour* rubiksCube_colour) { 
    while (generate_next_white_center_move(rotation_list, rubiksCube_colour)) {
    }
    while (generate_next_Yellow_center_move(rotation_list, rubiksCube_colour)) {
    }
    while (generate_next_GREEN_center_move(rotation_list, rubiksCube_colour)) {
    }
    while (generate_next_BLUE_center_move(rotation_list, rubiksCube_colour)) {
    }
    while (generate_next_ORANGE_center_move(rotation_list, rubiksCube_colour)) {
    }
    while (operation_edges(rotation_list, rubiksCube_colour)) {
    }
    while (solved_white_cross(rotation_list, rubiksCube_colour)) {
    }
    solved_UP(rotation_list, rubiksCube_colour);
    while (solved_middle_layer(rotation_list, rubiksCube_colour)) {
    }
    while (solved_Yellow_cross(rotation_list, rubiksCube_colour)) {
    }
    while (solved_correct_edges_on_Down(rotation_list, rubiksCube_colour)) {
    }
    while (soved_position_angle_onDOWN(rotation_list, rubiksCube_colour)) {
    }
    while (solved_YEllow_angle(rotation_list, rubiksCube_colour)) {
    }
}

void update_active_index(RotationList* rotation_list, int* selected_index) {
    if (rotation_list->current == NULL) {
        rotation_list->active_index = 0; 
    }
    else {
        int index = 1;
        RotationNode* node = rotation_list->head;
        while (node != rotation_list->current && node != NULL) {
            node = node->next;
            index++;
        }
        rotation_list->active_index = index;
    }
}
void key_rotate(
    individual_cube_color* Cube,
    float* angleX, float* angleY,
    GLFWwindow* window,
    float* type_Angel, float* type,
    float* rotationAngle,
    bool* isRotatingY, bool* isRotatingX, bool* isRotatingZ,
    float* targetAngle,
    RubiksCube_colour* rubiksCube_colour,
    RotationList* rotation_list,
    int* selected_index,
    bool* selection_after_pause,
    int* stopped_index,
    bool* is_fully_assembled     
) {
    const float rotationSpeed = 0.2f;
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) {
        *angleX += rotationSpeed;
    }
    else if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) {
        *angleX -= rotationSpeed;
    }
    else if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) {
        *angleY += rotationSpeed;
    }
    else if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) {
        *angleY -= rotationSpeed;
    }


    static int prev_right = GLFW_RELEASE, prev_left = GLFW_RELEASE;
    int cur_right = glfwGetKey(window, GLFW_KEY_RIGHT);
    int cur_left = glfwGetKey(window, GLFW_KEY_LEFT);

    if (!*isRotatingY && !*isRotatingX && !*isRotatingZ) {
        if (cur_right == GLFW_PRESS && prev_right == GLFW_RELEASE) {
            if (rotation_list->current) {
                execute_rotation_by_name(
                    Cube, rubiksCube_colour,
                    type_Angel, rotationAngle,
                    isRotatingX, isRotatingY, isRotatingZ,
                    type, targetAngle,
                    rotation_list->current->rotation_name
                );

                RotationNode* next = rotation_list->current->next;
                rotation_list->current = next;

                update_active_index(rotation_list, selected_index);

                *selection_after_pause = true;
                *stopped_index = -1;

                if (next == NULL) {
                    *is_fully_assembled = true;
                }
                else {
                    *is_fully_assembled = false;
                }
            }

        }
        else if (cur_left == GLFW_PRESS && prev_left == GLFW_RELEASE) {
            if (!rotation_list->current && rotation_list->tail) {
                rotation_list->current = rotation_list->tail;
                char rev[4];
                get_reverse_rotation_name(
                    rotation_list->current->rotation_name, rev
                );
                execute_rotation_by_name(
                    Cube, rubiksCube_colour,
                    type_Angel, rotationAngle,
                    isRotatingX, isRotatingY, isRotatingZ,
                    type, targetAngle,
                    rev
                );
                update_active_index(rotation_list, selected_index);
                *selection_after_pause = true;
                *stopped_index = -1;
                *is_fully_assembled = false;
            }
            else if (rotation_list->current && rotation_list->current->prev) {
                char rev[4];
                get_reverse_rotation_name(
                    rotation_list->current->prev->rotation_name, rev
                );
                execute_rotation_by_name(
                    Cube, rubiksCube_colour,
                    type_Angel, rotationAngle,
                    isRotatingX, isRotatingY, isRotatingZ,
                    type, targetAngle,
                    rev
                );
                rotation_list->current = rotation_list->current->prev;
                update_active_index(rotation_list, selected_index);
                *selection_after_pause = true;
                *stopped_index = -1;
                *is_fully_assembled = false; 
            }
        }
    }

    prev_right = cur_right;
    prev_left = cur_left;
}




void updateRotation(individual_cube_color* Cube, float* type_Angel, bool* isRotatingY, float* rotationAngle,
    bool* isRotatingX, float* type, bool* isRotatingZ, float* targetAngle,
    RubiksCube_colour* rubiksCube_colour, RotationList* rotation_list) {
    const float rotationStep = *type_Angel;
    float targetAngle_minus = *targetAngle * (-1.0f);
    if (*isRotatingY) {
        *rotationAngle += rotationStep;
        rotateY(rotationStep, Cube, type);

        if (*rotationAngle >= *targetAngle || *rotationAngle <= targetAngle_minus) {
            *isRotatingY = false;
            *rotationAngle = 0.0f;
            updateCubeColorsAfterRotation(1, Cube, type_Angel, type, targetAngle); 


        }
    }

    else if (*isRotatingX) {
        *rotationAngle += rotationStep;
        rotateX(rotationStep, Cube, type);

        if (*rotationAngle >= *targetAngle || *rotationAngle <= targetAngle_minus) {
            *isRotatingX = false;
            *rotationAngle = 0.0f;
            updateCubeColorsAfterRotation(0, Cube, type_Angel, type, targetAngle); 


        }
    }

    else if (*isRotatingZ) {
        *rotationAngle += rotationStep;
        rotateZ(rotationStep, Cube, type);

        if (*rotationAngle >= *targetAngle || *rotationAngle <= targetAngle_minus) {
            *isRotatingZ = false;
            *rotationAngle = 0.0f;
            updateCubeColorsAfterRotation(2, Cube, type_Angel, type, targetAngle);


        }
    }
    else if (rotation_list->isPlayingSequence && rotation_list->current != NULL) {
        execute_rotation_by_name(Cube, rubiksCube_colour, type_Angel, rotationAngle,
            isRotatingX, isRotatingY, isRotatingZ, type, targetAngle,
            rotation_list->current->rotation_name);
        rotation_list->current = rotation_list->current->next;

        RotationNode* tmp = rotation_list->head;
        int idx = 1;
        while (tmp && tmp != rotation_list->current) {
            tmp = tmp->next;
            idx++;
        }
        rotation_list->active_index = tmp ? idx : 0;
    }



}

void mouse_color(GLFWwindow* window, int button, int action, int mods) {
    if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_PRESS) {
        cross* data = (cross*)glfwGetWindowUserPointer(window);

        double xpos, ypos;
        glfwGetCursorPos(window, &xpos, &ypos);

        int width, height;
        glfwGetFramebufferSize(window, &width, &height);

        float x = -2.0f + (xpos / width) * 4.0f;
        float y = 2.0f - (ypos / height) * 4.0f;

        for (int i = 0; i < 96; i++) {
            float left = data->cubes[i].square.coordinates[0] - data->square_size / 2;
            float right = data->cubes[i].square.coordinates[0] + data->square_size / 2;
            float top = data->cubes[i].square.coordinates[1] + data->square_size / 2;
            float bottom = data->cubes[i].square.coordinates[1] - data->square_size / 2;

            if (x >= left && x <= right && y >= bottom && y <= top) {
                glm_vec3_copy(data->current_color, data->cubes[i].square.color);

                glBindBuffer(GL_ARRAY_BUFFER, data->VBO);
                glBufferSubData(GL_ARRAY_BUFFER,
                    i * sizeof(individual_cube_color) + offsetof(individual_cube_color, square.color),
                    sizeof(vec3),
                    data->cubes[i].square.color);
                break;
            }
        }
    }
}
void key_color(GLFWwindow* window, cross* data)
{
    if (glfwGetKey(window, GLFW_KEY_1) == GLFW_PRESS)
        glm_vec3_copy((vec3) { 1.0f, 0.0f, 0.0f }, data->current_color); 
    if (glfwGetKey(window, GLFW_KEY_2) == GLFW_PRESS)
        glm_vec3_copy((vec3) { 0.0f, 1.0f, 0.0f }, data->current_color); 
    if (glfwGetKey(window, GLFW_KEY_3) == GLFW_PRESS)
        glm_vec3_copy((vec3) { 0.0f, 0.0f, 1.0f }, data->current_color); 
    if (glfwGetKey(window, GLFW_KEY_4) == GLFW_PRESS)
        glm_vec3_copy((vec3) { 1.0f, 1.0f, 1.0f }, data->current_color); 
    if (glfwGetKey(window, GLFW_KEY_5) == GLFW_PRESS)
        glm_vec3_copy((vec3) { 1.0f, 0.5f, 0.0f }, data->current_color); 
    if (glfwGetKey(window, GLFW_KEY_6) == GLFW_PRESS)
        glm_vec3_copy((vec3) { 1.0f, 1.0f, 0.0f }, data->current_color);
    if (glfwGetKey(window, GLFW_KEY_0) == GLFW_PRESS)
        glm_vec3_copy((vec3) { 0.5f, 0.5f, 0.5f }, data->current_color); 
}

GLuint color_Cube(GLFWwindow* window, TextRenderData* text_data, RotationList* rotation_list)
{


    if (!gladLoadGL()) {
        fprintf(stderr, "Failed to initialize GLAD\n");
        return 0;
    }
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_MULTISAMPLE);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    individual_cube_color Squares[96];
    cross data = {
        .cubes = Squares,
        .current_color = {0.5f, 0.5f, 0.5f},
        .square_size = 0.18f
    };

    int count_colors[6] = { 0 };
    vec3 colors[6] = {
        {1.0f, 0.0f, 0.0f},
        {0.0f, 1.0f, 0.0f}, 
        {0.0f, 0.0f, 1.0f}, 
        {1.0f, 1.0f, 1.0f}, 
        {1.0f, 0.5f, 0.0f}, 
        {1.0f, 1.0f, 0.0f}  
    };

    float squareVertices[] = {
        -0.5f,  0.5f,  0.0f, 1.0f,
         0.5f,  0.5f,  1.0f, 1.0f,
         0.5f, -0.5f,  1.0f, 0.0f,
        -0.5f, -0.5f,  0.0f, 0.0f
    };

    unsigned int indices[] = {
        0, 1, 2,
        2, 3, 0
    };

    float square_size = 0.18f;
    float space = 0.02f;
    float face_size = 4 * square_size + 3 * space;

    float base_x0 = -0.65f;
    float base_y0 = -0.35f;

    unsigned int Square_Number = 0;
    for (int face = 0; face < 6; face++) {
        for (int row = 0; row < 4; row++) {
            for (int col = 0; col < 4; col++) {
                float fx = base_x0 + col * (square_size + space);
                float fy = base_y0 + row * (square_size + space);
                if (face == 0) { 
                    Squares[Square_Number].square.coordinates[0] = fx + 2 * (face_size + space);
                    Squares[Square_Number].square.coordinates[1] = fy;
                }
                else if (face == 1) {
                    Squares[Square_Number].square.coordinates[0] = fx;
                    Squares[Square_Number].square.coordinates[1] = fy;
                }
                else if (face == 2) { 
                    Squares[Square_Number].square.coordinates[0] = fx - (face_size + space);
                    Squares[Square_Number].square.coordinates[1] = fy;
                }
                else if (face == 3) { 
                    Squares[Square_Number].square.coordinates[0] = fx + (face_size + space);
                    Squares[Square_Number].square.coordinates[1] = fy;
                }
                else if (face == 4) { 
                    Squares[Square_Number].square.coordinates[0] = fx;
                    Squares[Square_Number].square.coordinates[1] = fy + (face_size + space);
                }
                else if (face == 5) {
                    Squares[Square_Number].square.coordinates[0] = fx;
                    Squares[Square_Number].square.coordinates[1] = fy - (face_size + space);
                }
                glm_vec3_copy((vec3) { 0.5f, 0.5f, 0.5f }, Squares[Square_Number].square.color);
                Square_Number++;
            }
        }
    }

    GLuint prog_square = Shader_CreateProgramm("shaders/vert_square.vs", "shaders/frag_square.fs");
    if (!prog_square) {
        fprintf(stderr, "Failed to create shader program\n");
        return 0;
    }


    GLuint VAO, VBO, EBO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(squareVertices), squareVertices, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glGenBuffers(1, &data.VBO);
    glBindBuffer(GL_ARRAY_BUFFER, data.VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(Squares), Squares, GL_DYNAMIC_DRAW);

    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(individual_cube_color), (void*)offsetof(individual_cube_color, square.coordinates));
    glEnableVertexAttribArray(1);
    glVertexAttribDivisor(1, 1);

    glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, sizeof(individual_cube_color), (void*)offsetof(individual_cube_color, square.color));
    glEnableVertexAttribArray(2);
    glVertexAttribDivisor(2, 1);

    glBindVertexArray(0);

    glfwSetWindowUserPointer(window, &data);
    glfwSetMouseButtonCallback(window, mouse_color);

    mat4 projection;
    glm_ortho(-2.0f, 2.0f, -2.0f, 2.0f, -1.0f, 1.0f, projection);
    glUseProgram(prog_square);
    glUniformMatrix4fv(glGetUniformLocation(prog_square, "projection"), 1, GL_FALSE, (float*)projection);

    srand((unsigned int)time(NULL));

    bool show_help = false;
    bool show_error = false;
    double error_start_time = 0.0;
    static int last_F1_state = GLFW_RELEASE;
    static int last_X_state = GLFW_RELEASE;
    static int last_Z_state = GLFW_RELEASE;
    static int last_C_state = GLFW_RELEASE;
    static int last_V_state = GLFW_RELEASE;
    while (!glfwWindowShouldClose(window))
    {
        key_color(window, &data);

        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
            printf("Escape pressed\n");
            glfwSetWindowShouldClose(window, GLFW_TRUE);
        }



        int current_F1_state = glfwGetKey(window, GLFW_KEY_F1);
        if (current_F1_state == GLFW_PRESS && last_F1_state == GLFW_RELEASE) {
            show_help = !show_help;
        }
        last_F1_state = current_F1_state;


        static int last_F3_state = GLFW_RELEASE;
        int current_F3_state = glfwGetKey(window, GLFW_KEY_F3);
        if (current_F3_state == GLFW_PRESS && last_F3_state == GLFW_RELEASE) {
            printf("F3 pressed in color_Cube\n");
            return 2;
        }
        int current_Z_state = glfwGetKey(window, GLFW_KEY_Z);
        if (glfwGetKey(window, GLFW_KEY_Z) == GLFW_PRESS)
        {
            Square_Number = 0;
            for (int face = 0; face < 6; face++) {
                for (int row = 0; row < 4; row++) {
                    for (int col = 0; col < 4; col++) {
                        if (face == 0) {
                            glm_vec3_copy((vec3) { 0.0f, 0.0f, 1.0f }, Squares[Square_Number].square.color);
                        }
                        else if (face == 1) {
                            glm_vec3_copy((vec3) { 0.0f, 1.0f, 0.0f }, Squares[Square_Number].square.color); 
                        }
                        else if (face == 2) {
                            glm_vec3_copy((vec3) { 1.0f, 0.5f, 0.0f }, Squares[Square_Number].square.color);

                        }
                        else if (face == 3) {
                            glm_vec3_copy((vec3) { 1.0f, 0.0f, 0.0f }, Squares[Square_Number].square.color); 
                        }
                        else if (face == 4) {
                            glm_vec3_copy((vec3) { 1.0f, 1.0f, 1.0f }, Squares[Square_Number].square.color);
                        }
                        else if (face == 5) {
                            glm_vec3_copy((vec3) { 1.0f, 1.0f, 0.0f }, Squares[Square_Number].square.color);  
                        }
                        Square_Number++;

                    }
                }
            }
            glBindBuffer(GL_ARRAY_BUFFER, data.VBO);
            glBufferData(GL_ARRAY_BUFFER, sizeof(Squares), Squares, GL_DYNAMIC_DRAW);
        }

        last_Z_state = current_Z_state;


        int current_C_state = glfwGetKey(window, GLFW_KEY_C);
        if (current_C_state == GLFW_PRESS && last_C_state == GLFW_RELEASE) {
            printf("C pressed\n");
            Square_Number = 0;
            for (int face = 0; face < 6; face++) {
                for (int row = 0; row < 4; row++) {
                    for (int col = 0; col < 4; col++) {
                        glm_vec3_copy((vec3) { 0.5f, 0.5f, 0.5f }, Squares[Square_Number].square.color);
                        Square_Number++;
                    }
                }
            }
            glBindBuffer(GL_ARRAY_BUFFER, data.VBO);
            glBufferData(GL_ARRAY_BUFFER, sizeof(Squares), Squares, GL_DYNAMIC_DRAW);
        }
        last_C_state = current_C_state;

        int current_V_state = glfwGetKey(window, GLFW_KEY_V);
        if (current_V_state == GLFW_PRESS && last_V_state == GLFW_RELEASE) {
            printf("V pressed\n");
            const float EPSILON = 1e-5f;
            int count_colors[6] = { 0 };
            bool right_colors = true;
            const char* error_message = NULL;
            for (int i = 0; i < 96; i++) {
                for (int j = 0; j < 6; j++) {
                    if (fabs(Squares[i].square.color[0] - colors[j][0]) < 1e-5 &&
                        fabs(Squares[i].square.color[1] - colors[j][1]) < 1e-5 &&
                        fabs(Squares[i].square.color[2] - colors[j][2]) < 1e-5) {
                        count_colors[j]++;
                        break;
                    }
                }
            }
            for (int j = 0; j < 6; j++) {
                if (count_colors[j] != 16) {
                    right_colors = false;
                    break;
                }
            }


            if (right_colors) {
                unsigned int draw_status = draw_Cube(window, Squares, text_data, rotation_list);
                if (draw_status == 1)
                {
                    free_rotation_list(rotation_list);
                }
                if (draw_status == 2)
                {
                    free_rotation_list(rotation_list);
                    return 2;
                }
            }
            else {
                show_error = true;
                error_start_time = glfwGetTime();
            }
        }
        last_V_state = current_V_state;

        int width, height;
        glfwGetFramebufferSize(window, &width, &height);
        glViewport(0, 0, width, height);

        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        if (!show_help) {


            glDisable(GL_BLEND);
            glUseProgram(prog_square);
            glUniformMatrix4fv(glGetUniformLocation(prog_square, "projection"), 1, GL_FALSE, (float*)projection);
            glActiveTexture(GL_TEXTURE0);
            glBindTexture(GL_TEXTURE_2D, 0);
            glBindVertexArray(VAO);
            glDrawElementsInstanced(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0, 96);\
            glEnable(GL_BLEND);
            glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
            mat4 text_projection;
            glm_ortho(0.0f, (float)width, 0.0f, (float)height, -1.0f, 1.0f, text_projection);
            glUseProgram(text_data->text_shader);
            glUniformMatrix4fv(glGetUniformLocation(text_data->text_shader, "projection"), 1, GL_FALSE, (float*)text_projection);

            float base_scale = 0.25f; 
            float scale = base_scale * ((float)height / 1080.0f);
            if (scale < 0.15f) scale = 0.15f; 
            if (scale > 0.5f) scale = 0.5f;  

            RenderText(text_data, "Раскрась куб 16-ю квадратами каждого цвета", 10.0f, (float)height - 60.0f * (scale / base_scale), 2 * scale, (vec3) { 1.0f, 1.0f, 1.0f });
            const char* help_text[] = {
            "Z: Стандартное раскрашивание",
            "C: Разукрасить полностью в серый",
            "V: Перейти к моделированию!",
            };
            float x = 10.0f;
            float y = (float)height - 30.0f * (scale / base_scale) - 80.0f;
            float line_spacing = 25.0f * (scale / base_scale);
            y -= 3 * line_spacing;
            for (size_t i = 0; i < sizeof(help_text) / sizeof(help_text[0]); i++) {
                RenderText(text_data, help_text[i], x, y, scale, (vec3) { 1.0f, 1.0f, 1.0f });
                y -= 2 * line_spacing;
            }

            RenderText(text_data, "Нажми F1 для вызова справки", 10.0f, 10.0f, scale, (vec3) { 1.0f, 1.0f, 1.0f });

            if (show_error) {
                double current_time = glfwGetTime();
                if (current_time - error_start_time < 1.0) {
                    float estimated_width_err = 300.0f * (scale / base_scale);
                    float x_err = ((float)width - estimated_width_err) / 2.0f;
                    if (x_err < 10.0f) x_err = 10.0f;
                    RenderText(text_data, "Ошибка: Кбу разукрашен неверно!", x_err, 50.0f * (scale / base_scale), scale, (vec3) { 1.0f, 0.0f, 0.0f });
                }
                else {
                    show_error = false;
                }
            }
        }

        else {
            glEnable(GL_BLEND);
            glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
            mat4 text_projection;
            glm_ortho(0.0f, (float)width, 0.0f, (float)height, -1.0f, 1.0f, text_projection);
            glUseProgram(text_data->text_shader);
            glUniformMatrix4fv(glGetUniformLocation(text_data->text_shader, "projection"), 1, GL_FALSE, (float*)text_projection);

            float base_scale = 0.25f;
            float scale = base_scale * ((float)height / 1080.0f);
            if (scale < 0.15f) scale = 0.15f;
            if (scale > 0.5f) scale = 0.5f;
            float estimated_width = 500.0f * (scale / base_scale);
            RenderText(text_data, "Нажми F1, чтобы скрыть справку", 10.0f, 10.0f, scale, (vec3) { 1.0f, 1.0f, 1.0f });
            const char* help_text[] = {
                "Управление раскраской куба:",
                "Левый клик мыши: Раскрасить квадрат текущим цветом",
                "Клавиши 1-6: Выбрать цвет (1=Красный, 2=Зелёный, 3=Синий, 4=Белый, 5=Оранжевый, 6=Жёлтый, 0=Серый)",
                "Z: Установить стандартные цвета куба Рубика",
                "X: Случайно распределить цвета (16 квадратов на каждый цвет)",
                "C: Сбросить куб в серый цвет",
                "V: Перейти к 3D-кубу, если раскраска правильна (16 квадратов на каждый цвет)",
                "F1: Показать/скрыть эту справку",
                "F3: Вернуться в меню",
                "Esc: Выйти из программы"
            };
            float x = 10.0f;
            float y = (float)height - 30.0f * (scale / base_scale) - 80.0f;
            RenderText(text_data, help_text[0], x, y, scale * 3, (vec3) { 1.0f, 1.0f, 1.0f });
            float line_spacing = 25.0f * (scale / base_scale);
            y -= 3 * line_spacing;
            for (size_t i = 1; i < sizeof(help_text) / sizeof(help_text[0]); i++) {
                RenderText(text_data, help_text[i], x, y, scale, (vec3) { 1.0f, 1.0f, 1.0f });
                y -= 2 * line_spacing;
            }
        }

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteBuffers(1, &EBO);
    glDeleteBuffers(1, &data.VBO);
    glDeleteProgram(prog_square);

	return 0;
}

static int count_executed_steps(const RotationList* list) {
    if (list->solution_count == 0) return 0;
    if (list->current == NULL)   return list->solution_count;
    int cnt = 0;
    for (RotationNode* it = list->head; it && it != list->current; it = it->next)
        cnt++;
    return cnt;
}


unsigned int draw_Cube(GLFWwindow* window, individual_cube_color* Squares, TextRenderData* text_data, RotationList* rotation_list) {
    GLuint prog_line;
    GLuint prog;

    float cubeVertices[] = {
        -0.5f, -0.5f, -0.5f,
         0.5f, -0.5f, -0.5f,
         0.5f,  0.5f, -0.5f,
        -0.5f,  0.5f, -0.5f,

        -0.5f, -0.5f,  0.5f,
         0.5f, -0.5f,  0.5f,
         0.5f,  0.5f,  0.5f,
        -0.5f,  0.5f,  0.5f,

        -0.5f, -0.5f, -0.5f,
        -0.5f, -0.5f,  0.5f,
        -0.5f,  0.5f,  0.5f,
        -0.5f,  0.5f, -0.5f,

         0.5f, -0.5f, -0.5f,
         0.5f, -0.5f,  0.5f,
         0.5f,  0.5f,  0.5f,
         0.5f,  0.5f, -0.5f,
         
         -0.5f,  0.5f, -0.5f,
          0.5f,  0.5f, -0.5f,
          0.5f,  0.5f,  0.5f,
         -0.5f,  0.5f,  0.5f,

         -0.5f, -0.5f, -0.5f,
          0.5f, -0.5f, -0.5f,
          0.5f, -0.5f,  0.5f,
         -0.5f, -0.5f,  0.5f,
    };

    unsigned int cube_and_lines_Indices[] = {
        0, 1, 2,
        2, 3, 0,

        4, 5, 6,
        6, 7, 4,

        8, 9, 10,
        10, 11, 8,

        12, 13, 14,
        14, 15, 12,

        16, 17, 18,
        18, 19, 16,

        20, 21, 22,
        22, 23, 20,

        0, 1,
        1, 2,
        2, 3,
        3, 0,

        4, 5,
        5, 6,
        6, 7,
        7, 4,

        8, 9,
        9, 10,
        10, 11,
        11, 8,

        12, 13,
        13, 14,
        14, 15,
        15, 12,

        16, 17,
        17, 18,
        18, 19,
        19, 16,
        
        20, 21,
        21, 22,
        22, 23,
        23, 20
    };

    vec3 red = { 1.0f, 0.0f, 0.0f };
    vec3 green = { 0.0f, 1.0f, 0.0f }; 
    vec3 blue = { 0.0f, 0.0f, 1.0f }; 
    vec3 white = { 1.0f, 1.0f, 1.0f }; 
    vec3 orange = { 1.0f, 0.5f, 0.0f }; 
    vec3 yellow = { 1.0f, 1.0f, 0.0f };
    vec3 grey = { 0.5f, 0.5f, 0.5f };

    individual_cube_color Cube[CUBES_COUNT]; 

    unsigned int Cube_Number = 0;
    unsigned int Square_Number = 0;
    for (int x = 0; x < 4; x++) {
        for (int y = 0; y < 4; y++) {
            for (int z = 0; z < 4; z++) {
                Cube[Cube_Number].model.coordinates[0] = x - 0.5f;
                Cube[Cube_Number].model.coordinates[1] = y - 0.5f;
                Cube[Cube_Number].model.coordinates[2] = z - 0.5f;

            }
        }
    }

    for (int i = 0; i < CUBES_COUNT; i++) {
        int x = i % 4;
        int y = (i / 4) % 4;
        int z = i / 16;

        Cube[i].model.coordinates[0] = x - 0.5f;
        Cube[i].model.coordinates[1] = y - 0.5f;
        Cube[i].model.coordinates[2] = z - 0.5f;

        for (int Gran = 0; Gran < 6; Gran++) {
            glm_vec3_copy(grey, Cube[i].model.colors_edge[Gran]);
        }
    }

    for (int i = 0; i < CUBES_COUNT; i++) {
        int x = i % 4;
        int y = (i / 4) % 4;
        int z = i / 16;
        if (x == 0) {
            int row = y; 
            int col = z; 
            int square_idx = 32 + row * 4 + col; 
            glm_vec3_copy(Squares[square_idx].square.color, Cube[i].model.colors_edge[2]);
        }
        if (x == 3) {
            int row = y;
            int col = 3 - z;
            int square_idx = 48 + row * 4 + col; 
            glm_vec3_copy(Squares[square_idx].square.color, Cube[i].model.colors_edge[3]);
        }
        if (y == 0) {
            int row = z;
            int col = x;
            int square_idx = 80 + row * 4 + col; 
            glm_vec3_copy(Squares[square_idx].square.color, Cube[i].model.colors_edge[5]);
        }
        if (y == 3) {
            int row = 3 - z; 
            int col = x;
            int square_idx = 64 + row * 4 + col;
            glm_vec3_copy(Squares[square_idx].square.color, Cube[i].model.colors_edge[4]);
        }
        if (z == 3) {
            int row = y;
            int col = x;

            int square_idx = 16 + row * 4 + col; 
            glm_vec3_copy(Squares[square_idx].square.color, Cube[i].model.colors_edge[1]);
        }
        if (z == 0) {
            int row = y;
            int col = 3 - x;

            int square_idx = 0 + row * 4 + col;
            glm_vec3_copy(Squares[square_idx].square.color, Cube[i].model.colors_edge[0]);
        }
    }

    GLuint VBO, VAO, EBO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(cubeVertices), cubeVertices, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(cube_and_lines_Indices), cube_and_lines_Indices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    prog = Shader_CreateProgramm("shaders/vert.vs", "shaders/frag_cube.fs");
    if (!prog) {
        fprintf(stderr, "Failed to create shader program\n");
        glfwTerminate();
        return 0;
    }

    prog_line = Shader_CreateProgramm("shaders/vert.vs", "shaders/frag_line.fs");
    if (!prog_line) {
        fprintf(stderr, "Failed to create shader program\n");
        glfwTerminate();
        return 0;
    }

    glUseProgram(prog);
    GLint modelLoc = glGetUniformLocation(prog, "model");
    GLint viewLoc = glGetUniformLocation(prog, "view");
    GLint projectionLoc = glGetUniformLocation(prog, "projection");

    if (modelLoc == -1 || viewLoc == -1 || projectionLoc == -1) {
        fprintf(stderr, "Error: Failed to get uniform locations\n");
        return 0;
    }

    glUseProgram(prog_line);
    GLint modelLocLine = glGetUniformLocation(prog_line, "model");
    GLint viewLocLine = glGetUniformLocation(prog_line, "view");
    GLint projectionLocLine = glGetUniformLocation(prog_line, "projection");
    GLint dynamicLoc = glGetUniformLocation(prog_line, "dynamic");

    if (modelLocLine == -1 || viewLocLine == -1 || projectionLocLine == -1 || dynamicLoc == -1)
    {
        fprintf(stderr, "Error: Failed to get uniform locations for prog_line\n");
        return 0;
    }

    bool load_error = false;
    double error_start_time = 0.0;

    float angleX = 0.0f; 
    float angleY = 0.0f;

    static int  stopped_index = -1;  
    bool isRotatingY = false;
    bool isRotatingZ = false;
    bool isRotatingX = false; 
    float rotationAngle = 0.0f;
    float type = 0.0f; 
    float type_Angel = 0.0f;
    float targetAngle = 0.0f; 
    RubiksCube_colour rubiksCube_colour;

    static int last_F1_state = GLFW_RELEASE;
    bool show_help = false;

    static bool entering_filename = false;
    static bool loading_from_file = false;
    static char filename_input[256] = "";
    static int filename_length = 0;
    static int key_states[GLFW_KEY_LAST + 1] = { 0 };

    static int last_Q_state = GLFW_RELEASE;
    static int last_E_state = GLFW_RELEASE;
    static int last_F4_state = GLFW_RELEASE;
    float space_press_time = 0.0f;



    int width, height;
    glfwGetFramebufferSize(window, &width, &height);
    glViewport(0, 0, width, height);

    float base_scale = 0.25f;
    float scale = base_scale * ((float)height / 1080.0f);
    if (scale < 0.15f) scale = 0.15f;
    if (scale > 0.5f) scale = 0.5f;

    const float listX = width - 200.0f;   
    const float listYStart = height - 30.0f;    
    const float lineHeight = 20.0f * (scale);

    static int    last_left_state = GLFW_RELEASE;
    static double click_x = 0.0, click_y = 0.0;
    static bool   mouse_clicked = false;

    init_rubiks_cube_from_cube(&rubiksCube_colour, Cube);
    print_rubiks_cube(&rubiksCube_colour);
    solved_all_Cube(rotation_list, &rubiksCube_colour);
    while (glfwGetKey(window, GLFW_KEY_ESCAPE) != GLFW_PRESS &&
        glfwWindowShouldClose(window) == 0) {

        int current_Q_state = glfwGetKey(window, GLFW_KEY_Q);
        if (current_Q_state == GLFW_PRESS && last_Q_state == GLFW_RELEASE && !entering_filename) {
            entering_filename = true;
            loading_from_file = false;
            filename_length = 0;
            filename_input[0] = '\0';
            key_states[GLFW_KEY_Q] = 1;
        }
        last_Q_state = current_Q_state;

        int current_E_state = glfwGetKey(window, GLFW_KEY_E);
        if (current_E_state == GLFW_PRESS && last_E_state == GLFW_RELEASE) {
            printf("E pressed");
            entering_filename = true;
            loading_from_file = true;
            filename_length = 0;
            filename_input[0] = '\0';
            key_states[GLFW_KEY_E] = 1;
        }
        last_E_state = current_E_state;


        int current_F4_state = glfwGetKey(window, GLFW_KEY_F4);
        if (current_F4_state == GLFW_PRESS && last_F4_state == GLFW_RELEASE && entering_filename) {
            printf("E pressed");
            entering_filename = false;
            filename_length = 0;
            filename_input[0] = '\0';
        }
        last_F4_state = current_F4_state;

        int left_state = glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT);
        if (left_state == GLFW_PRESS && last_left_state == GLFW_RELEASE) {
            glfwGetCursorPos(window, &click_x, &click_y);
            mouse_clicked = true;
        }
        last_left_state = left_state;

        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        if (entering_filename) {
            for (int key = 0; key <= GLFW_KEY_LAST; ++key) {
                if (glfwGetKey(window, key) == GLFW_RELEASE) {
                    key_states[key] = 0;
                }
            }

            for (int key = GLFW_KEY_A; key <= GLFW_KEY_Z; ++key) {
                if (glfwGetKey(window, key) == GLFW_PRESS && !key_states[key]) {
                    key_states[key] = 1;
                    if (filename_length < 32) {
                        filename_input[filename_length++] = 'a' + (key - GLFW_KEY_A);
                        filename_input[filename_length] = '\0';
                    }
                }
            }

            for (int key = GLFW_KEY_0; key <= GLFW_KEY_9; ++key) {
                if (glfwGetKey(window, key) == GLFW_PRESS && !key_states[key]) {
                    key_states[key] = 1;
                    if (filename_length < 32) {
                        filename_input[filename_length++] = '0' + (key - GLFW_KEY_0);
                        filename_input[filename_length] = '\0';
                    }
                }
            }

            if (glfwGetKey(window, GLFW_KEY_BACKSPACE) == GLFW_PRESS && !key_states[GLFW_KEY_BACKSPACE]) {
                key_states[GLFW_KEY_BACKSPACE] = 1;
                if (filename_length > 0) {
                    filename_input[--filename_length] = '\0';
                }
            }


            if (glfwGetKey(window, GLFW_KEY_ENTER) == GLFW_PRESS && !key_states[GLFW_KEY_ENTER] && filename_length > 0) {
                key_states[GLFW_KEY_ENTER] = 1;

                char filepath[300];
                snprintf(filepath, sizeof(filepath), "%s.txt", filename_input);

                if (loading_from_file)
                {
                    bool ok = load_cube_state_from_file(filepath, &rubiksCube_colour, rotation_list, &stopped_index);
                    if (ok) {
                        apply_rubiksCube_to_Cube(&rubiksCube_colour, Cube);
                        load_error = false;
                    }
                    else {
                        load_error = true;
                        error_start_time = glfwGetTime();
                    }
                }
                else {
                    init_rubiks_cube_from_cube(&rubiksCube_colour, Cube);
                    save_cube_state_to_file(filepath, &rubiksCube_colour, rotation_list);
                }

                entering_filename = false;
                filename_length = 0;
                filename_input[0] = '\0';
                loading_from_file = false;
            }

            float input_box_y = 80.0f * (scale / base_scale);
            float input_box_x = 10.0f;

            if (loading_from_file) {
                RenderText(text_data, "Введи название файла (F4: Выйти из режима сохранения, ENTER: Сохранить), Максимум символов: 32", input_box_x, input_box_y + 30.0f, scale, (vec3) { 1.0f, 1.0f, 1.0f });
            }
            else {
                RenderText(text_data, "Введи название файла (F4: Выйти из режима загурзки, ENTER: Загрузить), Максимум символов: 32", input_box_x, input_box_y + 30.0f, scale, (vec3) { 1.0f, 1.0f, 1.0f });
            }
            RenderText(text_data, filename_input, input_box_x, input_box_y, scale, (vec3) { 1.0f, 1.0f, 0.5f });
        }
        else
        {

            int current_F1_state = glfwGetKey(window, GLFW_KEY_F1);
            if (current_F1_state == GLFW_PRESS && last_F1_state == GLFW_RELEASE) {
                show_help = !show_help;
                printf("F1 pressed\n");
            }
            last_F1_state = current_F1_state;


            if (glfwGetKey(window, GLFW_KEY_F2) == GLFW_PRESS)
            {
                return 1;
            }
            static int last_F3_state = GLFW_RELEASE;
            int current_F3_state = glfwGetKey(window, GLFW_KEY_F3);
            if (current_F3_state == GLFW_PRESS && last_F3_state == GLFW_RELEASE) {
                printf("F3 pressed in draw_cube\n");
                return 2;
            }
            last_F3_state = current_F3_state;


            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);


            float aspect = (float)width / (float)height;

            mat4 view, projection;
            vec3 eye = { 3.0f, 3.0f, 3.0f }; 
            vec3 center = { -1.0f , -1.0f  ,-1.0f }; 
            vec3 up = { 0.0f , 1.0f ,0.0f };
            mat4 rotation;
            glm_rotate_make(rotation, glm_rad(-60.05f), (vec3) { 0.0f, 1.0f, 0.0f });

            vec3 new_eye;
            glm_mat4_mulv3(rotation, eye, 1.0f, new_eye);

            glm_lookat(new_eye, center, up, view);

            float fov = glm_rad(100.0f);
            float near = 0.1f;
            float far = 100.0f;
            glm_perspective(fov, aspect, near, far, projection);

            glUseProgram(prog_line);
            glUniformMatrix4fv(viewLocLine, 1, GL_FALSE, (float*)view);
            glUniformMatrix4fv(projectionLocLine, 1, GL_FALSE, (float*)projection);

            glUseProgram(prog);
            glUniformMatrix4fv(viewLoc, 1, GL_FALSE, (float*)view);
            glUniformMatrix4fv(projectionLoc, 1, GL_FALSE, (float*)projection);

            float base_scale = 0.25f; 
            float scale = base_scale * ((float)height / 1080.0f);
            if (!show_help)
            {
                RenderText(text_data, "Нажми F1 для вызова справки", 10.0f, 10.0f, scale, (vec3) { 1.0f, 1.0f, 1.0f });
                if (rotation_list->solution_count > 0)
                {
                    int done = count_executed_steps(rotation_list);
                    int total = rotation_list->solution_count;
                    int pct = (total > 0) ? (done * 100) / total : 0;
                    char buf[32];
                    snprintf(buf, sizeof(buf), "Progress: %d%%", pct);
                    RenderText(text_data, buf, 10.0f, 40.0f, scale, (vec3) { 1.0f, 0.0f, 0.0f });
                }
                else
                {
                    RenderText(text_data, "Progress: 100%", 10.0f, 40.0f, scale, (vec3) { 1.0f, 0.0f, 0.0f });
                }


                static int  last_SPACE_state = GLFW_RELEASE;
                static bool autoplay_just_started = false;
                static int  selected_index = -1; 
                static bool selection_after_pause = false;  
                static bool is_fully_assembled = false;    

                if (!rotation_list->isPlayingSequence && mouse_clicked) {
                    float panelWidth = width * 0.33f;
                    float panelXStart = width - panelWidth;
                    float marginX = 10.0f;
                    float marginY = 30.0f * (scale / base_scale) + 80.0f;
                    int   itemsPerRow = 10;
                    int   totalMoves = rotation_list->solution_count;

                    float availableWidth = panelWidth - 2 * marginX;
                    float itemSpacingX = availableWidth / itemsPerRow;
                    int   maxRows = (totalMoves + itemsPerRow - 1) / itemsPerRow;
                    float availableHeight = height - marginY - 10.0f;
                    float lineSpacingY = availableHeight / maxRows;

                    if (click_x >= panelXStart && click_x <= width) {
                        double yf = height - click_y;
                        float localX = click_x - panelXStart - marginX;
                        float localY = yf - (height - marginY);

                        int col = (int)(localX / itemSpacingX);
                        int row = (int)(-localY / lineSpacingY);
                        int idx = row * itemsPerRow + col + 1;

                        if (col >= 0 && col < itemsPerRow && row >= 0 && idx <= totalMoves) {
                            selected_index = idx;
                            selection_after_pause = true;
                            is_fully_assembled = false;

                            RotationNode* node = rotation_list->head;
                            for (int i = 1; i < idx && node; i++) {
                                node = node->next;
                            }

                            if (idx == 1) {
                                memcpy(&rubiksCube_colour,
                                    &rotation_list->initial_state,
                                    sizeof(rubiksCube_colour));
                            }
                            else {
                                memcpy(&rubiksCube_colour,
                                    &node->prev->snapshot,
                                    sizeof(rubiksCube_colour));
                            }
                            apply_rubiksCube_to_Cube(&rubiksCube_colour, Cube);

                            rotation_list->current = node;
                        }
                        mouse_clicked = false;
                    }
                }

                int cur_SPACE = glfwGetKey(window, GLFW_KEY_SPACE);
                if (cur_SPACE == GLFW_PRESS && last_SPACE_state == GLFW_RELEASE) {
                    if (!rotation_list->isPlayingSequence) {
                        if (is_fully_assembled) {
                            last_SPACE_state = cur_SPACE;
                        }
                        else {
                            rotation_list->isPlayingSequence = true;
                            autoplay_just_started = true;

                            int start_index;
                            if (selection_after_pause && selected_index != -1) {
                                start_index = selected_index;
                                selection_after_pause = false;
                                stopped_index = -1;
                            }
                            else if (stopped_index != -1) {
                                start_index = stopped_index;
                                stopped_index = -1;
                            }
                            else if (rotation_list->current != NULL) {
                                int index = 1;
                                RotationNode* node = rotation_list->head;
                                while (node != rotation_list->current && node != NULL) {
                                    node = node->next;
                                    index++;
                                }
                                start_index = index;
                            }
                            else {
                                start_index = 1; 
                            }

                            RotationNode* node = rotation_list->head;
                            for (int i = 1; i < start_index && node; i++) {
                                node = node->next;
                            }
                            rotation_list->current = node ? node : rotation_list->head;
                        }
                    }
                    else {
                        rotation_list->isPlayingSequence = false;
                        if (rotation_list->current != NULL) {
                            int index = 1;
                            RotationNode* node = rotation_list->head;
                            while (node != rotation_list->current && node != NULL) {
                                node = node->next;
                                index++;
                            }
                            stopped_index = index;
                        }
                        else {
                            stopped_index = -1;
                        }
                    }
                }
                last_SPACE_state = cur_SPACE;

                key_rotate(Cube, &angleX, &angleY, window, &type_Angel, &type, &rotationAngle,
                    &isRotatingY, &isRotatingX, &isRotatingZ, &targetAngle, &rubiksCube_colour, rotation_list, &selected_index, &selection_after_pause, &stopped_index, &is_fully_assembled);
                updateRotation(Cube, &type_Angel, &isRotatingY, &rotationAngle, &isRotatingX, &type, &isRotatingZ, &targetAngle, &rubiksCube_colour, rotation_list);

                if (rotation_list->isPlayingSequence) {
                    if (rotation_list->current == NULL) { 
                        rotation_list->isPlayingSequence = false;
                        is_fully_assembled = true;
                    }
                }

                {
                    float panelWidth = width * 0.33f;
                    float panelXStart = width - panelWidth;
                    float marginX = 10.0f;
                    float marginY = 30.0f * (scale / base_scale) + 80.0f;
                    int   itemsPerRow = 10;
                    int   totalMoves = rotation_list->solution_count;
                    float availableWidth = panelWidth - 2 * marginX;
                    float itemSpacingX = availableWidth / itemsPerRow;
                    int   maxRows = (totalMoves + itemsPerRow - 1) / itemsPerRow;
                    float availableHeight = height - marginY - 10.0f;
                    float lineSpacingY = availableHeight / maxRows;

                    float x = panelXStart + marginX;
                    float y = height - marginY;
                    int   counter = 0;

                    for (int i = 1; i <= totalMoves; i++) {
                        RotationNode* node = rotation_list->head;
                        for (int j = 1; j < i && node; j++) node = node->next;

                        vec3 color;

                        if (rotation_list->isPlayingSequence) {
                            if (i == rotation_list->active_index) {
                                glm_vec3_copy((vec3) { 0.0f, 1.0f, 0.0f }, color);
                            }
                            else {
                                glm_vec3_copy((vec3) { 0.8f, 0.8f, 0.8f }, color);
                            }
                        }
                        else {
                            if (i == selected_index) {
                                glm_vec3_copy((vec3) { 1.0f, 0.5f, 0.0f }, color);
                            }
                            else if (i == stopped_index) {
                                glm_vec3_copy((vec3) { 1.0f, 1.0f, 0.0f }, color);
                            }
                            else if (i == rotation_list->active_index) {
                                glm_vec3_copy((vec3) { 1.0f, 0.5f, 0.0f }, color);
                            }
                            else {
                                glm_vec3_copy((vec3) { 0.8f, 0.8f, 0.8f }, color);
                            }
                        }


                        RenderText(text_data,
                            node ? node->rotation_name : "?",
                            x, y,
                            scale * 0.8f,
                            color);

                        if (++counter == itemsPerRow) {
                            counter = 0;
                            x = panelXStart + marginX;
                            y -= lineSpacingY;
                        }
                        else {
                            x += itemSpacingX;
                        }
                    }
                }




                if (load_error) {
                    double now = glfwGetTime();
                    if (now - error_start_time < 2.0)
                    {
                        const char* msg = "Ошибка: не удалось загрузить файл!";
                        float text_width = 300.0f * (scale / base_scale);
                        float x = ((float)width - text_width) / 2.0f;
                        if (x < 10.0f) x = 10.0f;
                        float y = 50.0f * (scale / base_scale);
                        RenderText(text_data, msg, x, y, scale, (vec3) { 1.0f, 0.0f, 0.0f });
                    }
                    else
                    {
                        load_error = false;
                    }
                }
                for (int i = 0; i < CUBES_COUNT; i++) {
                    mat4 model;
                    glm_mat4_identity(model);  
                    glm_translate(model, (vec3) { -1.0f, -1.0f, -1.0f });
                    glm_rotate(model, glm_rad(angleY), (vec3) { 1.0f, 0.0f, 0.0f });
                    glm_rotate(model, glm_rad(angleX), (vec3) { 0.0f, 1.0f, 0.0f });

                    glm_translate(model, (vec3) { -1.0f, -1.0f, -1.0f });

                    glm_translate(model, (vec3) { Cube[i].model.coordinates[0], Cube[i].model.coordinates[1], Cube[i].model.coordinates[2] });

                    bool dynamic = false;
                    if (isRotatingY && fabs(Cube[i].model.coordinates[1] - type) < 0.01f) {
                        dynamic = true;
                    }
                    else if (isRotatingX && fabs(Cube[i].model.coordinates[0] - type) < 0.01f) {
                        dynamic = true;
                    }
                    else if (isRotatingZ && fabs(Cube[i].model.coordinates[2] - type) < 0.01f) {
                        dynamic = true;
                    }

                    if (dynamic)
                    {
                        glLineWidth(15.0f);
                    }
                    else {
                        glLineWidth(3.0f);
                    }
                    glDisable(GL_DEPTH_TEST);

                    glUseProgram(prog_line);
                    glUniformMatrix4fv(modelLocLine, 1, GL_FALSE, (float*)model);
                    glUniform1i(dynamicLoc, dynamic);
                    glEnable(GL_DEPTH_TEST);
                    glBindVertexArray(VAO);
                    glDrawElements(GL_LINES, 48, GL_UNSIGNED_INT, (void*)(36 * sizeof(unsigned int)));

                    glUseProgram(prog);
                    glUniformMatrix4fv(modelLoc, 1, GL_FALSE, (float*)model);

                    glUniform3fv(glGetUniformLocation(prog, "Gran_Color"), 6, (float*)Cube[i].model.colors_edge);
                    glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);
                }
            }
            else
            {
                glEnable(GL_BLEND);
                glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
                mat4 text_projection;
                glm_ortho(0.0f, (float)width, 0.0f, (float)height, -1.0f, 1.0f, text_projection);
                glUseProgram(text_data->text_shader);
                glUniformMatrix4fv(glGetUniformLocation(text_data->text_shader, "projection"), 1, GL_FALSE, (float*)text_projection);

                float estimated_width = 500.0f * (scale / base_scale);
                const char* help_text[] =
                {
                    "Управление решением куба:",
                    "Осмотр: W/A/S/D (Движение ВВЕРХ/ВЛЕВО/ВНИЗ/ВПРАВО)",
                     "Space: Запустить/остановить автосборку",
                    "Q: Сохранить моделирование в файл",
                    "E: Загрузить моделирование из файла",
                    "Стрелка влево: Шаг назад",
                    "Стрелка вправо: Шаг вперёд",
                    "F4: Выйти из режима сохранения/загрузки",
                    "F3: Вернуться в меню",
                    "F2: Вернуться к раскраске",
                    "F1: Показать/скрыть эту справку",
                    "Esc: Выйти из программы"
                };
                float x = 10.0f;
                float y = (float)height - 30.0f * (scale / base_scale) - 80.0f;
                RenderText(text_data, help_text[0], x, y, scale * 3, (vec3) { 1.0f, 1.0f, 1.0f });
                float line_spacing = 25.0f * (scale / base_scale);
                y -= 3 * line_spacing;
                for (size_t i = 1; i < sizeof(help_text) / sizeof(help_text[0]); i++) {
                    RenderText(text_data, help_text[i], x, y, scale, (vec3) { 1.0f, 1.0f, 1.0f });
                    y -= 2 * line_spacing;
                }

                RenderText(text_data, "Нажми F1, чтобы скрыть справку", 10.0f, 10.0f, scale, (vec3) { 1.0f, 1.0f, 1.0f });
            }


        }
        glfwSwapBuffers(window);
        glfwPollEvents();
    }
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteBuffers(1, &EBO);
    glDeleteProgram(prog);
    glDeleteProgram(prog_line);
    return 0;
}

void error_callback(int error, const char* description) {
    fprintf(stderr, "GLFW Error %d: %s\n", error, description);
}

int main(void)
{
    RotationList rotationList;
    init_rotation_list(&rotationList);

    if (!glfwInit()) {
        fprintf(stderr, "GLFW init failed\n");
        return -1;
    }
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWmonitor* moni = glfwGetPrimaryMonitor();
    const GLFWvidmode* md = glfwGetVideoMode(moni);
    int w = md->width, h = md->height;

    GLFWwindow* window = glfwCreateWindow(w, h, "Main Menu", moni, NULL);
    if (!window) {
        fprintf(stderr, "Window creation failed\n");
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    if (!gladLoadGL()) {
        fprintf(stderr, "GLAD init failed\n");
        return -1;
    }
    glViewport(0, 0, w, h);
    glClearColor(0.2f, 0.3f, 0.3f, 1.0f);


    bool show_help = false;
    double error_start_time = 0.0;
    static int last_F1_state = GLFW_RELEASE;

    int last_F2_state = GLFW_RELEASE;
    TextRenderData text_data = { 0 };
    InitFreeType(&text_data);
    text_data.text_shader = Shader_CreateProgramm("shaders/text.vs", "shaders/text.fs");
    if (!text_data.text_shader) {
        fprintf(stderr, "Failed to create text shader program\n");
        return 1;
    }
    glGenVertexArrays(1, &text_data.textVAO);
    glGenBuffers(1, &text_data.textVBO);
    glBindVertexArray(text_data.textVAO);
    glBindBuffer(GL_ARRAY_BUFFER, text_data.textVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(float) * 6 * 4, NULL, GL_DYNAMIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 4, GL_FLOAT, GL_FALSE, 4 * sizeof(float), 0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    int width, height;
    glfwGetFramebufferSize(window, &width, &height);

    MenuState menuState = MENU_IDLE;
    double triggerTime = 0.0;

    ImageButton startBtn;
    initImageButton(&startBtn, "shaders/menu.vs", "shaders/menu.fs", "textures/start.png", "textures/pressed_start.png", -0.4f, 0.4f, 0.375f, 0.95f);

    ImageButton aboutBtn;
    initImageButton(&aboutBtn, "shaders/menu.vs", "shaders/menu.fs", "textures/about.png", "textures/pressed_about.png", -0.4f, 0.4f, -0.4f, 0.175f);

    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();

        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
            glfwSetWindowShouldClose(window, GLFW_TRUE);
        }

        glClear(GL_COLOR_BUFFER_BIT);

        int current_F1_state = glfwGetKey(window, GLFW_KEY_F1);
        if (current_F1_state == GLFW_PRESS && last_F1_state == GLFW_RELEASE) {
            if (menuState == MENU_HELP) menuState = MENU_IDLE;
            else if (menuState != MENU_ABOUT) menuState = MENU_HELP;
        }
        last_F1_state = current_F1_state;

        int current_F2_state = glfwGetKey(window, GLFW_KEY_F2);
        if (current_F2_state == GLFW_PRESS && last_F2_state == GLFW_RELEASE) {
            if (menuState == MENU_ABOUT) menuState = MENU_IDLE;
        }
        last_F2_state = current_F2_state;
        if (menuState == MENU_HELP) {
            glEnable(GL_BLEND);
            glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
            mat4 proj;
            glm_ortho(0.0f, (float)width, 0.0f, (float)height, -1.0f, 1.0f, proj);
            glUseProgram(text_data.text_shader);
            glUniformMatrix4fv(glGetUniformLocation(text_data.text_shader, "projection"), 1, GL_FALSE, (float*)proj);
            float base_scale = 0.25f;
            float scale = base_scale * ((float)height / 1080.0f);
            if (scale < 0.15f) scale = 0.15f;
            if (scale > 0.5f) scale = 0.5f;
            float estimated_width = 500.0f * (scale / base_scale);
            const char* help_text[] = {
                "Управление:",
                "ESC: Выйти из программы",
                "Левая кнопка мыши: Взаимоедйствие с объектами/интерфейсом программы",
                "F2: Свернуть вкладку \"О программе\"",
                "F1: Показать/скрыть справку",
                "Дальнейшее управление будет указано в этой же вкладке"
            };
            float x = 10.0f;
            float y = (float)height - 30.0f * (scale / base_scale) - 80.0f;
            RenderText(&text_data, help_text[0], x, y, scale * 3, (vec3) { 1.0f, 1.0f, 1.0f });
            float line_spacing = 25.0f * (scale / base_scale);
            y -= 3 * line_spacing;
            for (size_t i = 1; i < sizeof(help_text) / sizeof(help_text[0]); i++) {
                RenderText(&text_data, help_text[i], x, y, scale, (vec3) { 1.0f, 1.0f, 1.0f });
                y -= 2 * line_spacing;
            }
            RenderText(&text_data, "Нажми F1, чтобы скрыть справку", 10.0f, 10.0f, scale, (vec3) { 1.0f, 1.0f, 1.0f });
        }
        else if (menuState == MENU_ABOUT && glfwGetTime() - triggerTime >= 0.2) {
            glEnable(GL_BLEND);
            glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
            mat4 proj;
            glm_ortho(0.0f, (float)width, 0.0f, (float)height, -1.0f, 1.0f, proj);
            glUseProgram(text_data.text_shader);
            glUniformMatrix4fv(glGetUniformLocation(text_data.text_shader, "projection"), 1, GL_FALSE, (float*)proj);

            float base_scale = 0.25f;
            float scale = base_scale * ((float)height / 1080.0f);
            if (scale < 0.15f) scale = 0.15f;
            if (scale > 0.5f) scale = 0.5f;

            float estimated_width = 500.0f * (scale / base_scale);
            const char* help_text[] = {
                "О программе",
                "Тема курсовой работы: Моделирование решения Кубика Рубика 4x4",
                "ФИО авторов:",
                "Дементьев Никита Андреевич",
                "Ямщиков Егор Александрович",
                "Группа: 5131001/40002",
                "2025-й год",
                "Санкт-Петербургский политехнический университет Петра Великого (СПбПУ)",
                "Институ компьютерных наук и кибербезопасности",
                "Информационная безопасность"
            };
            float x = 10.0f;
            float y = (float)height - 30.0f * (scale / base_scale) - 80.0f;
            RenderText(&text_data, help_text[0], x, y, scale * 3, (vec3) { 1.0f, 1.0f, 1.0f });
            float line_spacing = 25.0f * (scale / base_scale);
            y -= 3 * line_spacing;
            for (size_t i = 1; i < sizeof(help_text) / sizeof(help_text[0]); i++) {
                RenderText(&text_data, help_text[i], x, y, scale, (vec3) { 1.0f, 1.0f, 1.0f });
                y -= 2 * line_spacing;
            }
            RenderText(&text_data, "Нажми F2, чтобы вернуться в главное меню", 10.0f, 10.0f, scale, (vec3) { 1.0f, 1.0f, 1.0f });
        }
        else {
            glDisable(GL_DEPTH_TEST);
            glEnable(GL_BLEND);
            glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

            if (renderMenu(window, w, h, &menuState, &triggerTime, &startBtn, &aboutBtn)) {
                int flag = color_Cube(window, &text_data, &rotationList);
                if (flag == 2) {
                    menuState = MENU_IDLE;

                }
                else {
                    break;
                }
            }

            mat4 proj;
            glm_ortho(0.0f, (float)width, 0.0f, (float)height, -1.0f, 1.0f, proj);
            glUseProgram(text_data.text_shader);
            glUniformMatrix4fv(glGetUniformLocation(text_data.text_shader, "projection"), 1, GL_FALSE, (float*)proj);

            float base_scale = 0.25f;
            float scale = base_scale * ((float)height / 1080.0f);
            if (scale < 0.15f) scale = 0.15f;
            if (scale > 0.5f) scale = 0.5f;
            RenderText(&text_data, "Нажми F1 для вызова справки", 10.0f, 10.0f, scale, (vec3) { 1.0f, 1.0f, 1.0f });
        }
        glfwSwapBuffers(window);
    }

    glfwDestroyWindow(window);
    glDeleteVertexArrays(1, &text_data.textVAO);
    glDeleteBuffers(1, &text_data.textVBO);
    glDeleteProgram(text_data.text_shader);
    for (int i = 0; i < 128; i++) {
        glDeleteTextures(1, &text_data.Characters[i].TextureID);
    }
    glfwTerminate();
    free_rotation_list(&rotationList);
    return 0;
}
    