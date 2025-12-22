#include "VisitRecord.hpp"

VisitRecord::VisitRecord(string date, string entryTime, string reason) {
    this->date = date;
    this->entryTime = entryTime;
    this->reason = reason;
    this->exitTime = ""; 
}

void VisitRecord::setExitTime(string exitTime) {
    this->exitTime = exitTime;
}

string VisitRecord::getExitTime() {
    return this->exitTime;
}

string VisitRecord::getDate() {
    return this->date;
}

bool VisitRecord::isOpen() {
    return this->exitTime == ""; 
}

void VisitRecord::printRecord() {
    cout << "Data: " << date 
         << " | Entrada: " << entryTime 
         << " | Saida: " << (exitTime.empty() ? "Em Andamento" : exitTime) 
         << " | Motivo: " << reason << endl;
}