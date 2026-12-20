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

    virtual double get_current_speed() = 0;

    double get_food_chain_priority();

    virtual void reproduce() = 0;

    virtual void move() = 0;

    virtual void eat() = 0;

};

class SpeciesAutotroph: public Species {
    
protected:

    double deliciousness_per_age;

public:

    void set_current_deliciousness_per_age(double new_value_deliciousness_per_age);

    double get_current_deliciousness();

    double get_current_speed() override;

    void move() override;

    void eat() override;

    void reproduce() override;

};

class SpeciesPredator: public Species {

protected:

    double hunger_max;  // Это будет вычисляться при создании симуляции (основываясь на установленном коэф-е выедания и стартовом количестве объектов)
    double hunger_current;

public:

    void move() override;

    void eat() override;

    void reproduce() override;

    double get_current_speed() override;

};