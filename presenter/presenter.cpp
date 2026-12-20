#include <SFML/Graphics.hpp>
#include <iostream>

// #include "fr?"
#include "presenter.hpp"
// #include "presenter/widgets.hpp"
// #include "error/error.hpp"
#include "solver/solver.hpp"


using namespace sf;

Presenter::Presenter() {};

Presenter::~Presenter() {};

void Presenter::on_click_show_phase_portrait_continous(std::string name_output_file, double gamma) {

    SolverRK2 solver_rk2("temporary-files/charts_data");
    solver_rk2.set_file_name_to_save_charts_data(name_output_file);

    
    ModelLotkeVolterraBasic *mdl = new ModelLotkeVolterraBasic();
    mdl->set_gamma(gamma);
    mdl->set_starting_condition(SystemState(2.2, 3.3));

    solver_rk2.solve(*mdl, 0, 15, 0.02);
    // Solution solution =  solver_rk2.solve(*mdl, 0, 15, 0.02);
    // std::cout << solution.count_of_states << std::endl;

    // return solution;

    // ppa.show_trajectory(window, solution);
    /* Нужно сначала слизать параметры с окошка, потом передать их в солвер, получить, отрисовать в окошке портрета */


}

void Presenter::start_main_loop() {

    std::string arr[3] = {"OPTION1", "OPTION2", "OPTION3"};

    RenderWindow window(VideoMode(1324, 512), "Hello World");
    Event event;

    Font font;
    
    font.loadFromFile("presenter/font.ttf");

    VertexArray var;

    Button button({100.f, 50.f}, {20.f, 400.f}, font, "Show PP");

    OptionsBox options_box({200.f, 60.f}, {20.f, 20.f}, font, arr, 3);

    InputTextBox input_text_box_first({100.f, 30.f}, {20.f, 160.f}, font);

    PhasePortraitArea phase_portrait_area({400.f, 400.f}, {900.f, 50.f});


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
            
                // model_name.setString( (button.check_is_mouse_over(sf::Mouse::getPosition(window).x, sf::Mouse::getPosition(window).y)) ? "1": "0");
                if (button.check_is_mouse_over(sf::Mouse::getPosition(window).x, sf::Mouse::getPosition(window).y)) {

                    // model_name.setString((input_text_box_first.get_parameter_value()));
                    // std::cout <<  input_text_box_first.get_parameter_value() << std::endl;
                    on_click_show_phase_portrait_continous("outt.txt", input_text_box_first.get_parameter_value());
                    var = phase_portrait_area.show_trajectory("temporary-files/charts_data/outt.txt");
                    // window.draw(phase_portrait_area.show_trajectory(on_click_show_phase_portrait_continous(input_text_box_first.get_parameter_value())));
                    // on_click_show_phase_portrait_continous(window, phase_portrait_area, input_text_box_first.get_parameter_value());

                }
            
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
        window.draw(phase_portrait_area);
        window.draw(var);
        window.display();

    };




}