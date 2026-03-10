#include "CMYModel.hpp"
#include <iomanip>
#include <sstream>

CMYModel::CMYModel(
    sf::Vector2f pos,
    float radius,
    const sf::RenderTarget& target,
    const sf::Font& font,
    float yellow)
    : Model{pos, radius, target, font}
    , _yellow{yellow}
{
}

void CMYModel::onSliderChange(float fraction)
{
    if (fraction < 0.f || fraction > 1.f)
    {
        throw std::runtime_error{"slider's fraction must be in range [0, 1]"};
    }

    _yellow = fraction;
    _hasYellowChanged = true;
}

static sf::Color cmyToRgb(float c, float m, float y)
{
    const auto r = 1.f - c;
    const auto g = 1.f - m;
    const auto b = 1.f - y;

    return sf::Color(
        static_cast<std::uint8_t>(r * 255.f),
        static_cast<std::uint8_t>(g * 255.f),
        static_cast<std::uint8_t>(b * 255.f),
        255
    );
}

void CMYModel::update()
{
    if (!_hasYellowChanged)
    {
        return;
    }

    updateImage();
    updateSprite();

    std::ostringstream ss{};
    ss << std::fixed << std::setprecision(0) << "CMY: Y = " << (_yellow * 100.f) << "%";
    updateInfo(ss.str());
    
    _hasYellowChanged = false;
}

void CMYModel::draw(sf::RenderTarget& target) const
{
    target.draw(getSprite());
    drawInfo(target);
}

void CMYModel::updateImage()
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
                continue;

            const auto cyan = dr;
            auto magenta = std::atan2(dy, dx) * 180.f / 3.14159265f;
            if (magenta < 0.f) magenta += 360.f;
            magenta /= 360.f;

            const auto color = cmyToRgb(cyan, magenta, _yellow);
            getImage().setPixel({x, y}, color);
        }
    }
}