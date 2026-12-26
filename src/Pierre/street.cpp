#include "street.h"

#include <GL/gl.h>
#include <algorithm>
#include <cmath>

namespace
{
const float skyboxHalfExtent = 1000.0f;
const float streetHeight = 2.0f;
const float laneMarkingHeight = 0.1f;

void emitPrism(float minX, float maxX, float minZ, float maxZ,
               float bottomY, float topY)
{
    glVertex3f(minX, topY, minZ);
    glVertex3f(minX, topY, maxZ);
    glVertex3f(maxX, topY, maxZ);
    glVertex3f(maxX, topY, minZ);

    glVertex3f(minX, bottomY, minZ);
    glVertex3f(minX, bottomY, maxZ);
    glVertex3f(minX, topY, maxZ);
    glVertex3f(minX, topY, minZ);

    glVertex3f(maxX, bottomY, minZ);
    glVertex3f(maxX, topY, minZ);
    glVertex3f(maxX, topY, maxZ);
    glVertex3f(maxX, bottomY, maxZ);

    glVertex3f(minX, bottomY, minZ);
    glVertex3f(minX, topY, minZ);
    glVertex3f(maxX, topY, minZ);
    glVertex3f(maxX, bottomY, minZ);

    glVertex3f(minX, bottomY, maxZ);
    glVertex3f(maxX, bottomY, maxZ);
    glVertex3f(maxX, topY, maxZ);
    glVertex3f(minX, topY, maxZ);
}

void drawPrism(float minX, float maxX, float minZ, float maxZ,
               float bottomY, float topY)
{
    glBegin(GL_QUADS);
    emitPrism(minX, maxX, minZ, maxZ, bottomY, topY);
    glEnd();
}

void drawDashedLane(bool alongX, float start, float end, float halfMarkingWidth,
                    float dashLength, float dashGap, float bottomY, float height)
{
    glBegin(GL_QUADS);
    for (float position = start; position < end; position += dashLength + dashGap)
    {
        const float dashEnd = std::min(position + dashLength, end);
        if (alongX)
            emitPrism(position, dashEnd, -halfMarkingWidth, halfMarkingWidth,
                      bottomY, bottomY + height);
        else
            emitPrism(-halfMarkingWidth, halfMarkingWidth, position, dashEnd,
                      bottomY, bottomY + height);
    }
    glEnd();
}
}

bool drawStreet(float width)
{
    if (!std::isfinite(width) || width <= 0.0f || width > 2.0f * skyboxHalfExtent)
        return false;

    const float halfWidth = width * 0.5f;
    const float markingWidth = std::min(width * 0.04f, 4.0f);
    const float halfMarkingWidth = markingWidth * 0.5f;
    const float dashLength = std::min(width * 0.3f, 30.0f);
    const float dashGap = dashLength;

    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_TEXTURE_BIT | GL_DEPTH_BUFFER_BIT);
    glDisable(GL_TEXTURE_2D);
    glDisable(GL_LIGHTING);
    glDepthFunc(GL_LEQUAL);

    glColor3f(0.0f, 0.0f, 0.0f);
    drawPrism(-skyboxHalfExtent, skyboxHalfExtent, -halfWidth, halfWidth, 0.0f, streetHeight);
    drawPrism(-halfWidth, halfWidth, -skyboxHalfExtent, skyboxHalfExtent, 0.0f, streetHeight);

    glColor3f(1.0f, 1.0f, 1.0f);
    drawDashedLane(true, -skyboxHalfExtent, -halfWidth, halfMarkingWidth, dashLength, dashGap,
                   streetHeight, laneMarkingHeight);
    drawDashedLane(true, halfWidth, skyboxHalfExtent, halfMarkingWidth, dashLength, dashGap,
                   streetHeight, laneMarkingHeight);
    drawDashedLane(false, -skyboxHalfExtent, -halfWidth, halfMarkingWidth, dashLength, dashGap,
                   streetHeight, laneMarkingHeight);
    drawDashedLane(false, halfWidth, skyboxHalfExtent, halfMarkingWidth, dashLength, dashGap,
                   streetHeight, laneMarkingHeight);

    glPopAttrib();
    return true;
}