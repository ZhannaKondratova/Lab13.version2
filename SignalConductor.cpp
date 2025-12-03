#include "SignalConductor.h"

SignalConductor::SignalConductor(std::string n, Params p) : name(n), params(p) {}

SignalConductor::~SignalConductor() {}

void SignalConductor::input() {
    std::cin >> name;
    std::cin >> params.length >> params.attenuation >> params.bandwidth;
    if (params.length <= 0) throw std::invalid_argument("length must be positive");
    if (params.attenuation < 0) throw std::invalid_argument("attenuation must be nonnegative");
    if (params.bandwidth <= 0) throw std::invalid_argument("bandwidth must be positive");
}

void SignalConductor::display() const {
    std::cout << "Name: " << name << "\n";
    std::cout << "Length: " << params.length << " m\n";
    std::cout << "Attenuation: " << params.attenuation << " dB/km\n";
    std::cout << "Bandwidth: " << params.bandwidth << " MHz\n";
}

void SignalConductor::saveToFile(std::ofstream& out) const {
    out << name << "\n";
    out << params.length << " " << params.attenuation << " " << params.bandwidth << "\n";
}

void SignalConductor::loadFromFile(std::ifstream& in) {
    std::getline(in, name);
    if (name.size() == 0) std::getline(in, name);
    in >> params.length >> params.attenuation >> params.bandwidth;
    in.ignore();
    if (params.length <= 0) throw std::invalid_argument("length must be positive in file");
}

bool SignalConductor::operator<(const SignalConductor& other) const {
    return params.bandwidth < other.params.bandwidth;
}

SignalConductor& SignalConductor::operator+=(double addLength) {
    if (addLength < 0) throw std::invalid_argument("addLength must be nonnegative");
    params.length += addLength;
    return *this;
}

std::ostream& operator<<(std::ostream& os, const SignalConductor& sc) {
    os << sc.typeName() << " " << sc.name << " L=" << sc.params.length << " A=" << sc.params.attenuation << " B=" << sc.params.bandwidth;
    return os;
}
