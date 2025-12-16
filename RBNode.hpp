#ifndef RBNODE_HPP
#define RBNODE_HPP

#include "Visitor.hpp"

// Enumeration foi recomendado pelo professor Leandro na última apresentação
enum Color { RED, BLACK };

class RBNode {
private:
    Visitor* visitor;  // Os dados (a chave está dentro de visitor->getCpf())
    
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