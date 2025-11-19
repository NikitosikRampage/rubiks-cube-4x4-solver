#include "button.h"
#include <ft2build.h>
#include FT_FREETYPE_H
#define STB_IMAGE_IMPLEMENTATION
#include "stb/stb_image.h"
GLuint loadTexture(const char* filepath)
{
    int w, h, channels;
    unsigned char* data = stbi_load(filepath, &w, &h, &channels, 4);
    if (!data) 
    {
        return 0;
    }
    GLuint tex;
    glGenTextures(1, &tex);
    glBindTexture(GL_TEXTURE_2D, tex);

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, w, h, 0,
        GL_RGBA, GL_UNSIGNED_BYTE, data);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    stbi_image_free(data);
    glBindTexture(GL_TEXTURE_2D, 0);
    return tex;
}
void initImageButton(ImageButton* btn,
    char* vsPath, char* fsPath,
    const char* imagePath, const char* pressedImagePath,
    float xMin, float xMax, float yMin, float yMax)
{
    btn->shaderProgram = Shader_CreateProgramm(vsPath, fsPath);
    if (!btn->shaderProgram) 
    {
        exit(EXIT_FAILURE);
    }

    btn->textureID = loadTexture(imagePath);
    btn->pressedTextureID = loadTexture(pressedImagePath);
    if (!btn->textureID || !btn->pressedTextureID) 
    {
        exit(EXIT_FAILURE);
    }

    btn->xMin = xMin;
    btn->xMax = xMax;
    btn->yMin = yMin;
    btn->yMax = yMax;

    float vertices[] = {
        xMin, yMax, 0.0f, 0.0f,
        xMin, yMin, 0.0f, 1.0f,
        xMax, yMin, 1.0f, 1.0f,
        xMin, yMax, 0.0f, 0.0f,
        xMax, yMin, 1.0f, 1.0f,
        xMax, yMax, 1.0f, 0.0f
    };

    glGenVertexArrays(1, &btn->VAO);
    glGenBuffers(1, &btn->VBO);

    glBindVertexArray(btn->VAO);
    glBindBuffer(GL_ARRAY_BUFFER, btn->VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)(2 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindVertexArray(0);
}

void drawImageButton(ImageButton* btn, GLuint currentTexture)
{
    glUseProgram(btn->shaderProgram);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, currentTexture);
    glUniform1i(glGetUniformLocation(btn->shaderProgram, "buttonTexture"), 0);

    glBindVertexArray(btn->VAO);
    glDrawArrays(GL_TRIANGLES, 0, 6);
    glBindVertexArray(0);
    glBindTexture(GL_TEXTURE_2D, 0);
    glUseProgram(0);
}

bool isInsideImageButton(ImageButton* btn, float x, float y) 
{
    float btnXMin = fminf(btn->xMin, btn->xMax);
    float btnXMax = fmaxf(btn->xMin, btn->xMax);
    float btnYMin = fminf(btn->yMin, btn->yMax);
    float btnYMax = fmaxf(btn->yMin, btn->yMax);
    return (x >= btnXMin && x <= btnXMax && y >= btnYMin && y <= btnYMax);
}
bool renderMenu(GLFWwindow* window, int width, int height,
    MenuState* state, double* triggerTime,
    ImageButton* startBtn, ImageButton* aboutBtn)
{
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    double xpos, ypos;
    glfwGetCursorPos(window, &xpos, &ypos);
    int mouseState = glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT);

    float x = (float)((xpos / width) * 2.0 - 1.0);
    float y = (float)(1.0 - (ypos / height) * 2.0);

    if (mouseState == GLFW_PRESS && *state == MENU_IDLE) {
        if (isInsideImageButton(startBtn, x, y)) {
            *state = MENU_START;
            *triggerTime = glfwGetTime();
        }
        else if (isInsideImageButton(aboutBtn, x, y)) {
            *state = MENU_ABOUT;
            *triggerTime = glfwGetTime();
        }
    }

    GLuint startTexture = (*state == MENU_START && glfwGetTime() - *triggerTime < 0.2)
        ? startBtn->pressedTextureID : startBtn->textureID;
    GLuint aboutTexture = (*state == MENU_ABOUT && glfwGetTime() - *triggerTime < 0.2)
        ? aboutBtn->pressedTextureID : aboutBtn->textureID;

    drawImageButton(startBtn, startTexture);
    drawImageButton(aboutBtn, aboutTexture);

    if (*state != MENU_IDLE && glfwGetTime() - *triggerTime >= 0.2) {
        if (*state == MENU_START) {
            return true;
        }
        else if (*state == MENU_ABOUT) {
            return false;
        }
    }

    return false;
}
