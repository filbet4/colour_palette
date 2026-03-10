#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp> 
#include <array>
#include <memory>
#include <cstdio>
#include <optional>
#include <cmath> 
#include <vector> 
#include "Model.hpp"
#include "HSLModel.hpp"
#include "HSVModel.hpp"
#include "CMYModel.hpp"
#include "RGBModel.hpp"


constexpr float PI = 3.14159265358979323846f;
static std::vector<std::uint8_t> createPixels(sf::Vector2f size)
{
    const auto width = static_cast<std::size_t>(size.x);
    const auto height = static_cast<std::size_t>(size.y);
    std::vector<std::uint8_t> pixels(4 * width * height);

    for (size_t y{ 0 }; y < height; ++y)
    {
        const auto fraction = (height > 1) ? static_cast<float>(y) / (height - 1) : 0.f;
        const auto colorValue = static_cast<std::uint8_t>(std::round(fraction * 255.f));

        for (size_t x{ 0 }; x < width; ++x)
        {
            const auto idx = (static_cast<std::size_t>(y) * width + x) * 4;

            pixels[idx + 0] = colorValue;
            pixels[idx + 1] = colorValue;
            pixels[idx + 2] = colorValue;
            pixels[idx + 3] = 255;
        }
    }

    return pixels;
}

void slider_setFraction(
    float fraction,
    float& slider_fraction,
    bool& slider_hasFractionChanged,
    sf::Vector2f slider_pos,
    sf::Vector2f slider_size,
    sf::RectangleShape& slider_indicator)
{
    if (fraction < 0.f || fraction > 1.f)
    {
        throw std::runtime_error{ "slider's fraction must be in range [0, 1]" };
    }
    if (slider_fraction == fraction)
    {
        slider_hasFractionChanged = false;
        return;
    }

    slider_hasFractionChanged = true;
    slider_fraction = fraction;

    const auto indicatorY = slider_pos.y + slider_fraction * slider_size.y;
    slider_indicator.setPosition(sf::Vector2f{ slider_pos.x, indicatorY - 1.5f });
}

void slider_update(
    const sf::Window& window,
    bool& slider_dragging,
    sf::Vector2f slider_pos,
    sf::Vector2f slider_size,
    float& slider_fraction,
    bool& slider_hasFractionChanged,
    sf::RectangleShape& slider_indicator)
{
    const auto mousePos = sf::Mouse::getPosition(window);
    const auto isMouseInside = (mousePos.x >= slider_pos.x && mousePos.x <= (slider_pos.x + slider_size.x) &&
        mousePos.y >= slider_pos.y && mousePos.y <= (slider_pos.y + slider_size.y));
    const auto isLeftPressed = sf::Mouse::isButtonPressed(sf::Mouse::Button::Left);

    if (isLeftPressed && (isMouseInside || slider_dragging))
    {
        slider_dragging = true;

        const auto localY = mousePos.y - slider_pos.y;
        auto fraction = localY / slider_size.y;
        if (fraction < 0.f) fraction = 0.f;
        if (fraction > 1.f) fraction = 1.f;

        slider_setFraction(
            fraction,
            slider_fraction,
            slider_hasFractionChanged,
            slider_pos,
            slider_size,
            slider_indicator);
    }
    else if (!isLeftPressed)
    {
        slider_dragging = false;
    }
}

void slider_draw(
    sf::RenderTarget& target,
    const sf::Sprite& slider_sprite,
    const sf::RectangleShape& slider_indicator,
    const sf::RectangleShape& slider_border)
{
    target.draw(slider_sprite);
    target.draw(slider_indicator);
    target.draw(slider_border);
}


void drawStats(
    sf::RenderWindow& window,
    sf::Text& statsText,
    std::array<char, 64UL>& statsBuffer,
    float lastFrameTime)
{
    const auto fps = (lastFrameTime > 0.0f)
        ? static_cast<int>(1.0f / lastFrameTime + 0.5f)
        : 0;
    const auto ms = lastFrameTime * 1000.0f;
    const auto n = std::snprintf(statsBuffer.data(), statsBuffer.size(),
        "FPS: %d | dt: %.2f ms", fps, ms);
    if (n > 0)
    {
        statsText.setString(statsBuffer.data());
    }

    const auto bounds = statsText.getLocalBounds();
    const auto x = static_cast<float>(window.getSize().x) - bounds.size.x - 10.f;
    const auto y = 5.f;
    statsText.setPosition({ x, y });

    window.draw(statsText);
}

void handleEvents(sf::RenderWindow& window)
{
    std::optional<sf::Event> event;

    while ((event = window.pollEvent()))
    {
        if (event->getIf<sf::Event::Closed>())
        {
            window.close();
            continue;
        }

        if (const auto* keyEvent = event->getIf<sf::Event::KeyPressed>())
        {
            if (keyEvent->code == sf::Keyboard::Key::Escape)
            {
                window.close();
            }
        }
    }
}



int main()
{

    sf::RenderWindow window{
        sf::VideoMode({750,600}),
        "IUiBG Lab 03",
        sf::Style::Default };

    sf::Clock clock{};
    sf::Font font{};
    std::array<char, 64UL> statsBuffer{};
    float lastFrameTime{};


    if (!font.openFromFile("C:\\Windows\\Fonts\\arial.ttf"))
    {
        throw std::runtime_error{ "failed to load a system font from C:\\Windows\\Fonts\\arial.ttf" };
    }

    sf::Text statsText{ font, "", 14u };
    statsText.setFillColor(sf::Color::Black);


    sf::Vector2f window_size_f{ static_cast<float>(window.getSize().x), static_cast<float>(window.getSize().y) };

    sf::Vector2f slider_pos{ 0.85f * window_size_f.x, 0.2f * window_size_f.y };
    sf::Vector2f slider_size{ 0.05f * window_size_f.x, 0.6f * window_size_f.y };

    float slider_fraction = 0.5f; 
    bool slider_dragging{};
    bool slider_hasFractionChanged{ true }; 

    std::vector<std::uint8_t> slider_pixels{ createPixels(slider_size) };
    sf::Image slider_image{ sf::Vector2u{static_cast<unsigned>(slider_size.x), static_cast<unsigned>(slider_size.y)},
                            slider_pixels.data() };

    sf::Texture slider_texture{};
    if (!slider_texture.loadFromImage(slider_image)) {
        throw std::runtime_error{ "failed to create texture from image" };
    }

    sf::Sprite slider_sprite{ slider_texture };
    constexpr bool resetRect{ true };
    slider_sprite.setTexture(slider_texture, resetRect);
    slider_sprite.setPosition(slider_pos);

    sf::RectangleShape slider_indicator{ sf::Vector2f{slider_size.x, 3.f} };
    const auto indicatorY = slider_pos.y + slider_fraction * slider_size.y;
    slider_indicator.setPosition(sf::Vector2f{ slider_pos.x, indicatorY - 1.5f });
    slider_indicator.setFillColor(sf::Color::Red);

    sf::RectangleShape slider_border{ slider_size };
    slider_border.setPosition(slider_pos);
    slider_border.setFillColor(sf::Color::Transparent);
    slider_border.setOutlineColor(sf::Color::Black);
    slider_border.setOutlineThickness(2.f);


    std::array<std::unique_ptr<Model>, 4UL> models;
    const auto currentSliderFraction = slider_fraction;

    constexpr float modelRadius{ 0.12f };
    constexpr float leftRowMargin{ 0.16f };
    constexpr float rightRowMargin{ 2.f * leftRowMargin + 1.5f * modelRadius };
    constexpr float topRowMargin{ 0.16f };
    constexpr float bottomRowMargin{ 2.f * topRowMargin + 2.f * modelRadius };

    models[0] = std::make_unique<HSLModel>(
        sf::Vector2f{ leftRowMargin, topRowMargin },
        modelRadius,
        window,
        font,
        currentSliderFraction);
    models[1] = std::make_unique<HSVModel>(
        sf::Vector2f{ rightRowMargin, topRowMargin },
        modelRadius,
        window,
        font,
        currentSliderFraction);
    models[2] = std::make_unique<CMYModel>(
        sf::Vector2f{ leftRowMargin, bottomRowMargin },
        modelRadius,
        window,
        font,
        currentSliderFraction);
    models[3] = std::make_unique<RGBModel>(
        sf::Vector2f{ rightRowMargin, bottomRowMargin },
        modelRadius,
        window,
        font,
        currentSliderFraction);


    while (window.isOpen())
    {
        handleEvents(window);


        slider_update(
            window,
            slider_dragging,
            slider_pos,
            slider_size,
            slider_fraction,
            slider_hasFractionChanged,
            slider_indicator);

        const auto hasFractionChanged = slider_hasFractionChanged;
        const auto sliderFraction = slider_fraction;

        for (auto& model : models)
        {
            if (model)
            {
                model->update();

                if (hasFractionChanged)
                {
                    model->onSliderChange(sliderFraction);
                }
            }
        }

        window.clear(sf::Color::White);

        for (const auto& model : models)
        {
            if (model)
            {
                model->draw(window);
            }
        }

        slider_draw(window, slider_sprite, slider_indicator, slider_border);

        drawStats(window, statsText, statsBuffer, lastFrameTime);

        window.display();

        lastFrameTime = clock.getElapsedTime().asSeconds();
        clock.restart();
    }
}