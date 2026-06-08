#ifndef MOTORCNTRL_H
#define MOTORCNTRL_H

#include <string>
#include <iostream>
using namespace std;

/*
Open and closed allow for quick basic functionality implementation 
Mid allows for functionality to later be expanded to set percent values based on either timer data or calibration 
*/
enum State {
    Open,
    Mid,
    Closed
};

class Motor {
private:
    State currentState;

    //Example stuff
    string name;
    int age;
    void ActuateMotor(State desiredState);

public:
    Motor(); // Constructor
    // States will be 
    void SetState(State newState);
    void StopMotor(); //If using limit Switches motor must stop via interupt



    void setAge(int newAge);

    string getName();
    int getAge();

    void printInfo();
};

#endif