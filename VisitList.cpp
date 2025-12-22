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
        delete temp->visit; 
        delete temp;        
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

// Implementacao da busca por data
bool VisitList::hasVisitOnDate(string date) {
    ListNode* current = head;
    while (current != nullptr) {
        if (current->visit->getDate() == date) {
            return true;
        }
        current = current->next;
    }
    return false;
}

void VisitList::printHistory() {
    ListNode* current = head;
    if (current == nullptr) {
        cout << "Nenhum historico encontrado." << endl;
        return;
    }

    while (current != nullptr) {
        current->visit->printRecord();
        current = current->next;
    }   
}

int VisitList::count() {
    int c = 0;
    ListNode* current = head;
    while (current != nullptr) {
        c++;
        current = current->next;
    }
    return c;
}