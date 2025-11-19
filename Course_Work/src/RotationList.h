#ifndef ROTATIONLIST_H
#define ROTATIONLIST_H
#include "rubik_types.h"
#include "rubik_rotations_2D.h"


// Инициализация списка поворотов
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

    node->rotation_name = (char*)malloc(strlen(rotation_name) + 1);
    if (node->rotation_name == NULL) {
        free(node);
        exit(1);
    }

    strcpy(node->rotation_name, rotation_name);
    node->next = NULL;
    node->prev = list->tail;

    // Если список пуст, сохраняем начальное состояние
    if (list->head == NULL) {
        list->head = node;
        list->tail = node;
        list->current = node;
        memcpy(&list->initial_state, cube, sizeof(RubiksCube_colour)); // Сохраняем начальное состояние
    }
    else {
        list->tail->next = node;
        list->tail = node;
        if (list->current == NULL) list->current = node;
    }

    // Применяем поворот
    apply_rotation_by_name(cube, rotation_name);

    // Сохраняем состояние после поворота в узел
    memcpy(&node->snapshot, cube, sizeof(RubiksCube_colour));

    // Обновляем конечное состояние
    memcpy(&list->solved_state, cube, sizeof(RubiksCube_colour));

    list->solution_count++;


    printf("add_rotation: %s, solution_count: %d\n", node->rotation_name, list->solution_count);
}

// Освобождение памяти для списка поворотов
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


#endif 
