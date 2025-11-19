#include "save_load.h"
CubeColor vec3_to_cube_color(vec3 color) {
    static const vec3 color_vectors[COLOR_COUNT] = 
    {
    {1.0f, 1.0f, 1.0f},
    {1.0f, 1.0f, 0.0f},
    {0.0f, 1.0f, 0.0f},
    {0.0f, 0.0f, 1.0f},
    {1.0f, 0.0f, 0.0f},
    {1.0f, 0.5f, 0.0f},
    {0.5f, 0.5f, 0.5f}
    };

    for (int i = 0; i < COLOR_COUNT; i++) {
        if (fabs(color[0] - color_vectors[i][0]) < 0.01f &&
            fabs(color[1] - color_vectors[i][1]) < 0.01f &&
            fabs(color[2] - color_vectors[i][2]) < 0.01f) {
            return (CubeColor)i;
        }
    }
    return COLOR_GREY;
}

void cube_color_to_vec3(CubeColor c, vec3 out) {
    switch (c) {
    case COLOR_WHITE:
        out[0] = 1.0f; out[1] = 1.0f; out[2] = 1.0f;
        break;
    case COLOR_YELLOW:
        out[0] = 1.0f; out[1] = 1.0f; out[2] = 0.0f;
        break;
    case COLOR_GREEN:
        out[0] = 0.0f; out[1] = 1.0f; out[2] = 0.0f;
        break;
    case COLOR_BLUE:
        out[0] = 0.0f; out[1] = 0.0f; out[2] = 1.0f;
        break;
    case COLOR_RED:
        out[0] = 1.0f; out[1] = 0.0f; out[2] = 0.0f;
        break;
    case COLOR_ORANGE:
        out[0] = 1.0f; out[1] = 0.5f; out[2] = 0.0f;
        break;
    case COLOR_GREY:
    default:
        out[0] = 0.5f; out[1] = 0.5f; out[2] = 0.5f;
        break;
    }
}


void init_rubiks_cube_from_cube(RubiksCube_colour* rubiksCube_colour, individual_cube_color* cube) 
{
    for (int face = 0; face < 6; face++) {
        for (int row = 0; row < 4; row++) {
            for (int col = 0; col < 4; col++) {
                rubiksCube_colour->faces[face][row][col] = COLOR_GREY;
            }
        }
    }

    for (int i = 0; i < CUBES_COUNT; i++) {
        float x = cube[i].model.coordinates[0];
        float y = cube[i].model.coordinates[1];
        float z = cube[i].model.coordinates[2];
        const float epsilon = 0.1f;

        if (fabs(x - 2.5f) < epsilon) {
            int row = 3 - (int)round(y + 0.5f);
            int col = 3 - (int)round(z + 0.5f);
            if (row >= 0 && row < 4 && col >= 0 && col < 4) {
                rubiksCube_colour->faces[3][row][col] = vec3_to_cube_color(cube[i].model.colors_edge[3]);
            }
        }
        if (fabs(z - 2.5f) < epsilon) {
            int row = 3 - (int)round(y + 0.5f);
            int col = (int)round(x + 0.5f);
            if (row >= 0 && row < 4 && col >= 0 && col < 4) {
                rubiksCube_colour->faces[1][row][col] = vec3_to_cube_color(cube[i].model.colors_edge[1]);
            }
        }
        if (fabs(y - 2.5f) < epsilon) {
            int row = (int)round(z + 0.5f);
            int col = (int)round(x + 0.5f);
            if (row >= 0 && row < 4 && col >= 0 && col < 4) {
                rubiksCube_colour->faces[4][row][col] = vec3_to_cube_color(cube[i].model.colors_edge[4]);

            }
        }
        if (fabs(x + 0.5f) < epsilon) {
            int row = 3 - (int)round(y + 0.5f);
            int col = (int)round(z + 0.5f);
            if (row >= 0 && row < 4 && col >= 0 && col < 4) {
                rubiksCube_colour->faces[2][row][col] = vec3_to_cube_color(cube[i].model.colors_edge[2]);

            }
        }
        if (fabs(z + 0.5f) < epsilon) {
            int row = 3 - (int)round(y + 0.5f);
            int col = 3 - (int)round(x + 0.5f);
            if (row >= 0 && row < 4 && col >= 0 && col < 4) {
                rubiksCube_colour->faces[0][row][col] = vec3_to_cube_color(cube[i].model.colors_edge[0]);

            }
        }
        if (fabs(y + 0.5f) < epsilon) {
            int row = 3 - (int)round(z + 0.5f);
            int col = (int)round(x + 0.5f);
            if (row >= 0 && row < 4 && col >= 0 && col < 4) {
                rubiksCube_colour->faces[5][row][col] = vec3_to_cube_color(cube[i].model.colors_edge[5]);

            }
        }
    }
}
void apply_rubiksCube_to_Cube(const RubiksCube_colour* rubiksCube_colour,
    individual_cube_color* Cube)
{
    const float epsilon = 0.1f;
    const float gray[3] = { 0.5f, 0.5f, 0.5f };

    for (int i = 0; i < CUBES_COUNT; i++) {
        float x = Cube[i].model.coordinates[0];
        float y = Cube[i].model.coordinates[1];
        float z = Cube[i].model.coordinates[2];

        for (int f = 0; f < 6; ++f) {
            Cube[i].model.colors_edge[f][0] = gray[0];
            Cube[i].model.colors_edge[f][1] = gray[1];
            Cube[i].model.colors_edge[f][2] = gray[2];
        }

        if (fabsf(x - 2.5f) < epsilon) {
            int row = 3 - (int)roundf(y + 0.5f);
            int col = 3 - (int)roundf(z + 0.5f);
            if (row >= 0 && row < 4 && col >= 0 && col < 4) {
                CubeColor c = rubiksCube_colour->faces[3][row][col];
                vec3 rgb;
                cube_color_to_vec3(c, rgb);
                Cube[i].model.colors_edge[3][0] = rgb[0];
                Cube[i].model.colors_edge[3][1] = rgb[1];
                Cube[i].model.colors_edge[3][2] = rgb[2];
            }
        }

        if (fabsf(z - 2.5f) < epsilon) {
            int row = 3 - (int)roundf(y + 0.5f);
            int col = (int)roundf(x + 0.5f);
            if (row >= 0 && row < 4 && col >= 0 && col < 4) {
                CubeColor c = rubiksCube_colour->faces[1][row][col];
                vec3 rgb;
                cube_color_to_vec3(c, rgb);
                Cube[i].model.colors_edge[1][0] = rgb[0];
                Cube[i].model.colors_edge[1][1] = rgb[1];
                Cube[i].model.colors_edge[1][2] = rgb[2];
            }
        }

        if (fabsf(y - 2.5f) < epsilon) {
            int row = (int)roundf(z + 0.5f);
            int col = (int)roundf(x + 0.5f);
            if (row >= 0 && row < 4 && col >= 0 && col < 4) {
                CubeColor c = rubiksCube_colour->faces[4][row][col];
                vec3 rgb;
                cube_color_to_vec3(c, rgb);
                Cube[i].model.colors_edge[4][0] = rgb[0];
                Cube[i].model.colors_edge[4][1] = rgb[1];
                Cube[i].model.colors_edge[4][2] = rgb[2];
            }
        }

        if (fabsf(x + 0.5f) < epsilon) {
            int row = 3 - (int)roundf(y + 0.5f);
            int col = (int)roundf(z + 0.5f);
            if (row >= 0 && row < 4 && col >= 0 && col < 4) {
                CubeColor c = rubiksCube_colour->faces[2][row][col];
                vec3 rgb;
                cube_color_to_vec3(c, rgb);
                Cube[i].model.colors_edge[2][0] = rgb[0];
                Cube[i].model.colors_edge[2][1] = rgb[1];
                Cube[i].model.colors_edge[2][2] = rgb[2];
            }
        }

        if (fabsf(z + 0.5f) < epsilon) {
            int row = 3 - (int)roundf(y + 0.5f);
            int col = 3 - (int)roundf(x + 0.5f);
            if (row >= 0 && row < 4 && col >= 0 && col < 4) {
                CubeColor c = rubiksCube_colour->faces[0][row][col];
                vec3 rgb;
                cube_color_to_vec3(c, rgb);
                Cube[i].model.colors_edge[0][0] = rgb[0];
                Cube[i].model.colors_edge[0][1] = rgb[1];
                Cube[i].model.colors_edge[0][2] = rgb[2];
            }
        }

        if (fabsf(y + 0.5f) < epsilon) {
            int row = 3 - (int)roundf(z + 0.5f);
            int col = (int)roundf(x + 0.5f);
            if (row >= 0 && row < 4 && col >= 0 && col < 4) {
                CubeColor c = rubiksCube_colour->faces[5][row][col];
                vec3 rgb;
                cube_color_to_vec3(c, rgb);
                Cube[i].model.colors_edge[5][0] = rgb[0];
                Cube[i].model.colors_edge[5][1] = rgb[1];
                Cube[i].model.colors_edge[5][2] = rgb[2];
            }
        }
    }
}




char* my_strdup(const char* s) {
    if (!s) return NULL;
    size_t len = strlen(s) + 1;
    char* copy = (char*)malloc(len);
    if (copy) {
        memcpy(copy, s, len);
    }
    return copy;
}
static void append_rotation(RotationList* list, const char* name) {
    RotationNode* node = (RotationNode*)malloc(sizeof(RotationNode));
    if (!node) return;
    node->rotation_name = my_strdup(name);
    node->next = NULL;
    node->prev = list->tail;
    if (list->tail) {
        list->tail->next = node;
    }
    else {
        list->head = node;
    }
    list->tail = node;
    if (!list->current) {
        list->current = node;
    }
}
void save_cube_state_to_file(const char* filename,
    RubiksCube_colour* rub,
    RotationList* rotation_list)
{
    FILE* f = fopen(filename, "w");
    if (!f) {
        fprintf(stderr, "Не удалось открыть файл на запись: %s\n", filename);
        return;
    }

    for (int face = 0; face < 6; face++) {
        fprintf(f, "FACE %d\n", face);
        for (int row = 0; row < 4; row++) {
            for (int col = 0; col < 4; col++) {
                fprintf(f, "%d ", (int)rub->faces[face][row][col]);
            }
            fprintf(f, "\n");
        }
    }

    // 2. Текущий шаг (сколько ходов уже было выполнено)
    int step_index = 0;
    for (RotationNode* it = rotation_list->head;
        it && it != rotation_list->current;
        it = it->next)
    {
        step_index++;
    }
    fprintf(f, "CURRENT_STEP %d\n", step_index);

    // 3. Блок MOVES
    fprintf(f, "MOVES\n");
    for (RotationNode* it = rotation_list->head; it; it = it->next) {
        fprintf(f, "%s\n", it->rotation_name);
    }

    // 4. Блок SNAPSHOTS
    fprintf(f, "SNAPSHOTS\n");
    for (RotationNode* it = rotation_list->head; it; it = it->next) {
        // пишем маркер для каждого узла, чтобы при загрузке сопоставлять
        fprintf(f, "SNAPSHOT %s\n", it->rotation_name);
        for (int face = 0; face < 6; face++) {
            for (int row = 0; row < 4; row++) {
                for (int col = 0; col < 4; col++) {
                    fprintf(f, "%d ", (int)it->snapshot.faces[face][row][col]);
                }
                fprintf(f, "\n");
            }
        }
    }


    fclose(f);
    printf("Saved cube state and %d moves to \"%s\", current step=%d\n",
        rotation_list->solution_count,
        filename,
        step_index);
}

bool load_cube_state_from_file(const char* filename,
    RubiksCube_colour* rub,
    RotationList* rotation_list, 
    int* stopped_index)
{
    static const char* const allowed_rotations[] = {
        "R","R'","R2","r","r'","r2",
        "L","L'","L2","l","l'","l2",
        "U","U'","U2","u","u'","u2",
        "D","D'","D2","d","d'","d2",
        "F","F'","F2","f","f'","f2",
        "B","B'","B2","b","b'","b2",
        NULL
    };

    FILE* f = fopen(filename, "r");
    if (!f) {
        return false;
    }
    free_rotation_list(rotation_list);

    char line[128];
    int face = -1, idx = 0, step_count = 0;
    bool reading_moves = false;
    bool found_snapshots = false;

    while (fgets(line, sizeof(line), f)) {
        line[strcspn(line, "\n")] = '\0';

        if (strcmp(line, "SNAPSHOTS") == 0) {
            found_snapshots = true;
            break;
        }

        if (!reading_moves) {
            if (!strncmp(line, "FACE ", 5)) {
                char* endptr;
                errno = 0;
                long v = strtol(line + 5, &endptr, 10);
                if (endptr == line + 5 || errno != 0 || v < 0 || v > 5) {
                    fclose(f);
                    return false;
                }
                face = (int)v;
                idx = 0;
                continue;
            }
            if (face >= 0 && idx < 16) {
                char* p = line;
                for (int col = 0; col < 4; col++) {
                    char* endptr;
                    errno = 0;
                    long c = strtol(p, &endptr, 10);
                    if (endptr == p || errno != 0 || c < 0 || c >= COLOR_COUNT) {
                        fclose(f);
                        return false;
                    }
                    rub->faces[face][idx / 4][idx % 4] = (CubeColor)c;
                    idx++;
                    p = endptr;
                    while (*p == ' ') p++;
                }
                if (idx >= 16) face = -1;
                continue;
            }
            // --- блок CURRENT_STEP N ---
            if (!strncmp(line, "CURRENT_STEP ", 13)) {
                char* endptr;
                errno = 0;
                long v = strtol(line + 13, &endptr, 10);
                if (endptr == line + 13 || errno != 0 || v < 0) {
                    fclose(f);
                    return false;
                }
                step_count = (int)v;
                continue;
            }
            if (!strcmp(line, "MOVES")) {
                reading_moves = true;
                continue;
            }
        }
        else {
            if (line[0] == '\0') {
                continue;
            }
            bool ok = false;
            for (int i = 0; allowed_rotations[i]; i++) {
                if (strcmp(line, allowed_rotations[i]) == 0) {
                    ok = true;
                    break;
                }
            }
            if (!ok) {
                fclose(f);
                return false;
            }

            RotationNode* node = malloc(sizeof(*node));
            if (!node) {
                perror("malloc");
                fclose(f);
                return false;
            }
            // копируем строку через my_strdup, как у тебя есть
            node->rotation_name = my_strdup(line);
            if (!node->rotation_name) {
                free(node);
                fclose(f);
                return false;
            }
            node->next = NULL;
            node->prev = rotation_list->tail;

            if (!rotation_list->head) {
                rotation_list->head = rotation_list->tail = rotation_list->current = node;
            }
            else {
                rotation_list->tail->next = node;
                rotation_list->tail = node;
            }
            rotation_list->solution_count++;
        }
    }

    if (!found_snapshots) {
        fclose(f);
        return false;
    }

    RotationNode* it = rotation_list->head;
    while (it) {
        if (!fgets(line, sizeof(line), f)) {
            fclose(f);
            return false;
        }
        line[strcspn(line, "\n")] = '\0';

        // формируем строку "SNAPSHOT <name>"
        char expected[64];
        snprintf(expected, sizeof(expected), "SNAPSHOT %s", it->rotation_name);
        if (strcmp(line, expected) != 0) {
            fclose(f);
            return false;
        }

        // читаем 6×4×4 цифры
        for (int fidx = 0; fidx < 6; ++fidx) {
            for (int row = 0; row < 4; ++row) {
                if (!fgets(line, sizeof(line), f)) {
                    fclose(f);
                    return false;
                }
                char* p = line;
                for (int col = 0; col < 4; ++col) {
                    char* endptr;
                    errno = 0;
                    long c = strtol(p, &endptr, 10);
                    if (endptr == p || errno != 0 || c < 0 || c >= COLOR_COUNT) {
                        fclose(f);
                        return false;
                    }
                    it->snapshot.faces[fidx][row][col] = (CubeColor)c;
                    p = endptr;
                    while (*p == ' ') p++;
                }
            }
        }

        it = it->next;
    }

    fclose(f);

    if (step_count > rotation_list->solution_count) {
        return false;
    }
    RotationNode* cur = rotation_list->head;
    for (int i = 0; i < step_count && cur; i++) {
        cur = cur->next;
    }
    int index = 1; // Индексы начинаются с 1
    for (int i = 0; i < step_count && cur; i++) {
        cur = cur->next;
        index++;
    }
    rotation_list->current = cur;

    // Обновляем stopped_index
    if (cur != NULL) {
        *stopped_index = index;
    }
    else {
        *stopped_index = -1;
    }
    rotation_list->current = cur;
    return true;
}