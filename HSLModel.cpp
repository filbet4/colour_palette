#include "HSLModel.hpp"
#include <iomanip>
#include <sstream>
#include <cmath> 

constexpr float PI = 3.14159265358979323846f;

float hue_to_rgb(float v1, float v2, float vH)
{
    if (vH < 0.f) vH += 1.f;
    if (vH > 1.f) vH -= 1.f;

    if (6.f * vH < 1.f) return v1 + (v2 - v1) * 6.f * vH;
    if (2.f * vH < 1.f) return v2;
    if (3.f * vH < 2.f) return v1 + (v2 - v1) * ((2.f / 3.f) - vH) * 6.f;
    return v1;
}

static sf::Color hslToRgb(float h_360, float s, float l)
{
    const float h = h_360 / 360.0f;

    float r, g, b;

    if (s == 0.f)
    {
        r = l;
        g = l;
        b = l;
    }
    else
    {
        float var_2;
        if (l < 0.5f) var_2 = l * (1.f + s);
        else          var_2 = (l + s) - (s * l); 

        float var_1 = 2.f * l - var_2;

        r = hue_to_rgb(var_1, var_2, h + (1.f / 3.f));
        g = hue_to_rgb(var_1, var_2, h);
        b = hue_to_rgb(var_1, var_2, h - (1.f / 3.f));
    }

    return sf::Color(
        static_cast<std::uint8_t>(r * 255.f),
        static_cast<std::uint8_t>(g * 255.f),
        static_cast<std::uint8_t>(b * 255.f),
        255
    );
}


HSLModel::HSLModel(
    sf::Vector2f pos,
    float radius,
    const sf::RenderTarget& target,
    const sf::Font& font,
    float lightness)
    : Model{ pos, radius, target, font }
    , _lightness{ lightness }
{
}

void HSLModel::onSliderChange(float fraction)
{
    if (fraction < 0.f || fraction > 1.f)
    {
        throw std::runtime_error{ "slider's fraction must be in range [0, 1]" };
    }

    _lightness = fraction;
    _hasLightnessChanged = true;
}

void HSLModel::update()
{
    if (!_hasLightnessChanged)
    {
        return;
    }

    updateImage();
    updateSprite();

    std::ostringstream ss{};
    ss << std::fixed << std::setprecision(3) << "HSL: L = " << _lightness;
    updateInfo(ss.str());

    _hasLightnessChanged = false;
}

void HSLModel::draw(sf::RenderTarget& target) const
{
    target.draw(getSprite());
    drawInfo(target);
}

void HSLModel::updateImage()
{
    const auto textureSize = getTextureSize();
    const auto width = textureSize.x;
    const auto height = textureSize.y;

    for (unsigned y{ 0 }; y < height; ++y)
    {
        for (unsigned x{ 0 }; x < width; ++x)
        {
            const auto radius = getRadius();
            const auto dx = x - radius;
            const auto dy = y - radius;
            const auto dr = std::sqrt(dx * dx + dy * dy) / radius;
            if (dr > 1.f)
            {
                continue;
            }

            auto hue = std::atan2(-dy, dx) * 180.f / PI;
            if (hue < 0.f) hue += 360.f;

            const auto saturation = dr;
            const auto color = hslToRgb(hue, saturation, _lightness);
            getImage().setPixel({ x, y }, color);
        }
    }
}