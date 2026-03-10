#pragma once

#include "Model.hpp"

class HSLModel : public Model
{
public:
    HSLModel(
        sf::Vector2f pos,
        float radius,
        const sf::RenderTarget&,
        const sf::Font&,
        float lightness = 0.5f);

    void update() override;

    void draw(sf::RenderTarget&) const override;

    void onSliderChange(float fraction) override;

private:
    void updateImage();

    float _lightness;

    bool _hasLightnessChanged{true};
};