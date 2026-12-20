#include <iostream>

#include "button.hpp"

Button::Button(sf::Vector2f size, sf::Vector2f position, sf::Font &font,  const char *button_text_value) {

    button_rectangle_shape = new sf::RectangleShape(size);
    button_rectangle_shape->setPosition(position);
    button_rectangle_shape->setFillColor(sf::Color(255, 196, 0));

    button_text = new sf::Text();
    button_text->setPosition(position);
    button_text->setString(button_text_value);
    button_text->setFillColor(sf::Color(0, 0, 0));
    button_text->setFont(font);
    button_text->setCharacterSize(25);

};

void Button::draw(sf::RenderTarget& target, sf::RenderStates states) const {

    target.draw(*button_rectangle_shape);
    target.draw(*button_text);

};


bool Button::check_is_mouse_over(double mouse_x, double mouse_y) {

    bool res;

    double x1 = button_rectangle_shape->getPosition().x;
    double y1 = button_rectangle_shape->getPosition().y;
    double x2 = x1 + button_rectangle_shape->getSize().x;
    double y2 = y1 + button_rectangle_shape->getSize().y;

    // std::cout << x1 << " " << y1 << " " << x2 << " " << y2 << std::endl;
    // std::cout << mouse_x << " "<< mouse_y << std::endl;

    res = (mouse_x >= x1) && (mouse_x <= x2) && (mouse_y >= y1) && (mouse_y <= y2);

    state_is_mouse_over = res;

    return res;

}

void Button::on_click() {

    if (state_is_mouse_over) std::cout << "CLICK!";

}