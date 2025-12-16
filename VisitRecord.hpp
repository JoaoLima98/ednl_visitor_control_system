#ifndef VISITRECORD_HPP
#define VISITRECORD_HPP

#include <string>
#include <iostream>

using namespace std;

class VisitRecord {
private:
    string date;
    string entryTime;
    string exitTime;
    string reason;

public:
    
    VisitRecord(string date, string entryTime, string reason);

    
    void setExitTime(string exitTime);
    string getExitTime();
    string getDate();
    
    
    bool isOpen();

    
    void printRecord();
};

#endif