#include <SFML/Graphics.hpp>

#include "presenter.hpp"


using namespace sf;

Presenter::Presenter() {};

Presenter::~Presenter() {};

void Presenter::start_main_loop() {

    Window window(VideoMode(640, 480), "Hello World");
    Event event;

    while (window.isOpen()) {
        
        while (window.pollEvent(event)) if (event.type == Event::Closed) window.close();

    };




}