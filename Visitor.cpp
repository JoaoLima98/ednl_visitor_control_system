#include "Visitor.hpp"

Visitor::Visitor(string cpf, string name, string origin) {
    this->cpf = cpf;
    this->name = name;
    this->origin = origin;
}

string Visitor::getCpf() {
    return this->cpf;
}

string Visitor::getName() {
    return this->name;
}

string Visitor::getOrigin() {
    return this->origin;
}

void Visitor::registerEntry(string date, string time, string reason) {
    VisitRecord* newVisit = new VisitRecord(date, time, reason);
    // adiaciona na lista interna
    history.addVisit(newVisit);
}

bool Visitor::registerExit(string exitTime) {
    // encontra a visita que está atualmente aberta (sem horário de saída)
    VisitRecord* openVisit = history.findOpenVisit();

    if (openVisit != nullptr) {
        openVisit->setExitTime(exitTime);
        return true;
    }
    
    return false; 
}

bool Visitor::hasOpenVisit() {
    // Se findOpenVisit retornar um ponteiro, significa que há uma visita ativa
    return (history.findOpenVisit() != nullptr);
}

void Visitor::printVisitorInfo() {
    cout << "Visitor: " << name << " (CPF: " << cpf << ")" << endl;
    cout << "Origin: " << origin << endl;
}

void Visitor::printFullHistory() {
    printVisitorInfo();
    cout << "--- Visit History ---" << endl;
    history.printHistory();
    cout << "---------------------" << endl;
}