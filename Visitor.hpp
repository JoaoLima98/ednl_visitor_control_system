#ifndef VISITOR_HPP
#define VISITOR_HPP

#include <string>
#include <iostream>
#include "VisitList.hpp"

using namespace std;

class Visitor {
private:
    string cpf;
    string name;
    string origin;
    VisitList history;

public:
    
    Visitor(string cpf, string name, string origin);

    string getCpf();
    string getName();
    string getOrigin();

    void registerEntry(string date, string time, string reason);
    bool registerExit(string exitTime); // Retorna falso se não encontrar visita
    
    // Validação para remoção
    bool hasOpenVisit();

    void printVisitorInfo();
    void printFullHistory();
};

#endif