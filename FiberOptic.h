#ifndef FIBEROPTIC_H
#define FIBEROPTIC_H

#include "SignalConductor.h"
#include <string>

class FiberOptic : public SignalConductor {
public:
    FiberOptic(std::string n = "", Params p = {0,0,0}, double wl = 1550.0);
    void input() override;
    void display() const override;
    void saveToFile(std::ofstream& out) const override;
    void loadFromFile(std::ifstream& in) override;
    std::string typeName() const override;
private:
    double wavelength;
};

#endif
