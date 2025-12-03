#include <iostream>
#include <vector>
#include <fstream>
#include <algorithm>
#include <stdexcept>
#include <limits>
#include "SignalConductor.h"
#include "CoaxialCable.h"
#include "FiberOptic.h" 

void clearStream(std::istream& is) {
    if (is.fail()) {
        is.clear();
    }
    is.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

void cleanup(std::vector<SignalConductor*>& conductors) {
    for (auto p : conductors) delete p;
    conductors.clear();
}

int main() {
    std::vector<SignalConductor*> conductors;
    try {
        int choice;
        while (true) {
            std::cout << "1 Add 2 Load 3 Display 4 Save 5 Exit\nChoice: ";
            
            if (!(std::cin >> choice)) {
                clearStream(std::cin);
                throw std::runtime_error("Invalid input for choice. Exiting.");
            }
            clearStream(std::cin); 
            
            if (choice == 1) {
                std::cout << "Type COAX or FIBER: ";
                std::string t;
                
                if (!(std::cin >> t)) { 
                    clearStream(std::cin);
                    std::cerr << "Error reading type.\n";
                    continue;
                }
                clearStream(std::cin);

                SignalConductor* p = nullptr;
                
                try {
                    if (t == "COAX") {
                        p = new CoaxialCable();
                    } else if (t == "FIBER") {
                        p = new FiberOptic();
                    } else {
                        std::cout << "Unknown type\n";
                        continue;
                    }
                    
                    p->input();
                    conductors.push_back(p);
                    std::cout << "Conductor added successfully.\n";

                } catch (const std::invalid_argument& e) {
                    std::cerr << "Input error: " << e.what() << "\n";
                    if (p) delete p; 
                } catch (const std::runtime_error& e) {
                    std::cerr << "Critical input error: " << e.what() << "\n";
                    if (p) delete p;
                }
                
            } else if (choice == 2) {
                cleanup(conductors);
                std::ifstream in("conductors.txt");
                if (!in) throw std::runtime_error("Cannot open file for reading");
                
                std::cout << "Loading...\n";
                try {
                    while (in.peek() != EOF) {
                        std::string type;
                        
                        // Читаємо тип
                        if (!(in >> type)) break; 
                        
                        SignalConductor* p = nullptr;
                        if (type == "COAX") {
                            p = new CoaxialCable();
                        } else if (type == "FIBER") {
                            p = new FiberOptic();
                        } else {
                            std::cerr << "Unknown type '" << type << "' found in file. Skipping.\n";
                            in.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                            continue;
                        }
                        
                        p->loadFromFile(in);
                        conductors.push_back(p);
                    }
                    in.close();
                    std::cout << "Loaded\n";
                } catch (const std::exception& e) {
                    std::cerr << "Error during file loading: " << e.what() << "\n";
                    in.close();
                }

            } else if (choice == 3) {
                if (conductors.empty()) {
                    std::cout << "List is empty.\n";
                    continue;
                }
                std::sort(conductors.begin(), conductors.end(), [](SignalConductor* a, SignalConductor* b){ return *b < *a; }); 
                
                std::cout << "--- DISPLAYING AND TESTING OPERATORS ---\n";
                for (auto p : conductors) {
                    p->display();
                    std::cout << "Stream Output: " << *p << "\n";
                    std::cout << "--------------------------------\n";
                }
                
                if (conductors.size() >= 2) {
                    *conductors[0] += 10.0;
                    std::cout << "Added 10 m to first conductor length\n";
                    std::cout << "Comparison check: " << conductors[0]->typeName() << " vs " << conductors[1]->typeName() << ": "
                              << (*conductors[0] < *conductors[1] ? "True" : "False") << "\n";
                }
                
            } else if (choice == 4) {
                std::ofstream out("conductors.txt");
                if (!out) throw std::runtime_error("Cannot open file for writing");
                
                for (auto p : conductors) {
                    out << p->typeName() << "\n"; 
                    p->saveToFile(out);
                }
                out.close();
                std::cout << "Saved\n";

            } else if (choice == 5) {
                break;
            } else {
                std::cout << "Bad choice\n";
            }
        }
    } catch (const std::exception& e) {
        std::cerr << "Critical Error: " << e.what() << "\n";
    }
    
    cleanup(conductors);
    return 0;
}