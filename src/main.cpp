#include <cstdio>
#include <GL/gl.h>
#include <GL/glu.h>
#include <GLFW/glfw3.h>
#include <string>
#include<texture.h>
#include<math3d.h>
#include<stb_image.h> // instead of windows.h for bitmapping textures
#include "Pierre/skybox.h"
#include "Pierre/camera.h"
#include "Pierre/street.h"

using namespace std;

namespace
{
void updateProjection(GLFWwindow*, int width, int height)
{
    if (width <= 0 || height <= 0)
        return;

    glViewport(0, 0, width, height);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(70.0, static_cast<double>(width) / height, 0.1, 4000.0);
    glMatrixMode(GL_MODELVIEW);
}
}

int main() {
    string name_of_window = "Computer Graphics Capstone Project"; // Kamp Koral
    const float streetWidth = 300.0f;
    if (!glfwInit()) return -1;

    glfwWindowHint(GLFW_DEPTH_BITS, 24);
    GLFWwindow* window = glfwCreateWindow(800, 600, name_of_window.c_str(), NULL, NULL);
    if (!window) {
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, updateProjection);
    int framebufferWidth = 0;
    int framebufferHeight = 0;
    glfwGetFramebufferSize(window, &framebufferWidth, &framebufferHeight);
    updateProjection(window, framebufferWidth, framebufferHeight);

    initializeCamera(window);
    if (!initializeSkybox()) {
        glfwDestroyWindow(window);
        glfwTerminate();
        return -1;
    }

    glEnable(GL_DEPTH_TEST);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    double previousFrameTime = glfwGetTime();
    while (!glfwWindowShouldClose(window)) {
        const double currentFrameTime = glfwGetTime();
        updateCamera(window, currentFrameTime - previousFrameTime);
        previousFrameTime = currentFrameTime;

        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // we code here
        applyCamera();
        drawSkybox();
        if (!drawStreet(streetWidth)) {
            std::fprintf(stderr, "Street width must be greater than 0 and at most 2000 units.\n");
            glfwSetWindowShouldClose(window, GLFW_TRUE);
        }

        //
        
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}