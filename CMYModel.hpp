#pragma once

#include "Model.hpp"

class CMYModel : public Model
{
public:
    CMYModel(
        sf::Vector2f pos,
        float radius,
        const sf::RenderTarget&,
        const sf::Font&,
        float yellow = 0.5f);

    void update() override;

    void draw(sf::RenderTarget&) const override;

    void onSliderChange(float fraction) override;

private:
    void updateImage();

    float _yellow;

    bool _hasYellowChanged{true};
};