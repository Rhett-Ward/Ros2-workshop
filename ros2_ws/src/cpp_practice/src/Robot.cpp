#include <iostream>
#include <memory>

/*
this is a bad shared pointer tutorial
*/

struct Robot{
    Robot(std::string n) : name(n) {std::cout << name << " Constructed\n";} //override, robot(string) name = n Print, name, name & " Constructed\n"
    ~Robot() {std::cout << name << "Deconstructed\n";} //override 
    std::string name;
};

int main(){
    std::shared_ptr<Robot> r1 = std::make_shared<Robot>("Turtle1"); // Standard library shared pointer of type robot named r1, set to shared pointer of type robot with name turtle1
    std::cout << "use_count after r1: " << r1.use_count() << "\n";
    {
        std::shared_ptr<Robot> r2 = r1;
        std::cout << "Use_count after r2 copy: " << r1.use_count() << "\n";
    }
    std::cout << "use_count after r2 out of scope: " << r1.use_count() << "\n";
    return 0;
}