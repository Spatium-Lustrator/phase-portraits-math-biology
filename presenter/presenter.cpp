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

void Presenter::tweak_text_box(Text &txt, std::string value_string, Vector2f position, Font &font) {

    txt.setFillColor(Color(255, 196, 0));
    txt.setString(value_string);
    txt.setPosition(position);
    txt.setCharacterSize(20);
    txt.setFont(font);

};



void Presenter::find_trajectory(std::string name_output_file, std::string name_model, double alpha, double beta, double gamma, double start_u, double start_v, double start_t, double end_t, double h) {

    std::string directory = "temporary-files/charts_data";

    std::cout << name_model << std::endl;

    if (name_model == "ModelLotkiVolterraBasic") {

        SolverRK2 solver_rk2(directory);
        solver_rk2.set_file_name_to_save_charts_data(name_output_file);
    
        
        ModelLotkiVolterraBasic *mdl = new ModelLotkiVolterraBasic();
        mdl->set_gamma(gamma);
        mdl->set_starting_condition(SystemState(start_u, start_v));
    
        solver_rk2.solve(*mdl, start_t, end_t, h);

    } else if (name_model == "ModelLotkiVolterraCompetition") {

        // std::cout << "ModelLotkiVolterraCompetition" << std::endl;

        // SolverRK2 solver_rk2(directory);
        // solver_rk2.set_file_name_to_save_charts_data(name_output_file);
        SolverAdamsMoultone solver_adams_moultone(directory);
        solver_adams_moultone.set_file_name_to_save_charts_data(name_output_file);
    
        
        ModelLotkiVolterraCompetition *mdl = new ModelLotkiVolterraCompetition();
        
        mdl->set_alpha(alpha);
        mdl->set_beta(beta);
        mdl->set_gamma(gamma);

        mdl->set_starting_condition(SystemState(start_u, start_v));

        // solver_rk2.solve(*mdl, start_t, end_t, h);
        solver_adams_moultone.solve(*mdl, start_t, end_t, h);


    } else if(name_model == "ModelGauseCompetition") {

        SolverAdamsBushforte solver_adams_bushforte(directory);
        solver_adams_bushforte.set_file_name_to_save_charts_data(name_output_file);
        // SolverAdamsMoultone solver_adams_moultone(directory);
        // solver_adams_moultone.set_file_name_to_save_charts_data(name_output_file);
    
        
        ModelGauseCompetition *mdl = new ModelGauseCompetition();
        
        mdl->set_alpha(alpha);
        mdl->set_beta(beta);
        mdl->set_gamma(gamma);

        mdl->set_starting_condition(SystemState(start_u, start_v));

        solver_adams_bushforte.solve(*mdl, start_t, end_t, h);
        // solver_adams_moultone.solve(*mdl, start_t, end_t, h);



    } else if(name_model == "ModelFibonacci (D)") {

        SolverDiscrete solver_discrete(directory);
        solver_discrete.set_file_name_to_save_charts_data(name_output_file);
        
        ModelFibonacci *mdl = new ModelFibonacci();
        
        // mdl->set_alpha(alpha);
        // mdl->set_beta(beta);
        // mdl->set_gamma(gamma);

        mdl->set_starting_condition(SystemState(start_u, start_v));

        solver_discrete.solve(*mdl, start_t, end_t, h);

    } else if(name_model == "ModelNicholsonBailey (D)") {

        SolverDiscrete solver_discrete(directory);
        solver_discrete.set_file_name_to_save_charts_data(name_output_file);
        
        ModelNicholsonBailey *mdl = new ModelNicholsonBailey();
        
        mdl->set_alpha(alpha);
        mdl->set_r(beta);
        // mdl->set_gamma(gamma);

        mdl->set_starting_condition(SystemState(start_u, start_v));

        solver_discrete.solve(*mdl, start_t, end_t, h);



    }



}

void Presenter::start_main_loop() {

    std::string arr[5] = {"ModelLotkiVolterraBasic", "ModelLotkiVolterraCompetition", "ModelGauseCompetition", "ModelFibonacci (D)", "ModelNicholsonBailey (D)"};

    int i;

    double alpha, beta, gamma;
    double start_u, start_v;
    double start_t, end_t;
    double h;
    double koef;

    RenderWindow window(VideoMode(1324, 512), "MathBiology");
    Event event;

    Font font;
    
    font.loadFromFile("presenter/font.ttf");

    VertexArray trajectories[5];

    PhasePortraitArea phase_portrait_area({400.f, 400.f}, {900.f, 50.f});

    Button button({100.f, 50.f}, {600.f, 240.f}, font, "Show PP");

    OptionsBox options_box({600.f, 60.f}, {20.f, 20.f}, font, arr, 5);

    InputTextBox input_text_box_first({130.f, 40.f}, {40.f, 120.f}, font);
    InputTextBox input_text_box_second({130.f, 40.f}, {40.f, 200.f}, font);
    InputTextBox input_text_box_third({130.f, 40.f}, {40.f, 280.f}, font);
    InputTextBox input_text_box_start_condition_u({130.f, 40.f}, {90.f, 360.f}, font);
    InputTextBox input_text_box_start_condition_v({130.f, 40.f}, {310.f, 360.f}, font);
    InputTextBox input_text_box_start_t({130.f, 40.f}, {90.f, 420.f}, font);
    InputTextBox input_text_box_end_t({130.f, 40.f}, {310.f, 420.f}, font);
    InputTextBox input_text_box_h({130.f, 40.f}, {530.f, 420.f}, font);

    Text scale_x[13];
    Text scale_y[13];

    Text model_name;
    Text param_first;
    Text param_second;
    Text param_third;
    Text start_condition_u;
    Text start_condition_v;
    Text text_start_t;
    Text text_end_t;
    Text text_h;

    RectangleShape crutch1({500.f, 47.f});
    RectangleShape crutch2({500.f, 500.f});

    crutch1.setFillColor(sf::Color::Black);
    crutch2.setFillColor(sf::Color::Black);

    crutch1.setPosition({895.f, 0.f});
    crutch2.setPosition({1302.f, 0.f});

    tweak_text_box(model_name, "Model name", {300.f, 300.f}, font);
    tweak_text_box(param_first, "P1", {5.f, 123.f}, font);
    tweak_text_box(param_second, "P2", {5.f, 203.f}, font);
    tweak_text_box(param_third, "P3", {5.f, 283.f}, font);
    tweak_text_box(start_condition_u, "Start u:", {5.f, 363.f}, font);
    tweak_text_box(start_condition_v, "Start v:", {230.f, 363.f}, font);
    tweak_text_box(text_start_t, "Start t: ",  {5.f, 423.f}, font);
    tweak_text_box(text_end_t, "End t: ",  {240.f, 423.f}, font);
    tweak_text_box(text_h, "H: ", {495.f, 423.f}, font);

    for (i=0; i<13; i++) {tweak_text_box(scale_x[i], std::to_string(i), {(float)(900 + i*30), 450.f}, font);}

    for (i=0; i<13; i++) {tweak_text_box(scale_y[i], std::to_string(i), {870.f, (float)(420-i*30)}, font);}


    while (window.isOpen()) {
        
        while (window.pollEvent(event)) {
            
            if (event.type == Event::Closed) window.close();
        
    
            if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left)) {
            
                if (button.check_is_mouse_over(sf::Mouse::getPosition(window).x, sf::Mouse::getPosition(window).y)) {

                    alpha = input_text_box_first.get_parameter_value();
                    beta = input_text_box_second.get_parameter_value();
                    gamma = input_text_box_third.get_parameter_value();

                    start_u = input_text_box_start_condition_u.get_parameter_value();
                    start_v = input_text_box_start_condition_v.get_parameter_value();

                    start_t = input_text_box_start_t.get_parameter_value();
                    end_t = input_text_box_end_t.get_parameter_value();

                    h = input_text_box_h.get_parameter_value();

                    for (i=0, koef = 0.7; i < 5; i++, koef += 0.15) {
                        
                        try {
                            find_trajectory("trajectory_" + std::to_string(i) + ".txt", options_box.get_current_option_string(), alpha, beta, gamma, start_u*koef, start_v*koef, start_t, end_t, h);
                            trajectories[i] = phase_portrait_area.form_trajectory("temporary-files/charts_data/trajectory_" + std::to_string(i) + ".txt");
                        } catch(const Error &err) {
                            std::cout << err.what() << '\n';
                        }
                    
                    }

                }
            
            };
    
            if(event.type == Event::KeyPressed && event.key.code == Keyboard::Left && options_box.check_is_mouse_over(sf::Mouse::getPosition(window).x, sf::Mouse::getPosition(window).y)) { options_box.decrease_option(); }
    
            if(event.type == Event::KeyPressed && event.key.code == Keyboard::Right && options_box.check_is_mouse_over(sf::Mouse::getPosition(window).x, sf::Mouse::getPosition(window).y)) { options_box.increase_option(); }
        
            if(event.type == Event::KeyPressed && event.key.code == Keyboard::Backspace) {

                if (input_text_box_first.check_is_mouse_over(sf::Mouse::getPosition(window).x, sf::Mouse::getPosition(window).y)) input_text_box_first.remove_character();
                if (input_text_box_second.check_is_mouse_over(sf::Mouse::getPosition(window).x, sf::Mouse::getPosition(window).y)) input_text_box_second.remove_character();
                if (input_text_box_third.check_is_mouse_over(sf::Mouse::getPosition(window).x, sf::Mouse::getPosition(window).y)) input_text_box_third.remove_character();
                if (input_text_box_start_condition_u.check_is_mouse_over(sf::Mouse::getPosition(window).x, sf::Mouse::getPosition(window).y)) input_text_box_start_condition_u.remove_character();
                if (input_text_box_start_condition_v.check_is_mouse_over(sf::Mouse::getPosition(window).x, sf::Mouse::getPosition(window).y)) input_text_box_start_condition_v.remove_character();
                if (input_text_box_start_t.check_is_mouse_over(sf::Mouse::getPosition(window).x, sf::Mouse::getPosition(window).y)) input_text_box_start_t.remove_character();
                if (input_text_box_end_t.check_is_mouse_over(sf::Mouse::getPosition(window).x, sf::Mouse::getPosition(window).y)) input_text_box_end_t.remove_character();
                if (input_text_box_h.check_is_mouse_over(sf::Mouse::getPosition(window).x, sf::Mouse::getPosition(window).y)) input_text_box_h.remove_character();

            }

            if(event.type == Event::TextEntered && event.text.unicode < 128 && event.text.unicode != 8) {
              
                if (input_text_box_first.check_is_mouse_over(sf::Mouse::getPosition(window).x, sf::Mouse::getPosition(window).y)) input_text_box_first.add_character(static_cast<char>(event.text.unicode));
                if (input_text_box_second.check_is_mouse_over(sf::Mouse::getPosition(window).x, sf::Mouse::getPosition(window).y)) input_text_box_second.add_character(static_cast<char>(event.text.unicode));
                if (input_text_box_third.check_is_mouse_over(sf::Mouse::getPosition(window).x, sf::Mouse::getPosition(window).y)) input_text_box_third.add_character(static_cast<char>(event.text.unicode));
                if (input_text_box_start_condition_u.check_is_mouse_over(sf::Mouse::getPosition(window).x, sf::Mouse::getPosition(window).y)) input_text_box_start_condition_u.add_character(static_cast<char>(event.text.unicode));
                if (input_text_box_start_condition_v.check_is_mouse_over(sf::Mouse::getPosition(window).x, sf::Mouse::getPosition(window).y)) input_text_box_start_condition_v.add_character(static_cast<char>(event.text.unicode));
                if (input_text_box_start_t.check_is_mouse_over(sf::Mouse::getPosition(window).x, sf::Mouse::getPosition(window).y)) input_text_box_start_t.add_character(static_cast<char>(event.text.unicode));
                if (input_text_box_end_t.check_is_mouse_over(sf::Mouse::getPosition(window).x, sf::Mouse::getPosition(window).y)) input_text_box_end_t.add_character(static_cast<char>(event.text.unicode));
                if (input_text_box_h.check_is_mouse_over(sf::Mouse::getPosition(window).x, sf::Mouse::getPosition(window).y)) input_text_box_h.add_character(static_cast<char>(event.text.unicode));

            }
        
        }

        window.clear();

        window.draw(button);

        window.draw(options_box);

        window.draw(input_text_box_first);
        window.draw(input_text_box_second);
        window.draw(input_text_box_third);
        window.draw(input_text_box_start_condition_u);
        window.draw(input_text_box_start_condition_v);
        window.draw(input_text_box_start_t);
        window.draw(input_text_box_end_t);
        window.draw(input_text_box_h);

        window.draw(param_first);
        window.draw(param_second);
        window.draw(param_third);
        window.draw(start_condition_u);
        window.draw(start_condition_v);
        window.draw(text_start_t);
        window.draw(text_end_t);
        window.draw(text_h);
        
        for (i=0; i<13; i++) { window.draw(scale_x[i]); }
        for (i=0; i<13; i++) { window.draw(scale_y[i]); }
        // window.draw(model_name);
        
        window.draw(phase_portrait_area);
        
        for (i=0; i<5; i++) window.draw(trajectories[i]);
        
        window.draw(crutch2);
        window.draw(crutch1);

        window.display();

    };




}