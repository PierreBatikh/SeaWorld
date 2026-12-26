#include "camera.h"

#include <GL/gl.h>
#include <GL/glu.h>
#include <cmath>

namespace
{
const double movementSpeed = 300.0;
const double mouseSensitivity = 0.005;
const double maxPitch = 1.5533430342749532;
const double skyboxMargin = 10.0;

struct CameraState
{
    double x = 0.0;
    double y = 1000.0;
    double z = 0.0;
    double yaw = 0.0;
    double pitch = 0.0;
    double cursorX = 0.0;
    double cursorY = 0.0;
    bool dragging = false;
};

CameraState camera;

double clampToSkybox(double position, double minimum, double maximum)
{
    if (position < minimum + skyboxMargin)
        return minimum + skyboxMargin;
    if (position > maximum - skyboxMargin)
        return maximum - skyboxMargin;
    return position;
}

void keepCameraInsideSkybox()
{
    camera.x = clampToSkybox(camera.x, -1000.0, 1000.0);
    camera.y = clampToSkybox(camera.y, 0.0, 2000.0);
    camera.z = clampToSkybox(camera.z, -1000.0, 1000.0);
}

void cursorPositionCallback(GLFWwindow*, double x, double y)
{
    if (!camera.dragging)
    {
        camera.cursorX = x;
        camera.cursorY = y;
        return;
    }

    camera.yaw += (x - camera.cursorX) * mouseSensitivity;
    camera.pitch -= (y - camera.cursorY) * mouseSensitivity;
    camera.cursorX = x;
    camera.cursorY = y;

    if (camera.pitch > maxPitch)
        camera.pitch = maxPitch;
    else if (camera.pitch < -maxPitch)
        camera.pitch = -maxPitch;
}

void mouseButtonCallback(GLFWwindow* window, int button, int action, int)
{
    if (button != GLFW_MOUSE_BUTTON_LEFT)
        return;

    if (action == GLFW_PRESS)
    {
        camera.dragging = true;
        glfwGetCursorPos(window, &camera.cursorX, &camera.cursorY);
    }
    else if (action == GLFW_RELEASE)
    {
        camera.dragging = false;
    }
}
}

void initializeCamera(GLFWwindow* window)
{
    camera = CameraState{};
    glfwSetCursorPosCallback(window, cursorPositionCallback);
    glfwSetMouseButtonCallback(window, mouseButtonCallback);
}

void updateCamera(GLFWwindow* window, double deltaSeconds)
{
    if (glfwGetKey(window, GLFW_KEY_R) == GLFW_PRESS)
    {
        resetCamera();
        return;
    }

    if (deltaSeconds < 0.0)
        return;
    if (deltaSeconds > 0.1)
        deltaSeconds = 0.1;

    const double movement = movementSpeed * deltaSeconds;
    if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS)
        camera.x -= movement;
    if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS)
        camera.x += movement;
    if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS)
        camera.z -= movement;
    if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS)
        camera.z += movement;
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
        camera.y += movement;
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
        camera.y -= movement;

    keepCameraInsideSkybox();
}

void applyCamera()
{
    const double cosPitch = std::cos(camera.pitch);
    const double directionX = cosPitch * std::sin(camera.yaw);
    const double directionY = std::sin(camera.pitch);
    const double directionZ = -cosPitch * std::cos(camera.yaw);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    gluLookAt(camera.x, camera.y, camera.z,
              camera.x + directionX,
              camera.y + directionY,
              camera.z + directionZ,
              0.0, 1.0, 0.0);
}

void resetCamera()
{
    camera.x = 0.0;
    camera.y = 1000.0;
    camera.z = 0.0;
    camera.yaw = 0.0;
    camera.pitch = 0.0;
}
