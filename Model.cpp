#include "Model.hpp"
#include <stdexcept>

Model::Model(sf::Vector2f pos, float radius, const sf::RenderTarget& target, const sf::Font& font)
    : _pos{pos.x * target.getSize().x, pos.y * target.getSize().y}
    , _radius{radius * target.getSize().x}
    , _textureSize{static_cast<unsigned>(2 * _radius), static_cast<unsigned>(2 * _radius)}
    , _pixels(4 * _textureSize.x * _textureSize.y)
    , _image{_textureSize, _pixels.data()}
    , _font{font}
    , _text{_font, sf::String{}, static_cast<unsigned>(0.1f * _radius)}
{
    _text.setFillColor(sf::Color::Black);
    _text.setPosition(sf::Vector2f{_pos.x + 1.6f * getRadius(), _pos.y + 2.f * getRadius()});
}

void Model::reloadTexture()
{
    if (!_texture.loadFromImage(_image))
    {
        throw std::runtime_error{"failed to load image from image"};
    }
}

void Model::updateSprite()
{
    reloadTexture();

    constexpr bool resetRect{true};
    _sprite.setTexture(_texture, resetRect);
    _sprite.setPosition(getPos());
}

void Model::drawInfo(sf::RenderTarget& target) const
{
    target.draw(_text);
}