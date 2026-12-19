// texture.cpp
#include <GL/gl.h>
#include <GL/glu.h>
#include <cstdio>

#define STB_IMAGE_IMPLEMENTATION
#include <stb/stb_image.h>


int LoadTexture(const char* filename, int alpha=255)
{
    int width, height, channels;

    // Flip top-to-bottom images to match the usual OpenGL texture orientation.
    stbi_set_flip_vertically_on_load(1);

    // Force 4 channels (RGBA), regardless of the image's original format.
    unsigned char* pixels =
        stbi_load(filename, &width, &height, &channels, STBI_rgb_alpha);

    if (!pixels) {
        std::fprintf(stderr, "Could not load %s: %s\n",
                     filename, stbi_failure_reason());
        return -1;
    }

    // Preserve the instructor's `alpha` argument: apply it to every pixel.
    for (int i = 0; i < width * height; ++i)
        pixels[i * 4 + 3] = static_cast<unsigned char>(alpha);

    GLuint texture = 0;
    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);

    glTexEnvf(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);

    gluBuild2DMipmaps(GL_TEXTURE_2D, GL_RGBA, width, height,
                      GL_RGBA, GL_UNSIGNED_BYTE, pixels);

    stbi_image_free(pixels);
    return static_cast<int>(texture);
}
