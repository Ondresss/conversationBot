#include "LcdRenderer.h"
#include <cstddef>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#include <algorithm>
#include <stdexcept>

std::size_t LcdRenderer::nextImageID = 0;


struct Point2D {
    int x;
    int y;
};

LcdRenderer::LcdRenderer(Lcd1In28& lcd)
    : lcd_(lcd),
      framebuffer_(
          static_cast<std::size_t>(Lcd1In28::kWidth) * static_cast<std::size_t>(Lcd1In28::kHeight),
          0U) {}

void LcdRenderer::clear(uint16_t colorRgb565) {
    std::fill(framebuffer_.begin(), framebuffer_.end(), colorRgb565);
}


void LcdRenderer::init() {
    lcd_.init();
    lcd_.setBacklight(true);
}


std::size_t LcdRenderer::loadImage(const std::string& filePath) {
    int w = 0;
    int h = 0;
    int channels = 0;

    stbi_uc* data = stbi_load(filePath.c_str(), &w, &h, &channels, 4);
    if (!data || w <= 0 || h <= 0) {
        if (data) {
            stbi_image_free(data);
        }
        throw std::runtime_error("LCD Renderer could not load image: " + filePath);
    }

    SpriteRgb565 sprite;
    sprite.width = w;
    sprite.height = h;
    const std::size_t pixelCount = static_cast<std::size_t>(w) * static_cast<std::size_t>(h);
    sprite.pixels.resize(pixelCount);
    sprite.alpha.resize(pixelCount);

    for (std::size_t i = 0; i < pixelCount; ++i) {
        const uint8_t r = data[i * 4U + 0U];
        const uint8_t g = data[i * 4U + 1U];
        const uint8_t b = data[i * 4U + 2U];
        const uint8_t a = data[i * 4U + 3U];
        sprite.pixels[i] = Lcd1In28::makeRgb565(r, g, b);
        sprite.alpha[i] = a;
    }

    stbi_image_free(data);

    const std::size_t id = nextImageID++;
    sprites_[id] = std::move(sprite);
    return id;
}

void LcdRenderer::drawImage(std::size_t imageID, int x, int y) {
    const auto it = sprites_.find(imageID);
    if (it == sprites_.end()) {
        throw std::runtime_error("LCD Renderer: Image not loaded in memory: " + std::to_string(imageID));
    }

    const SpriteRgb565& sprite = it->second;

    const int dstW = static_cast<int>(Lcd1In28::kWidth);
    const int dstH = static_cast<int>(Lcd1In28::kHeight);

    for (int sy = 0; sy < sprite.height; ++sy) {
        const int dy = y + sy;
        if (dy < 0 || dy >= dstH) {
            continue;
        }

        for (int sx = 0; sx < sprite.width; ++sx) {
            const int dx = x + sx;
            if (dx < 0 || dx >= dstW) {
                continue;
            }

            const std::size_t srcIdx =
                static_cast<std::size_t>(sy) * static_cast<std::size_t>(sprite.width) +
                static_cast<std::size_t>(sx);
            const std::size_t dstIdx =
                static_cast<std::size_t>(dy) * static_cast<std::size_t>(dstW) +
                static_cast<std::size_t>(dx);
            if (sprite.alpha[srcIdx] < 128) {
                continue;
            }
            framebuffer_[dstIdx] = sprite.pixels[srcIdx];
        }
    }
}

void LcdRenderer::setPixel(int x, int y, uint16_t colorRgb565) {
    if (x < 0 || y < 0 || x >= static_cast<int>(Lcd1In28::kWidth) ||
        y >= static_cast<int>(Lcd1In28::kHeight)) {
        return;
    }

    const std::size_t idx =
        static_cast<std::size_t>(y) * static_cast<std::size_t>(Lcd1In28::kWidth) +
        static_cast<std::size_t>(x);
    framebuffer_[idx] = colorRgb565;
}


void LcdRenderer::finishDraw() const {
    lcd_.displayBuffer(framebuffer_);
}