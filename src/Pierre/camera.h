#ifndef CAMERA_H
#define CAMERA_H

#include <GLFW/glfw3.h>

void initializeCamera(GLFWwindow* window);
void updateCamera(GLFWwindow* window, double deltaSeconds);
void applyCamera();
void resetCamera();

#endif
