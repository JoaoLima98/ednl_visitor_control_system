#include "VisitList.hpp"

VisitList::VisitList() {
    this->head = nullptr;
    this->tail = nullptr;
}

VisitList::~VisitList() {
    ListNode* current = head;
    while (current != nullptr) {
        ListNode* temp = current;
        current = current->next;
        delete temp->visit; // Limpa objeto Visita
        delete temp;        // lompa nó da lista
    }
}

void VisitList::addVisit(VisitRecord* newVisit) {
    ListNode* newNode = new ListNode;
    newNode->visit = newVisit;
    newNode->next = nullptr;

    if (head == nullptr) {
        head = newNode;
        tail = newNode;
    } else {
        tail->next = newNode;
        tail = newNode;
    }
}

VisitRecord* VisitList::findOpenVisit() {
    // localizar o último registro sem saída
    ListNode* current = head;
    VisitRecord* openVisit = nullptr;

    while (current != nullptr) {
        if (current->visit->isOpen()) {
            openVisit = current->visit; 
        }
        current = current->next;
    }
    return openVisit;
}

void VisitList::printHistory() {
    ListNode* current = head;
    if (current == nullptr) {
        cout << "Nenhum histórico encontrado." << endl;
        return;
    }

    while (current != nullptr) {
        current->visit->printRecord();
        current = current->next;
    }   
}