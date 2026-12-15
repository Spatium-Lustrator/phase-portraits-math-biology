#include <SFML/Graphics.hpp>


using namespace sf;

int main() {

    Window window(VideoMode(640, 480), "Hello World");
    Event event;
    

    while (window.isOpen()) {
        
        while (window.pollEvent(event)) if (event.type == Event::Closed) window.close();

    }


    return 0;

}