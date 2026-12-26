#ifndef SKYBOX_H
#define SKYBOX_H

#include <GL/gl.h>

enum SkyboxFace
{
    SKYBOX_NEGATIVE_X,
    SKYBOX_POSITIVE_X,
    SKYBOX_FLOOR,
    SKYBOX_CEILING,
    SKYBOX_NEGATIVE_Z,
    SKYBOX_POSITIVE_Z,
    SKYBOX_FACE_COUNT
};

bool initializeSkybox();
bool drawSkybox();

#endif
