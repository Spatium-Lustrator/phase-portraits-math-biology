#include <iostream>

#include "widgets.hpp"

/* Widget */

Widget::Widget(double value_x1, double value_y1, double value_x2, double value_y2) : x1(value_x1), y1(value_y1), x2(value_x2), y2(value_y2) {};

bool Widget::check_is_mouse_over(double mouse_x, double mouse_y) {

    state_is_mouse_over = (mouse_x >= x1) && (mouse_x <= x2) && (mouse_y >= y1) && (mouse_y <= y2);

    return state_is_mouse_over;

};

/* Button */

Button::Button(sf::Vector2f size, sf::Vector2f position, sf::Font &font,  const char *button_text_value) : Widget(position.x, position.y, position.x + size.x, position.y + size.y) {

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

/* OptionsBox */

OptionsBox::OptionsBox(sf::Vector2f size, sf::Vector2f position, sf::Font &font, std::string *value_options, int value_count_of_options) : Widget(position.x, position.y, position.x + size.x, position.y + size.y) {

    options = value_options;
    count_of_options = value_count_of_options;

    options_box_outline = new sf::RectangleShape(size);
    options_box_outline->setPosition(position);
    options_box_outline->setOutlineColor(sf::Color(255, 196, 0));
    options_box_outline->setFillColor(sf::Color(0,0,0));
    options_box_outline->setOutlineThickness(5.0);

    options_box_text = new sf::Text();
    options_box_text->setPosition(position);
    options_box_text->setString("< | " + options[0] + " | >");
    options_box_text->setFillColor(sf::Color(255, 196, 0));
    options_box_text->setFont(font);
    options_box_text->setCharacterSize(25);

};

void OptionsBox::draw(sf::RenderTarget& target, sf::RenderStates states) const {

    target.draw(*options_box_outline);
    target.draw(*options_box_text);

};

void OptionsBox::increase_option() {

    options_box_text->setString("< | " + options[current_option++ % count_of_options] + " | >");

};

void OptionsBox::decrease_option() {

    options_box_text->setString("< | " + options[current_option-- % count_of_options] + " | >");

};

/* InputTextBox */

InputTextBox::InputTextBox(sf::Vector2f size, sf::Vector2f position, sf::Font &font) : Widget(position.x, position.y, position.x + size.x, position.y + size.y) {

    // input_text_box_text_value = "";

    input_text_box_outline = new sf::RectangleShape(size);
    input_text_box_outline->setPosition(position);
    input_text_box_outline->setOutlineColor(sf::Color(255, 196, 0));
    input_text_box_outline->setFillColor(sf::Color(0,0,0));
    input_text_box_outline->setOutlineThickness(3.0);

    input_text_box_text = new sf::Text();
    input_text_box_text->setPosition(position);
    // options_box_text->setString("< | " + options[0] + " | >");
    input_text_box_text->setFillColor(sf::Color(255, 196, 0));
    input_text_box_text->setFont(font);
    input_text_box_text->setCharacterSize(25);

};

void InputTextBox::draw(sf::RenderTarget& target, sf::RenderStates states) const {

    target.draw(*input_text_box_outline);
    target.draw(*input_text_box_text);


};

void InputTextBox::add_character(char symbol) {

    std::string new_string = input_text_box_text->getString() + symbol;

    input_text_box_text->setString(new_string);

};

void InputTextBox::remove_character() {

    int new_length = input_text_box_text->getString().getSize()-1;

    std::string new_string = input_text_box_text->getString().substring(0, (new_length > 0) ? new_length : 0);

    input_text_box_text->setString(new_string);

};