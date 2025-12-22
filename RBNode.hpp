#ifndef RBNODE_HPP
#define RBNODE_HPP

#include "Visitor.hpp"

// Enumeração para cor
enum Color { RED, BLACK };

class RBNode {
private:
    Visitor* visitor; 
    
    RBNode* parent;
    RBNode* left;
    RBNode* right;
    
    Color color;

public:
    RBNode(Visitor* visitor);

    void setVisitor(Visitor* v);
    Visitor* getVisitor();

    void setParent(RBNode* p);
    RBNode* getParent();

    void setLeft(RBNode* l);
    RBNode* getLeft();

    void setRight(RBNode* r);
    RBNode* getRight();

    void setColor(Color c);
    Color getColor();
};

#endif