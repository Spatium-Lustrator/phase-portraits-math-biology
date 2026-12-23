#include <fstream>
#include <iostream>

#include "solver/solver.hpp"
#include "presenter/presenter.hpp"

using namespace std;

int main(int argc, char** argv) {

    // ofstream outFile(argv[1]);

    // SolverRK2 slv("temporary-files/charts_data");
    // slv.set_file_name_to_save_charts_data("ou1.txt");

    // // ModelLotkeVolterraBasic modl();
    // // modl.set_gamma(4.2);

    // ModelLotkeVolterraBasic *mdl = new ModelLotkeVolterraBasic();
    // mdl->set_gamma(4.2);
    // mdl->set_starting_condition(SystemState(0.2, 0.3));

    // slv.solve(*mdl, 0, 15, 0.02);
    
    Presenter *prst =  new Presenter();

    prst->start_main_loop();
    


    return 0;
}