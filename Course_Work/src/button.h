#ifndef BUTTON_H
#define BUTTON_H
#include "rubik_types.h"
#include "shader.h"
GLuint loadTexture(const char* filepath);
void initImageButton(ImageButton* btn, char* vsPath, char* fsPath, const char* imagePath, const char* pressedImagePath, float xMin, float xMax, float yMin, float yMax);
void drawImageButton(ImageButton* btn, GLuint currentTexture);
bool isInsideImageButton(ImageButton* btn, float x, float y);
bool renderMenu(GLFWwindow* window, int width, int height, MenuState* state, double* triggerTime, ImageButton* startBtn, ImageButton* aboutBtn);
#endif