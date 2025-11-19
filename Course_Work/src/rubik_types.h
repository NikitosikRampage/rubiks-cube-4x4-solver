#ifndef RUBIK_TYPES_H
#define RUBIK_TYPES_H

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <cglm/cglm.h>
#define CHAR_MAP_SIZE 2048

typedef struct {
    GLuint TextureID;
    vec2 Size;
    vec2 Bearing;
    unsigned int Advance;
} Character;

typedef struct {
    GLuint textVAO;
    GLuint textVBO;
    GLuint text_shader;
    Character Characters[CHAR_MAP_SIZE];
} TextRenderData;

typedef enum {
    MENU_IDLE,
    MENU_START,
    MENU_ABOUT,
    MENU_HELP
} MenuState;

typedef struct
{
    vec3 coordinates;
    vec3 colors_edge[6];
} model_cube_information;

typedef struct
{
    vec2 coordinates;
    vec3 color;
} square_information;

typedef union
{
    model_cube_information model;
    square_information square;
}individual_cube_color;

typedef struct
{
    individual_cube_color* cubes;
    GLuint VBO;
    vec3 current_color;
    float square_size;
} cross;


typedef enum {
    COLOR_WHITE,   
    COLOR_YELLOW, 
    COLOR_GREEN,   
    COLOR_BLUE,   
    COLOR_RED,     
    COLOR_ORANGE,  
    COLOR_GREY,   
    COLOR_COUNT
} CubeColor;


typedef enum {
    BACK,
    FRONT,
    LEFT,
    RIGHT,
    UP,
    DOWN
} Face;


typedef struct 
{
    GLuint shaderProgram;
    GLuint textureID;        
    GLuint pressedTextureID; 
    float xMin, xMax, yMin, yMax;
    GLuint VAO, VBO;
} ImageButton;

typedef struct 
{
    CubeColor faces[6][4][4]; 
} RubiksCube_colour;

typedef enum {
    UFR,
    UFL,
    UBR,
    UBL,
    DFR,
    DFL,
    DBR,
    DBL,
    NOT_Foud_ANG
} angel_Cube_type;

typedef enum {
    FL,
    FR,
    FD,
    BL,
    LD,
    RB,
    RD,
    BD
} edges_Cube_type;

typedef enum {
    GREEN_RED,
    RED_BLUE,
    GREEN_ORANGE,
    BLUE_ORANGE,
    YELLOW_RED,
    YELLOW_BLUE,
    YELLOW_ORANGE,
    YELLOW_GREEN,
} double_color;

typedef struct 
{
    angel_Cube_type target;
    CubeColor color1, color2;
} TargetCorner;
typedef struct RotationNode {
    char* rotation_name;
    RubiksCube_colour snapshot;
    struct RotationNode* next;
    struct RotationNode* prev;
} RotationNode;
typedef struct {
    RotationNode* head;
    RotationNode* tail;
    RotationNode* current;
    int solution_count;
    RubiksCube_colour initial_state;
    RubiksCube_colour solved_state;
    bool isPlayingSequence;
    int active_index;
} RotationList;




#endif