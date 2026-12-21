#include <SFML/Graphics.hpp>

// #include "solver/solver.hpp"

struct ChartPoint {

    double x;
    double y;

    ChartPoint(double value_x, double value_y);

};

class Widget: public sf::Drawable {

protected:

    bool state_is_mouse_over;

    double x1, y1;
    double x2, y2;

public:

    Widget(double value_x1, double value_y1, double value_x2, double value_y2);

    bool check_is_mouse_over(double mouse_x, double mouse_y);

    void draw(sf::RenderTarget& target, sf::RenderStates states) const = 0;

};

class Button: public Widget {

protected:

    sf::RectangleShape *button_rectangle_shape;    
    sf::Text *button_text;

    

public:

    Button(sf::Vector2f size, sf::Vector2f position, sf::Font &font, const char *button_text_value);

    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

};

class OptionsBox: public Widget {

protected:


    sf::RectangleShape *options_box_outline;

    sf::Text *options_box_text;

    int count_of_options;
    int current_option;

    std::string *options;

public:

    OptionsBox(sf::Vector2f size, sf::Vector2f position, sf::Font &font, std::string *options, int value_count_of_options);

    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

    std::string get_current_option_string();

    void increase_option();

    void decrease_option();

};

class InputTextBox: public Widget {

protected:

    sf::RectangleShape *input_text_box_outline;

    sf::Text *input_text_box_text;

    // std::string input_text_box_text_value;



public:

    InputTextBox(sf::Vector2f size, sf::Vector2f position, sf::Font &font);

    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

    void add_character(char symbol);

    void remove_character();

    double get_parameter_value();

};

class PhasePortraitArea: public Widget {

protected:

    sf::RectangleShape *phase_portrait_area_outline;
    
    // sf::


public:

    PhasePortraitArea(sf::Vector2f size, sf::Vector2f position);

    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

    sf::VertexArray form_trajectory(std::string file_name);



};