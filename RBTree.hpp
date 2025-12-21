#ifndef RBTREE_HPP
#define RBTREE_HPP

#include "RBNode.hpp"
#include <iostream>
#include <string>
#include <queue> // Permitido pelo PDF para "auxiliar operações"

using namespace std;

class RBTree {
private:
    RBNode* root;
    RBNode* nil; 
    
    void leftRotate(RBNode* x);
    void rightRotate(RBNode* x);
    void fixInsert(RBNode* k);

    // Auxiliares recursivos
    void printInOrderHelper(RBNode* node);
    void countDateHelper(RBNode* node, string date, int& count);
    void clearHelper(RBNode* node);

    RBNode* searchNode(string cpf);
    RBNode* minValueNode(RBNode* node);
    RBNode* deleteNodeHelper(RBNode* root, string cpf);

public:
    RBTree();
    ~RBTree();

    void insert(Visitor* visitor);
    Visitor* search(string cpf);
    bool remove(string cpf);
    
    
    void printReportByCPF();        
    void breadthFirstPrint();       
    int countVisitorsOnDate(string date); 
};

#endif