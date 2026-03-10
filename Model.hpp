#pragma once

#include <SFML/Graphics.hpp>
#include <memory>
#include <functional>

class Model
{
public:
    Model(sf::Vector2f pos, float radius, const sf::RenderTarget&, const sf::Font& font);

    virtual ~Model() = default;

    virtual void update() = 0;

    virtual void draw(sf::RenderTarget&) const = 0;

    virtual void onSliderChange(float fraction) = 0;

protected:
    void updateImage(std::function<sf::Color(float, float, float)>);

    void updateSprite();

    void updateInfo(const std::string& text) { _text.setString(text); }

    void drawInfo(sf::RenderTarget& target) const;

    sf::Vector2f getPos() const { return _pos; }

    sf::Vector2u getTextureSize() const { return _textureSize; }

    float getRadius() const { return _radius; }

    const std::uint8_t* const getPixels() const { return _pixels.data(); }

    sf::Sprite& getSprite() { return _sprite; }
    const sf::Sprite& getSprite() const { return _sprite; }

    sf::Image& getImage() { return _image; }

private:
    void reloadTexture();

    sf::Vector2f _pos;
    float _radius;
    sf::Vector2u _textureSize;

    std::vector<std::uint8_t> _pixels;
    sf::Image _image;
    sf::Texture _texture{};
    sf::Sprite _sprite{_texture};
    
    const sf::Font& _font;
    sf::Text _text;
};