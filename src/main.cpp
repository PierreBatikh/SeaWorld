#include <bits/stdc++.h> // if this doesn't work for you, keep it and add what works, this has things like iostream
#include <GL/gl.h>
#include <GL/glu.h>
#include <GLFW/glfw3.h>
#include<texture.h>
#include<math3d.h>
#include<stb_image.h> // instead of windows.h for bitmapping textures

using namespace std;

int main() {
    string name_of_window = "Computer Graphics Capstone Project"; // Kamp Koral
    if (!glfwInit()) return -1;

    glfwWindowHint(GLFW_DEPTH_BITS, 24);
    GLFWwindow* window = glfwCreateWindow(800, 600, name_of_window.c_str(), NULL, NULL);
    if (!window) {
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    glEnable(GL_DEPTH_TEST);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(-1000, 1000, -1000, 1000, -1000, 1000); // this means 2000 unit on the whole cartesean system 
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    while (!glfwWindowShouldClose(window)) {
        glClear(GL_COLOR_BUFFER_BIT);

        // we code here


        //
        
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}