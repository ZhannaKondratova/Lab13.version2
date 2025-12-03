#include "FiberOptic.h"

FiberOptic::FiberOptic(std::string n, Params p, double wl) : SignalConductor(n,p), wavelength(wl) {}

void FiberOptic::input() {
    std::cin >> name;
    std::cin >> params.length >> params.attenuation >> params.bandwidth >> wavelength;
    if (params.length <= 0) throw std::invalid_argument("length must be positive");
    if (wavelength <= 0) throw std::invalid_argument("wavelength must be positive");
}

void FiberOptic::display() const {
    std::cout << "Type: FiberOptic\n";
    SignalConductor::display();
    std::cout << "Wavelength: " << wavelength << " nm\n";
}

void FiberOptic::saveToFile(std::ofstream& out) const {
    out << "FIBER\n";
    SignalConductor::saveToFile(out);
    out << wavelength << "\n";
}

void FiberOptic::loadFromFile(std::ifstream& in) {
    SignalConductor::loadFromFile(in);
    in >> wavelength;
    in.ignore();
    if (wavelength <= 0) throw std::invalid_argument("wavelength must be positive in file");
}

std::string FiberOptic::typeName() const {
    return "FiberOptic";
}
