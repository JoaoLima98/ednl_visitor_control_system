#ifndef VISITLIST_HPP
#define VISITLIST_HPP

#include "VisitRecord.hpp"

struct ListNode {
    VisitRecord* visit;
    ListNode* next;
};

class VisitList {
private:
    ListNode* head; 
    ListNode* tail; 

public:
    VisitList();
    ~VisitList();

    void addVisit(VisitRecord* newVisit);
    VisitRecord* findOpenVisit();
    
    bool hasVisitOnDate(string date);

    
    int count(); 
    

    void printHistory();
};

#endif