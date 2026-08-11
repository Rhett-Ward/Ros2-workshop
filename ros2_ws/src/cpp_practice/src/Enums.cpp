#include <iostream>
#include <ctime>

enum class State { IDLE, MOVING, TURNING };

/*
C++ switches:
switch(var) {}
case var : CASE FUNCTION ;
case State::IDLE : return "IDLE" ;
*/
std::string state_name(State s){
    switch(s) {
        case State::IDLE: return "IDLE";
        case State::MOVING: return "MOVING";
        case State::TURNING: return "TURNING";
    }
    return "UNKNOWN";
}

int main(){

    std::srand(std::time(nullptr)); // seeds the rand so that its not the same every run

    int s = (std::rand() % 4);
    bool loop = true;
    while(loop){
        switch(s){
            case 1: { std::cout << state_name(State::IDLE); loop = false; break;}
            case 2: { std::cout << state_name(State::MOVING); loop = false; break;}
            case 3: { std::cout << state_name(State::TURNING); loop = false; break;}
            default: std::cout <<"try again \n"; s = (std::rand() % 4); break;
        }
    }
    return 0;
}
