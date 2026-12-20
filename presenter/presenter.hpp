#include "simulation/simulation.hpp"

class Presenter {

protected:

    // Simulation system;

public:

    Presenter();

    ~Presenter();

    void start_main_loop();

    void on_click_show_phase_portrait_continous();

    void on_click_show_phase_portrait_simulation();

    void on_click_system_start();

    void on_click_system_end();

    void on_click_system_pause();

};