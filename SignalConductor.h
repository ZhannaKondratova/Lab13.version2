#ifndef SIGNALCONDUCTOR_H
#define SIGNALCONDUCTOR_H

#include <iostream>
#include <fstream>
#include <string>
#include <stdexcept>
#include <limits> 

struct Params {
    double length = 0.0;
    double attenuation = 0.0;
    double bandwidth = 0.0;
};

class SignalConductor {
protected:
    std::string name;
    Params params;

public:
    SignalConductor(std::string n = "Unknown", Params p = {});
    virtual ~SignalConductor();

    virtual void display() const;
    virtual void input(); 
    virtual void saveToFile(std::ofstream& out) const;
    virtual void loadFromFile(std::ifstream& in); 
    virtual std::string typeName() const = 0; 

    bool operator<(const SignalConductor& other) const; 
    SignalConductor& operator+=(double addLength); 

    friend std::ostream& operator<<(std::ostream& os, const SignalConductor& sc);
};

#endif // SIGNALCONDUCTOR_H