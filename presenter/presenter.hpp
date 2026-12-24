// #include "simulation/simulation.hpp"
#include "presenter/widgets.hpp"
// #include "solver/solver.hpp"

class Presenter {

protected:

    // Simulation system;

public:

    Presenter();

    ~Presenter();

    void start_main_loop();

    void tweak_text_box(sf::Text &txt, std::string value_string, sf::Vector2f position, sf::Font &font);

    void get_trajectory(std::string name_output_file, std::string name_model, double alpha, double beta, double gamma, double start_u, double start_v);

    void find_trajectory(std::string name_output_file, std::string name_model, double alpha, double beta, double gamma, double start_u, double start_v, double start_t, double end_t, double h);

    // void on_click_show_phase_portrait_simulation();

    // void on_click_system_start();

    // void on_click_system_end();

    // void on_click_system_pause();

};