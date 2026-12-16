#include <fstream>
#include <model.hpp>

class Solver {

protected:

    std::string directory_charts_data;

public:

    Solver(std::string value_directory_charts_data);

    ~Solver();

    virtual SystemState step(SystemState (*f)(SystemState state), SystemState current_state, double h);

    virtual void solve(Model model, double t_start, double t_end, double h);

};

class SolverMultistep: Solver {

protected:

    void find_first_steps(Model model, double t_start, double h);

public:


};


class SolverRK2: protected Solver {

    void solve(Model model, double t_start, double t_end, double h) override;

};

class SolverAdamsBushforte: protected SolverMultistep, protected SolverRK2 {

    void solve(Model model, double t_start, double t_end, double h) override;

};

class SolverAdamsMoultone: protected SolverMultistep, protected SolverRK2{

    void solve(Model model, double t_start, double t_end, double h) override;

};