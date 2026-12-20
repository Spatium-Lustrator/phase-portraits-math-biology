#include <SFML/Graphics.hpp>

#include "presenter.hpp"
#include "presenter/widgets/button.hpp"


using namespace sf;

Presenter::Presenter() {};

Presenter::~Presenter() {};

void Presenter::start_main_loop() {

    RenderWindow window(VideoMode(1324, 512), "Hello World");
    Event event;

    Font font;
    
    font.loadFromFile("presenter/font.ttf");

    Button button({100.f, 50.f}, {20.f, 400.f}, font, "BUTTON");


    Text model_name;
    model_name.setFont(font);
    model_name.setString("Model name");
    model_name.setFillColor(sf::Color(255, 196, 0));
    model_name.setCharacterSize(20);

    while (window.isOpen()) {
        
        while (window.pollEvent(event)) if (event.type == Event::Closed) window.close();

        button.check_is_mouse_over(sf::Mouse::getPosition().x, sf::Mouse::getPosition().y);

        if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left)) {
        
            button.on_click();
            model_name.setString( (button.check_is_mouse_over(sf::Mouse::getPosition(window).x, sf::Mouse::getPosition(window).y)) ? "1": "0");
        
        };

        window.clear();
        window.draw(button);
        window.draw(model_name);
        window.display();

    };




}