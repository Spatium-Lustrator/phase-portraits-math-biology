#include <fstream>

#include "species.hpp"

enum SimulationStatus {RUNNING, PAUSED, STOPPED_FOREVER};

class Simulation {

protected:

    std::string directory_system_data;
    std::string file_name_to_save_system_data;

    SimulationStatus status;
    
    int count_of_species_autotroph;
    int count_of_species_predator;
    
    SpeciesAutotroph *species_autotroph[1000]; // TODO: Добавить возможность создания кучи видов каждого типа, а не по одному для каждого
    SpeciesPredator *species_predator[1000];

    

    double calculate_predator_max_hunger(double maltus_koef, int start_count_of_predators);

    void save_current_state();
    
    void tick();


public:

    Simulation();

    Simulation(std::string value_directory_system_data, std::string value_file_name_to_save_system_data, int value_count_of_species_autotroph, int value_count_of_species_predator);

    ~Simulation();

    void set_simulation_status_running();

    void set_simulation_status_paused();


};