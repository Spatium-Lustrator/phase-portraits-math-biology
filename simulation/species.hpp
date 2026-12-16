struct Position {

    double x;
    double y;

};

struct Color {

    int R;
    int G;
    int B;

};

class Species {

protected:

    int food_chain_priority;

    double duration_of_lifecycle_max;
    double duration_of_lifecycle_current;

    double speed_per_age;

    Position pos;
    
    Color col;

public: 

    virtual double get_current_speed();

    double get_food_chain_priority();

    Species reproduce();

    virtual void move();

    virtual void eat();

};

class SpeciesAutotroph: protected Species {
    
protected:

    double deliciousness_per_age;

public:

    double get_current_deliciousness();

    void move() override;

    void eat() override;

};

class SpeciesPredator: protected Species {

protected:

    double hunger_max;  // Это будет вычисляться при создании симуляции (основываясь на установленном коэф-е выедания и стартовом количестве объектов)
    double hunger_current;

public:

    void move() override;

    void eat() override;

};