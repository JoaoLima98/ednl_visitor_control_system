#include "RBNode.hpp"

RBNode::RBNode(Visitor* visitor) {
    this->visitor = visitor;
    
    this->parent = nullptr;
    this->left = nullptr;
    this->right = nullptr;

    // nasce Vermelho para evitar violar a regra da "Altura Negra"
    this->color = RED;
}


void RBNode::setVisitor(Visitor* v) {
    this->visitor = v;
}

Visitor* RBNode::getVisitor() {
    return this->visitor;
}

void RBNode::setParent(RBNode* p) {
    this->parent = p;
}

RBNode* RBNode::getParent() {
    return this->parent;
}

void RBNode::setLeft(RBNode* l) {
    this->left = l;
}

RBNode* RBNode::getLeft() {
    return this->left;
}

void RBNode::setRight(RBNode* r) {
    this->right = r;
}

RBNode* RBNode::getRight() {
    return this->right;
}

void RBNode::setColor(Color c) {
    this->color = c;
}

Color RBNode::getColor() {
    return this->color;
}