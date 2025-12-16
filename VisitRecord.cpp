#include "VisitRecord.hpp"

VisitRecord::VisitRecord(string date, string entryTime, string reason) {
    this->date = date;
    this->entryTime = entryTime;
    this->reason = reason;
    this->exitTime = ""; // Começa vazio, indicando visita acaba de iniciar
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
    return this->exitTime == ""; // Se vazio, a visita está em andamento
}

void VisitRecord::printRecord() {
    cout << "Data: " << date 
         << " | Entrada: " << entryTime 
         << " | Saída: " << (exitTime.empty() ? "Em Andamento" : exitTime) 
         << " | Motivo: " << reason << endl;
}