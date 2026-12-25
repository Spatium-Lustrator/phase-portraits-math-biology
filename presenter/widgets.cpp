#include <iostream>
#include <fstream>

#include "widgets.hpp"

/* ChartPoint */
ChartPoint::ChartPoint(double value_x, double value_y) : x(value_x), y(value_y) {};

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
    current_option = 0;

    options_box_outline = new sf::RectangleShape(size);
    options_box_outline->setPosition(position);
    options_box_outline->setOutlineColor(sf::Color(255, 196, 0));
    options_box_outline->setFillColor(sf::Color(0,0,0));
    options_box_outline->setOutlineThickness(5.0);

    options_box_text = new sf::Text();
    options_box_text->setPosition(position.x + 8, position.y+8);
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

    std::cout << current_option << "!!! " << count_of_options << std::endl;

    current_option = (current_option + 1) % count_of_options;

    options_box_text->setString("< | " + options[current_option] + " | >");

};

void OptionsBox::decrease_option() {

    current_option = (current_option == 0) ? count_of_options-1 : (current_option-1) % count_of_options;

    options_box_text->setString("< | " + options[current_option] + " | >");

};

std::string OptionsBox::get_current_option_string() {

    std::cout << current_option << " " << count_of_options << std::endl;

    return options[current_option];

}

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
    input_text_box_text->setFillColor(sf::Color(255, 196, 0));
    input_text_box_text->setFont(font);
    input_text_box_text->setCharacterSize(25);

};

double InputTextBox::get_parameter_value() {

    std::string value_string = std::string(input_text_box_text->getString());

    return (value_string.empty()) ? 0.0 : stod(value_string);

}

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

/* PhasePortraitArea */

PhasePortraitArea::PhasePortraitArea(sf::Vector2f size, sf::Vector2f position) : Widget(position.x, position.y, position.x + size.x, position.y + size.y) {

    phase_portrait_area_outline = new sf::RectangleShape(size);
    phase_portrait_area_outline->setPosition(position);
    phase_portrait_area_outline->setOutlineColor(sf::Color(255, 196, 0));
    phase_portrait_area_outline->setFillColor(sf::Color(0,0,0));
    phase_portrait_area_outline->setOutlineThickness(3.0);

};

void PhasePortraitArea::draw(sf::RenderTarget& target, sf::RenderStates states) const {

    target.draw(*phase_portrait_area_outline);

}

sf::VertexArray PhasePortraitArea::form_trajectory(std::string file_name) {

    int n;

    double current_t, current_u, current_v;

    // double x0 = x1 + (phase_portrait_area_outline->getSize().x / 2);
    // double y0 = y1 + (phase_portrait_area_outline->getSize().y / 2);

    double x0 = x1;
    double y0 = y1 + (phase_portrait_area_outline->getSize().y);

    sf::VertexArray points(sf::PrimitiveType::LineStrip);
    
    std::vector<ChartPoint> data;

    std::ifstream in(file_name);

    std::cout << file_name << std::endl;

    while (in >> current_t >> current_u >> current_v) { data.push_back(ChartPoint(current_u*30, current_v*30)); }
    
    points.resize(data.size());

    std::cout << points.getVertexCount() << std::endl;

    for (n=0; n<data.size(); n++) {

        std::cout << n << std::endl;
        points[n] = sf::Vertex(sf::Vector2f(x0 + data[n].x, y0 - data[n].y), sf::Color(255, 196, 0));
    
    };

    std::cout << points.operator[](0).position.x << " " << points.operator[](0).position.y;

    return points;

}