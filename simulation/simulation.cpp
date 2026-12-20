#include "simulation.hpp"

Simulation::Simulation() : directory_system_data("/"), file_name_to_save_system_data("tmp.txt"), count_of_species_autotroph(0), count_of_species_predator(0) {};

Simulation::Simulation(std::string value_directory_system_data, std::string value_file_name_to_save_system_data, int value_count_of_species_autotroph, int value_count_of_species_predator) : directory_system_data(value_directory_system_data), file_name_to_save_system_data(value_file_name_to_save_system_data), count_of_species_autotroph(value_count_of_species_autotroph), count_of_species_predator(value_count_of_species_predator) {};

Simulation::~Simulation() {

    delete[] species_autotroph;
    delete[] species_predator;

};

double Simulation::calculate_predator_max_hunger(double maltus_koef, int start_count_of_predators) {

    return (maltus_koef / start_count_of_predators); // TODO: mke it meaningful

};

void Simulation::save_current_state() {

    // Nothing here yet...

};

void Simulation::tick() {

    // Nothing here yet...

};


void Simulation::set_simulation_status_running() { status = RUNNING; };

void Simulation::set_simulation_status_paused() { status = PAUSED; };