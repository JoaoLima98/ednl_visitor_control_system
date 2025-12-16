#ifndef VISITLIST_HPP
#define VISITLIST_HPP

#include "VisitRecord.hpp"


struct ListNode {
    VisitRecord* visit;
    ListNode* next;
};

class VisitList {
private:
    ListNode* head; // cabeca
    ListNode* tail; // cauda

public:
    VisitList();
    ~VisitList(); // destrutor (professor leandro ensinou na aula)

    
    void addVisit(VisitRecord* newVisit);

   // Busca a última visita que não tem horário de saída (para registrar saída)
    VisitRecord* findOpenVisit();

   
    void printHistory();
};

#endif