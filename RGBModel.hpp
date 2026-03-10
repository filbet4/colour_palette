#pragma once

#include "Model.hpp"

class RGBModel : public Model
{
public:
    RGBModel(
        sf::Vector2f pos,
        float radius,
        const sf::RenderTarget&,
        const sf::Font&,
        float blue = 0.5f);

    void update() override;

    void draw(sf::RenderTarget&) const override;

    void onSliderChange(float fraction) override;

private:
    void updateImage();
    
    float _blue;
    bool _hasBlueChanged{true};
};