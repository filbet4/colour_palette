#include "RGBModel.hpp"
#include <iomanip>
#include <sstream>
#include <iostream>

RGBModel::RGBModel(
    sf::Vector2f pos,
    float radius,
    const sf::RenderTarget& target,
    const sf::Font& font,
    float blue)
    : Model{pos, radius, target, font}
    , _blue{blue * 255.f}
{
}

void RGBModel::onSliderChange(float fraction)
{
    if (fraction < 0.f || fraction > 1.f)
    {
        throw std::runtime_error{"slider's fraction must be in range [0, 1]"};
    }

    _blue = fraction * 255;
    _hasBlueChanged = true;
}

void RGBModel::update()
{
    if (!_hasBlueChanged)
    {
        return;
    }

    updateImage();
    updateSprite();
    
    std::ostringstream ss{};
    ss << "RGB: B = " << static_cast<int>(std::round(_blue));
    updateInfo(ss.str());

    _hasBlueChanged = false;
}

void RGBModel::draw(sf::RenderTarget& target) const
{
    target.draw(getSprite());
    drawInfo(target);
}


void RGBModel::updateImage()
{
    const auto textureSize = getTextureSize();
    const auto width  = textureSize.x;
    const auto height = textureSize.y;

    for (unsigned y = 0; y < height; ++y)
    {
        for (unsigned x = 0; x < width; ++x)
        {
            const auto radius = getRadius();
            const auto dx = x - radius;
            const auto dy = y - radius;
            const auto dr = std::sqrt(dx * dx + dy * dy) / radius;

            if (dr > 1.f)
                continue;

            const auto red = dr * 255;
            auto green = std::atan2(dy, dx) * 180.f / 3.14159265f;
            if (green < 0.f) green += 360.f;
            green *= 255.f / 360.f;

            getImage().setPixel(
                sf::Vector2u{x, y},
                sf::Color{
                    static_cast<std::uint8_t>(red),
                    static_cast<std::uint8_t>(green),
                    static_cast<std::uint8_t>(_blue),
                    255
                }
            );
        }
    }
}