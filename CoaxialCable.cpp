#include "CoaxialCable.h"
#include <sstream>

CoaxialCable::CoaxialCable(std::string n, Params p, double imp) : SignalConductor(n,p), impedance(imp) {}

void CoaxialCable::input() {
    std::cin >> name;
    std::cin >> params.length >> params.attenuation >> params.bandwidth >> impedance;
    if (params.length <= 0) throw std::invalid_argument("length must be positive");
    if (impedance <= 0) throw std::invalid_argument("impedance must be positive");
}

void CoaxialCable::display() const {
    std::cout << "Type: CoaxialCable\n";
    SignalConductor::display();
    std::cout << "Impedance: " << impedance << " Ohm\n";
}

void CoaxialCable::saveToFile(std::ofstream& out) const {
    out << "COAX\n";
    SignalConductor::saveToFile(out);
    out << impedance << "\n";
}

void CoaxialCable::loadFromFile(std::ifstream& in) {
    SignalConductor::loadFromFile(in);
    in >> impedance;
    in.ignore();
    if (impedance <= 0) throw std::invalid_argument("impedance must be positive in file");
}

std::string CoaxialCable::typeName() const {
    return "CoaxialCable";
}
