#include "cube_rotate_model.h"
void rotateZ(float angle, individual_cube_color* Cube, float* type) 
{
    vec3 rubiksCubeCenter = { 1.0f, 1.0f, 1.0f };
    vec3 upperFaceCenter = { rubiksCubeCenter[0], rubiksCubeCenter[1], *type };

    mat4 rotation;
    glm_mat4_identity(rotation);

    mat4 translateToOrigin, translateBack;
    glm_mat4_identity(translateToOrigin);
    glm_mat4_identity(translateBack);

    glm_translate(translateToOrigin, (vec3) { -upperFaceCenter[0], -upperFaceCenter[1], -upperFaceCenter[2] });
    glm_translate(translateBack, upperFaceCenter);

    mat4 rotateZ;
    glm_mat4_identity(rotateZ);
    glm_rotate(rotateZ, glm_rad(angle), (vec3) { 0.0f, 0.0f, 1.0f });

    mat4 transformation;
    glm_mat4_identity(transformation);
    glm_mat4_mul(translateBack, rotateZ, transformation);
    glm_mat4_mul(transformation, translateToOrigin, transformation);

    for (int i = 0; i < CUBES_COUNT; i++) 
    {
        if (fabs(Cube[i].model.coordinates[2] - *type) < 0.01f) {
            vec4 pos = { Cube[i].model.coordinates[0], Cube[i].model.coordinates[1], Cube[i].model.coordinates[2], 1.0f };
            glm_mat4_mulv(transformation, pos, pos);
            Cube[i].model.coordinates[0] = pos[0];
            Cube[i].model.coordinates[1] = pos[1];
            Cube[i].model.coordinates[2] = pos[2];

        }
    }
}
void rotateY(float angle, individual_cube_color* Cube, float* type) 
{
    vec3 rubiksCubeCenter = { 1.0f, 1.0f, 1.0f };
    vec3 upperFaceCenter = { rubiksCubeCenter[0], *type, rubiksCubeCenter[2] };

    mat4 rotation;
    glm_mat4_identity(rotation);

    mat4 translateToOrigin, translateBack;
    glm_mat4_identity(translateToOrigin);
    glm_mat4_identity(translateBack);

    glm_translate(translateToOrigin, (vec3) { -upperFaceCenter[0], -upperFaceCenter[1], -upperFaceCenter[2] });
    glm_translate(translateBack, upperFaceCenter);

    mat4 rotateY;
    glm_mat4_identity(rotateY);
    glm_rotate(rotateY, glm_rad(angle), (vec3) { 0.0f, 1.0f, 0.0f });

    mat4 transformation;
    glm_mat4_identity(transformation);
    glm_mat4_mul(translateBack, rotateY, transformation);
    glm_mat4_mul(transformation, translateToOrigin, transformation);

    for (int i = 0; i < CUBES_COUNT; i++) 
    {
        if (fabs(Cube[i].model.coordinates[1] - *type) < 0.01f) {
            vec4 pos = { Cube[i].model.coordinates[0], Cube[i].model.coordinates[1], Cube[i].model.coordinates[2], 1.0f };
            glm_mat4_mulv(transformation, pos, pos);
            Cube[i].model.coordinates[0] = pos[0];
            Cube[i].model.coordinates[1] = pos[1];
            Cube[i].model.coordinates[2] = pos[2];

        }
    }
}

void rotateX(float angle, individual_cube_color* Cube, float* type) 
{
    vec3 rubiksCubeCenter = { 1.0f, 1.0f, 1.0f };
    vec3 frontFaceCenter = { *type, rubiksCubeCenter[1], rubiksCubeCenter[2] };

    mat4 rotation;
    glm_mat4_identity(rotation);

    mat4 translateToOrigin, translateBack;
    glm_mat4_identity(translateToOrigin);
    glm_mat4_identity(translateBack);

    glm_translate(translateToOrigin, (vec3) { -frontFaceCenter[0], -frontFaceCenter[1], -frontFaceCenter[2] });
    glm_translate(translateBack, frontFaceCenter);

    mat4 rotateX;
    glm_mat4_identity(rotateX);
    glm_rotate(rotateX, glm_rad(angle), (vec3) { 1.0f, 0.0f, 0.0f });

    mat4 transformation;
    glm_mat4_identity(transformation);
    glm_mat4_mul(translateBack, rotateX, transformation);
    glm_mat4_mul(transformation, translateToOrigin, transformation);

    for (int i = 0; i < CUBES_COUNT; i++) {
        if (fabs(Cube[i].model.coordinates[0] - *type) < 0.01f) {
            vec4 pos = { Cube[i].model.coordinates[0], Cube[i].model.coordinates[1], Cube[i].model.coordinates[2], 1.0f };
            glm_mat4_mulv(transformation, pos, pos);
            Cube[i].model.coordinates[0] = pos[0];
            Cube[i].model.coordinates[1] = pos[1];
            Cube[i].model.coordinates[2] = pos[2];
        }
    }
}
