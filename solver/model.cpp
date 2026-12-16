#include "model.hpp"

SystemState::SystemState(double value_u, double value_v) {

    u = value_u;
    v = value_v;

};

SystemState Model::get_starting_condition() { return starting_condition; };

void Model::set_starting_condition(SystemState new_value_starting_condition) { starting_condition = new_value_starting_condition; };

double ModelLotkeVolterraBasic::get_gamma() { return gamma; };

void ModelLotkeVolterraBasic::set_gamma(double new_value_gamma) { gamma = new_value_gamma; };

SystemState ModelLotkeVolterraBasic::f(SystemState state) {

    double u_new = state.u*(1 - state.v);
    double v_new = gamma*(state.v)*(state.u - 1);

    SystemState new_state(u_new, v_new);

};

double ModelLotkeVolterraCompetition::get_alpha() { return alpha; };

double ModelLotkeVolterraCompetition::get_beta() { return beta; };

double ModelLotkeVolterraCompetition::get_gamma() { return gamma; };


void ModelLotkeVolterraCompetition::set_alpha(double new_value_alpha) { alpha = new_value_alpha; };

void ModelLotkeVolterraCompetition::set_beta(double new_value_beta) { beta = new_value_beta; };

void ModelLotkeVolterraCompetition::set_gamma(double new_value_gamma) { gamma = new_value_gamma; };


SystemState ModelLotkeVolterraCompetition::f(SystemState state) {

    double u_new = state.u*(1 - alpha*(state.u) - state.v);
    double v_new = (state.v)*(-gamma - beta*state.v + state.u);

    SystemState new_state(u_new, v_new);

};

double GauseCompetition::get_alpha() { return alpha; };

double GauseCompetition::get_beta() { return beta; };

double GauseCompetition::get_gamma() { return gamma; };


void GauseCompetition::set_alpha(double new_value_alpha) { alpha = new_value_alpha; };

void GauseCompetition::set_beta(double new_value_beta) { beta = new_value_beta; };

void GauseCompetition::set_gamma(double new_value_gamma) { gamma = new_value_gamma; };


SystemState GauseCompetition::f(SystemState state) {

    double u_new = state.u*(1 - alpha*(state.u) - state.v);
    double v_new = (state.v)*(gamma - beta*state.v - state.u);

    SystemState new_state(u_new, v_new);

};

