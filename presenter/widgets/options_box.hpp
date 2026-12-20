#include <SFML/Graphics.hpp>

class OptionsBox: public sf::Drawable {

protected:

    sf::RectangleShape *button_rectangle_shape;    
    sf::Text *button_text;

public:

    OptionsBox(sf::Vector2f size, sf::Vector2f position, sf::Font &font, const char *button_text_value);

    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

};