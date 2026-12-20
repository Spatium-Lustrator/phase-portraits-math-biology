#include <SFML/Graphics.hpp>

class Button: public sf::Drawable {

protected:

    sf::RectangleShape *button_rectangle_shape;    
    sf::Text *button_text;

    bool state_is_mouse_over;

public:

    Button(sf::Vector2f size, sf::Vector2f position, sf::Font &font, const char *button_text_value);

    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

    bool check_is_mouse_over(double mouse_x, double mouse_y);

    void on_click();

};