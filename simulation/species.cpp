#include "species.hpp"

/* Species */

double Species::get_food_chain_priority() { return food_chain_priority; };

/* SpeciesAutotroph */

void SpeciesAutotroph::set_current_deliciousness_per_age(double new_value_deliciousness_per_age) { deliciousness_per_age = new_value_deliciousness_per_age; };

double SpeciesAutotroph::get_current_deliciousness() { return deliciousness_per_age*duration_of_lifecycle_current; };

double SpeciesAutotroph::get_current_speed() { return speed_per_age*duration_of_lifecycle_current; };

void SpeciesAutotroph::move() {   }; // TODO

void SpeciesAutotroph::eat() {  }; // TODO

void SpeciesAutotroph::reproduce() { 

    SpeciesAutotroph *new_specimen = new SpeciesAutotroph();

    // return new_specimen;

 }; // TODO


/* SpeciesPredator */

// TODO!!!!!!!!!

void SpeciesPredator::move() {};

void SpeciesPredator::eat() {};

void SpeciesPredator::reproduce() {};

double SpeciesPredator::get_current_speed() {};