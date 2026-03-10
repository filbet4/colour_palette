#pragma once

#include "Model.hpp"

class HSVModel : public Model
{
public:
    HSVModel(
        sf::Vector2f pos,
        float radius,
        const sf::RenderTarget&,
        const sf::Font&,
        float value = 0.5f);

    void update() override;

    void draw(sf::RenderTarget&) const override;

    void onSliderChange(float fraction) override;

private:
    void updateImage();
    
    float _value;
    bool _hasValueChanged{true};
};