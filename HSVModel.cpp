#include "HSVModel.hpp"
#include <iomanip>
#include <sstream>

HSVModel::HSVModel(
    sf::Vector2f pos,
    float radius,
    const sf::RenderTarget& target,
    const sf::Font& font,
    float value)
    : Model{pos, radius, target, font}
    , _value{value}
{
}

void HSVModel::onSliderChange(float fraction)
{
    if (fraction < 0.f || fraction > 1.f)
    {
        throw std::runtime_error{"slider's fraction must be in range [0, 1]"};
    }

    _value = fraction;
    _hasValueChanged = true;
}

static sf::Color hsvToRgb(float h, float s, float v)
{
    const auto c = v * s;
    const auto x = c * (1.f - std::fabs(std::fmod(h / 60.f, 2.f) - 1.f));
    const auto m = v - c;

    float r{}, g{}, b{};

    if (h < 60)       { r = c; g = x; b = 0; }
    else if (h < 120) { r = x; g = c; b = 0; }
    else if (h < 180) { r = 0; g = c; b = x; }
    else if (h < 240) { r = 0; g = x; b = c; }
    else if (h < 300) { r = x; g = 0; b = c; }
    else              { r = c; g = 0; b = x; }

    return sf::Color(
        static_cast<std::uint8_t>((r + m) * 255.f),
        static_cast<std::uint8_t>((g + m) * 255.f),
        static_cast<std::uint8_t>((b + m) * 255.f),
        255
    );
}

void HSVModel::update()
{
    if (!_hasValueChanged)
    {
        return;
    }

    updateImage();
    updateSprite();

    std::ostringstream ss{};
    ss << std::fixed << std::setprecision(3) << "HSV: V = " << _value;
    updateInfo(ss.str());
    
    _hasValueChanged = false;
}

void HSVModel::draw(sf::RenderTarget& target) const
{
    target.draw(getSprite());
    drawInfo(target);
}

void HSVModel::updateImage()
{
    const auto textureSize = getTextureSize();
    const auto width = textureSize.x;
    const auto height = textureSize.y;

    for (unsigned y{0}; y < height; ++y)
    {
        for (unsigned x{0}; x < width; ++x)
        {
            const auto radius = getRadius();
            const auto dx = x - radius;
            const auto dy = y - radius;
            const auto dr = std::sqrt(dx * dx + dy * dy) / radius;
            if (dr > 1.f)
            {
                continue;
            }

            const auto saturation = dr;
            auto hue = std::atan2(dy, dx) * 180.f / 3.14159265f;
            if (hue < 0.f) hue += 360.f;
        
            const auto color = hsvToRgb(hue, saturation, _value);
            getImage().setPixel({x, y}, color);
        }
    }
}