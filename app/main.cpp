#include <iostream>
#include "../code/LiftTree.hpp"

int main() {
    LiftTree log;
    std::cout << "Lifting Log" << std::endl;
    std::cout << "exercises loaded: " << log.exerciseCount() << std::endl;
    return 0;
}
