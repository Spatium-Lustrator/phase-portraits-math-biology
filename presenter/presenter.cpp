#include <SFML/Graphics.hpp>

#include "presenter.hpp"
#include "presenter/widgets.hpp"


using namespace sf;

Presenter::Presenter() {};

Presenter::~Presenter() {};

void Presenter::start_main_loop() {

    std::string arr[3] = {"OPTION1", "OPTION2", "OPTION3"};

    RenderWindow window(VideoMode(1324, 512), "Hello World");
    Event event;

    Font font;
    
    font.loadFromFile("presenter/font.ttf");

    Button button({100.f, 50.f}, {20.f, 400.f}, font, "BUTTON");

    OptionsBox options_box({200.f, 60.f}, {20.f, 20.f}, font, arr, 3);

    InputTextBox input_text_box_first({100.f, 30.f}, {20.f, 160.f}, font);


    Text model_name;
    model_name.setFont(font);
    model_name.setString("Model name");
    model_name.setFillColor(sf::Color(255, 196, 0));
    model_name.setCharacterSize(20);
    model_name.setPosition({300.f, 300.f});

    while (window.isOpen()) {
        
        while (window.pollEvent(event)) {
            
            if (event.type == Event::Closed) window.close();
        
    
            if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left)) {
            
                model_name.setString( (button.check_is_mouse_over(sf::Mouse::getPosition(window).x, sf::Mouse::getPosition(window).y)) ? "1": "0");
            
            };
    
            if(event.type == Event::KeyPressed && event.key.code == Keyboard::Left && options_box.check_is_mouse_over(sf::Mouse::getPosition(window).x, sf::Mouse::getPosition(window).y)) { options_box.decrease_option(); }
    
            if(event.type == Event::KeyPressed && event.key.code == Keyboard::Right && options_box.check_is_mouse_over(sf::Mouse::getPosition(window).x, sf::Mouse::getPosition(window).y)) { options_box.increase_option(); }
        
            if(event.type == Event::KeyPressed && event.key.code == Keyboard::Backspace) {

                if (input_text_box_first.check_is_mouse_over(sf::Mouse::getPosition(window).x, sf::Mouse::getPosition(window).y)) input_text_box_first.remove_character();


            }

            if(event.type == Event::TextEntered && event.text.unicode < 128 && event.text.unicode != 8) {
              
                if (input_text_box_first.check_is_mouse_over(sf::Mouse::getPosition(window).x, sf::Mouse::getPosition(window).y)) input_text_box_first.add_character(static_cast<char>(event.text.unicode));

            }
        
        }

        window.clear();
        window.draw(button);
        window.draw(options_box);
        window.draw(input_text_box_first);
        window.draw(model_name);
        window.display();

    };




}