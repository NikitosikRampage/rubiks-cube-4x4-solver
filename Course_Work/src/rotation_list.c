#include"rotation_list.h"
void init_rotation_list(RotationList* list) {
    list->head = NULL;
    list->tail = NULL;
    list->current = NULL;
    list->solution_count = 0;
    list->isPlayingSequence = false;
}
void add_rotation(RotationList* list, const char* rotation_name, RubiksCube_colour* cube) {
    RotationNode* node = (RotationNode*)malloc(sizeof(RotationNode));
    if (node == NULL) {
        exit(1);
    }

    size_t name_len = strlen(rotation_name) + 1;
    node->rotation_name = (char*)malloc(name_len);
    if (node->rotation_name == NULL) {
        free(node);
        exit(1);
    }

    memcpy(node->rotation_name, rotation_name, name_len);  // копируем строку с '\0'
    node->next = NULL;
    node->prev = list->tail;

    if (list->head == NULL) {
        list->head = node;
        list->tail = node;
        list->current = node;
        memcpy(&list->initial_state, cube, sizeof(RubiksCube_colour));
    }
    else {
        list->tail->next = node;
        list->tail = node;
        if (list->current == NULL) list->current = node;
    }

    apply_rotation_by_name(cube, rotation_name);

    memcpy(&node->snapshot, cube, sizeof(RubiksCube_colour));
    memcpy(&list->solved_state, cube, sizeof(RubiksCube_colour));

    list->solution_count++;
}

void free_rotation_list(RotationList* list) {
    RotationNode* current = list->head;
    while (current != NULL) {
        RotationNode* next = current->next;
        free(current->rotation_name);
        free(current);
        current = next;
    }
    list->head = NULL;
    list->tail = NULL;
    list->current = NULL;
    list->solution_count = 0;
    list->isPlayingSequence = false;
    list->active_index = 0;
    list->isPlayingSequence = false;
}