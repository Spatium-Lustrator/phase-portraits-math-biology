class Solver {

protected:

public:

    virtual void solve();

};

class SolverRK2: protected Solver {

};

class SolverAdamsBushforte: protected Solver {

};

class SolverAdamsMoultone: protected Solver {

};