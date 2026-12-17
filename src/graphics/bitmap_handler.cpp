#include "glad/glad.h"
#include "graphics/bitmap_handler.h"
#include <iostream>
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
uint32_t BitmapHandler::GetId() const {
    return textureId;
}
int BitmapHandler::GetHeight() const {
    return height;
}
int BitmapHandler::GetWidth() const {
    return width;
}
bool BitmapHandler::IsValid() const {
    return textureId != 0 && width > 0 && height > 0;
}

bool BitmapHandler::LoadFromFile(const std::string &filepath, bool repeat, bool generateMipmaps) {
    Unload();
    stbi_set_flip_vertically_on_load(true);
    int w = 0;
    int h = 0;
    int channels = 0;
    unsigned char* data = stbi_load(filepath.c_str(), &w, &h, &channels, 4);
    if (!data) {
        std::cerr << "Failed to load texture '" << filepath << "': " << stbi_failure_reason() << "\n";
        return false;
    }
    glGenTextures(1, &textureId);
    glBindTexture(GL_TEXTURE_2D, textureId);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
    stbi_image_free(data);
    GLint wrapMode = repeat ? GL_REPEAT : GL_CLAMP_TO_EDGE;
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, wrapMode);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, wrapMode);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    if (generateMipmaps == true) {
        glGenerateMipmap(GL_TEXTURE_2D);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    }
    else {
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    }
    glBindTexture(GL_TEXTURE_2D, 0);
    height = h;
    width = w;
    return true;
}

void BitmapHandler::Unload() {
    if (textureId != 0) {
        glDeleteTextures(1, &textureId);
        textureId = 0;
    }
    width = 0;
    height = 0;
}

BitmapHandler::BitmapHandler(BitmapHandler &&other) noexcept {
    this->textureId = other.textureId;
    this->height = other.height;
    this->width = other.width;
    other.textureId = 0;
    other.width = 0;
    other.height = 0;
}

BitmapHandler &BitmapHandler::operator=(BitmapHandler &&other) noexcept {
    if (this == &other) return *this;
    Unload();
    this->textureId = other.textureId;
    this->height = other.height;
    this->width = other.width;
    other.textureId = 0;
    other.width = 0;
    other.height = 0;
    return *this;
}



