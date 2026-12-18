#include "solver.hpp"

#include <math.h>

/* Solver */

Solver::Solver(std::string value_directory_charts_data) : directory_charts_data(value_directory_charts_data) {};

void Solver::set_file_name_to_save_charts_data(std::string file_name) { file_name_to_save_charts_data=file_name; };

std::string Solver::get_file_name_to_save_charts_data() { return file_name_to_save_charts_data; };

/* RK2 */

SolverRK2::SolverRK2(std::string value_directory_charts_data) : Solver(value_directory_charts_data) {};

SystemState SolverRK2::step(Model &model, SystemState current_state, double current_t, double h) {
  
    SystemState k1, k2;

    k1 = h*model.f(current_t, current_state);
    k2 = h*model.f(current_t + 0.5, current_state + 0.5*k1);

    return (current_state + k2);

};

void SolverRK2::solve(Model &model, double t_start, double t_end, double h) {

    int count_of_steps;
    int i;

    double current_t  = t_start;

    SystemState k1, k2;

    SystemState current_state = model.get_starting_condition();

    std::ofstream out_file(directory_charts_data + "/" + file_name_to_save_charts_data);

    count_of_steps = abs(t_end - t_start) / abs(h) + 1;

    out_file << t_start << " " << current_state;

    for (i=1; i<count_of_steps; i++) {

        current_state = step(model, current_state, current_t, h);

       current_state = (current_state + k2);

        current_t += h;

        out_file << current_t << " " << current_state;

    }


};