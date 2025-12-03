#ifndef COAXIALCABLE_H
#define COAXIALCABLE_H

#include "SignalConductor.h"

class CoaxialCable : public SignalConductor {
public:
    CoaxialCable(std::string n = "", Params p = {0,0,0}, double imp = 75.0);
    void input() override;
    void display() const override;
    void saveToFile(std::ofstream& out) const override;
    void loadFromFile(std::ifstream& in) override;
    std::string typeName() const override;
private:
    double impedance;
};

#endif
