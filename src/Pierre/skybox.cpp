#include "skybox.h"
#include <texture.h>

namespace
{
GLuint faceTextures[SKYBOX_FACE_COUNT] = {};
bool skyboxInitialized = false;

struct SkyboxVertex
{
    GLfloat x, y, z;
    GLfloat u, v;
};

void drawTexturedFace(GLuint texture, const SkyboxVertex vertices[4], GLfloat uvInset = 0.0f)
{
    glBindTexture(GL_TEXTURE_2D, texture);
    glBegin(GL_QUADS);
    for (int i = 0; i < 4; ++i)
    {
        glTexCoord2f(
            uvInset + vertices[i].u * (1.0f - 2.0f * uvInset),
            uvInset + vertices[i].v * (1.0f - 2.0f * uvInset));
        glVertex3f(vertices[i].x, vertices[i].y, vertices[i].z);
    }
    glEnd();
}

void clampTextureEdges(GLuint texture)
{
    glBindTexture(GL_TEXTURE_2D, texture);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
}
}

bool initializeSkybox()
{
    if (skyboxInitialized)
        return true;

    const int sandTexture = LoadTexture("assets/skybox/sand.bmp");
    if (sandTexture < 0)
        return false;

    const int wallTexture = LoadTexture("assets/skybox/background-1.bmp");
    if (wallTexture < 0)
    {
        const GLuint loadedSandTexture = static_cast<GLuint>(sandTexture);
        glDeleteTextures(1, &loadedSandTexture);
        return false;
    }

    faceTextures[SKYBOX_FLOOR] = static_cast<GLuint>(sandTexture);
    faceTextures[SKYBOX_NEGATIVE_X] = static_cast<GLuint>(wallTexture);
    faceTextures[SKYBOX_POSITIVE_X] = static_cast<GLuint>(wallTexture);
    faceTextures[SKYBOX_NEGATIVE_Z] = static_cast<GLuint>(wallTexture);
    faceTextures[SKYBOX_POSITIVE_Z] = static_cast<GLuint>(wallTexture);
    clampTextureEdges(faceTextures[SKYBOX_FLOOR]);
    clampTextureEdges(faceTextures[SKYBOX_NEGATIVE_X]);
    skyboxInitialized = true;
    return true;
}

bool drawSkybox()
{
    if (!skyboxInitialized)
        return false;

    static const SkyboxVertex faces[SKYBOX_FACE_COUNT][4] = {
        { // Negative X wall; inward normal points toward positive X.
            {-1000.0f, 0.0f, -1000.0f, 0.0f, 0.0f},
            {-1000.0f, 2000.0f, -1000.0f, 0.0f, 1.0f},
            {-1000.0f, 2000.0f, 1000.0f, 1.0f, 1.0f},
            {-1000.0f, 0.0f, 1000.0f, 1.0f, 0.0f}
        },
        { // Positive X wall; inward normal points toward negative X.
            {1000.0f, 0.0f, 1000.0f, 0.0f, 0.0f},
            {1000.0f, 2000.0f, 1000.0f, 0.0f, 1.0f},
            {1000.0f, 2000.0f, -1000.0f, 1.0f, 1.0f},
            {1000.0f, 0.0f, -1000.0f, 1.0f, 0.0f}
        },
        { // Floor; inward normal points upward.
            {-1000.0f, 0.0f, -1000.0f, 0.0f, 0.0f},
            {-1000.0f, 0.0f, 1000.0f, 0.0f, 1.0f},
            {1000.0f, 0.0f, 1000.0f, 1.0f, 1.0f},
            {1000.0f, 0.0f, -1000.0f, 1.0f, 0.0f}
        },
        { // Ceiling; inward normal points downward.
            {-1000.0f, 2000.0f, 1000.0f, 0.0f, 0.0f},
            {-1000.0f, 2000.0f, -1000.0f, 0.0f, 1.0f},
            {1000.0f, 2000.0f, -1000.0f, 1.0f, 1.0f},
            {1000.0f, 2000.0f, 1000.0f, 1.0f, 0.0f}
        },
        { // Negative Z wall; inward normal points toward positive Z.
            {-1000.0f, 0.0f, -1000.0f, 0.0f, 0.0f},
            {1000.0f, 0.0f, -1000.0f, 1.0f, 0.0f},
            {1000.0f, 2000.0f, -1000.0f, 1.0f, 1.0f},
            {-1000.0f, 2000.0f, -1000.0f, 0.0f, 1.0f}
        },
        { // Positive Z wall; inward normal points toward negative Z.
            {1000.0f, 0.0f, 1000.0f, 0.0f, 0.0f},
            {-1000.0f, 0.0f, 1000.0f, 1.0f, 0.0f},
            {-1000.0f, 2000.0f, 1000.0f, 1.0f, 1.0f},
            {1000.0f, 2000.0f, 1000.0f, 0.0f, 1.0f}
        }
    };

    glPushAttrib(GL_ENABLE_BIT | GL_TEXTURE_BIT | GL_CURRENT_BIT | GL_DEPTH_BUFFER_BIT);
    glEnable(GL_TEXTURE_2D);
    glDisable(GL_LIGHTING);
    glDepthFunc(GL_LEQUAL);
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);

    for (int face = 0; face < SKYBOX_FACE_COUNT; ++face)
    {
        if (faceTextures[face] != 0)
        {
            const GLfloat uvInset = face == SKYBOX_FLOOR ? 0.0f : 0.005f;
            drawTexturedFace(faceTextures[face], faces[face], uvInset);
        }
    }

    glPopAttrib();
    return true;
}
