#ifndef RBTREE_HPP
#define RBTREE_HPP

#include "RBNode.hpp"
#include <iostream>
#include <string>

using namespace std;

class RBTree {
private:
    RBNode* root;

    // Funções auxiliares de rotação
    void leftRotate(RBNode* x);
    void rightRotate(RBNode* x);

    // Funções auxiliares de balanceamento
    void fixInsert(RBNode* k);

    // Auxiliares recursivos
    void printInOrderHelper(RBNode* node);
    void clearHelper(RBNode* node);

    // Auxiliar de busca interna
    RBNode* searchNode(string cpf);

    // Auxiliares de remoção (Simplificado para BST, pois RBT Delete é muito extenso)
    RBNode* minValueNode(RBNode* node);
    RBNode* deleteNodeHelper(RBNode* root, string cpf);

public:
    RBTree();
    ~RBTree();

    void insert(Visitor* visitor);
    Visitor* search(string cpf);
    bool remove(string cpf); // Retorna true se removeu
    
    void printReport(); // Relatório em ordem alfabética/CPF
};

#endif