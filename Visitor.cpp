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
    history.addVisit(newVisit);
}

bool Visitor::registerExit(string exitTime) {
    VisitRecord* openVisit = history.findOpenVisit();

    if (openVisit != nullptr) {
        openVisit->setExitTime(exitTime);
        return true;
    }
    return false; 
}

bool Visitor::hasOpenVisit() {
    return (history.findOpenVisit() != nullptr);
}

bool Visitor::visitedOnDate(string date) {
    return history.hasVisitOnDate(date);
}
int Visitor::getVisitCount() {
    return history.count();
}
void Visitor::printVisitorInfo() {
    cout << "Visitor: " << name << " (CPF: " << cpf << ")" << endl;
    cout << "Origin: " << origin << endl;
}

void Visitor::printFullHistory() {
    printVisitorInfo();
    cout << "--- Historico de Visitas ---" << endl;
    history.printHistory();
    cout << "----------------------------" << endl;
}