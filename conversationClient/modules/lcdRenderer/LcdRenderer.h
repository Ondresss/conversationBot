#pragma once

#include "../lcd1in28/Lcd1in28.h"

#include <cstddef>
#include <cstdint>
#include <iterator>
#include <string>
#include <unordered_map>
#include <vector>
#include "IRenderer.h"
#include <spdlog/spdlog.h>
struct SpriteRgb565 {
    int width = 0;
    int height = 0;
    std::vector<uint16_t> pixels;
    std::vector<uint8_t> alpha;
};

class LcdRenderer : public IRenderer {
public:
    explicit LcdRenderer(Lcd1In28& lcd);

    void clear(uint16_t colorRgb565);
    std::size_t loadImage(const std::string& filePath); 
    void drawImage(std::size_t imageID, int x, int y);
    void init();
    void setPixel(int x, int y, uint16_t colorRgb565);
    void finishDraw() const;

    std::vector<uint16_t>& buffer() { return framebuffer_; }
    const std::vector<uint16_t>& buffer() const { return framebuffer_; }

    uint16_t getWidth() const { return Lcd1In28::kWidth; }
    uint16_t getHeight() const { return Lcd1In28::kHeight; }

private:
    Lcd1In28& lcd_;
    std::vector<uint16_t> framebuffer_;
    std::unordered_map<std::size_t, SpriteRgb565> sprites_;

    static std::size_t nextImageID;
};