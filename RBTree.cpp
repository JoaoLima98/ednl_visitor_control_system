#include "RBTree.hpp"

RBTree::RBTree() {
    // Inicializa o T.NIL como PRETO
    this->nil = new RBNode(nullptr);
    this->nil->setColor(BLACK);
    this->nil->setLeft(nullptr);
    this->nil->setRight(nullptr);

    this->root = this->nil; 
}

RBTree::~RBTree() {
    clearHelper(root);
    delete nil; 
}

void RBTree::clearHelper(RBNode* node) {
    if (node != nil) {
        clearHelper(node->getLeft());
        clearHelper(node->getRight());
        delete node->getVisitor(); 
        delete node;              
    }
}

// --- Rotacoes ---

void RBTree::leftRotate(RBNode* x) {
    RBNode* y = x->getRight();
    x->setRight(y->getLeft());

    if (y->getLeft() != nil) {
        y->getLeft()->setParent(x);
    }

    y->setParent(x->getParent());

    if (x->getParent() == nil) {
        this->root = y;
    } else if (x == x->getParent()->getLeft()) {
        x->getParent()->setLeft(y);
    } else {
        x->getParent()->setRight(y);
    }

    y->setLeft(x);
    x->setParent(y);
}

void RBTree::rightRotate(RBNode* y) {
    RBNode* x = y->getLeft();
    y->setLeft(x->getRight());

    if (x->getRight() != nil) {
        x->getRight()->setParent(y);
    }

    x->setParent(y->getParent());

    if (y->getParent() == nil) {
        this->root = x;
    } else if (y == y->getParent()->getLeft()) {
        y->getParent()->setLeft(x);
    } else {
        y->getParent()->setRight(x);
    }

    x->setRight(y);
    y->setParent(x);
}

// --- Insercao ---

void RBTree::insert(Visitor* visitor) {
    RBNode* z = new RBNode(visitor);
    RBNode* y = nil;
    RBNode* x = this->root;

    while (x != nil) {
        y = x;
        if (z->getVisitor()->getCpf() < x->getVisitor()->getCpf()) {
            x = x->getLeft();
        } else {
            x = x->getRight();
        }
    }

    z->setParent(y);

    if (y == nil) {
        this->root = z;
    } else if (z->getVisitor()->getCpf() < y->getVisitor()->getCpf()) {
        y->setLeft(z);
    } else {
        y->setRight(z);
    }

    z->setLeft(nil);
    z->setRight(nil);
    z->setColor(RED);

    fixInsert(z);
}

void RBTree::fixInsert(RBNode* k) {
    RBNode* u;
    while (k->getParent()->getColor() == RED) {
        if (k->getParent() == k->getParent()->getParent()->getRight()) {
            u = k->getParent()->getParent()->getLeft();
            if (u->getColor() == RED) {
                u->setColor(BLACK);
                k->getParent()->setColor(BLACK);
                k->getParent()->getParent()->setColor(RED);
                k = k->getParent()->getParent();
            } else {
                if (k == k->getParent()->getLeft()) {
                    k = k->getParent();
                    rightRotate(k);
                }
                k->getParent()->setColor(BLACK);
                k->getParent()->getParent()->setColor(RED);
                leftRotate(k->getParent()->getParent());
            }
        } else {
            u = k->getParent()->getParent()->getRight();
            if (u->getColor() == RED) {
                u->setColor(BLACK);
                k->getParent()->setColor(BLACK);
                k->getParent()->getParent()->setColor(RED);
                k = k->getParent()->getParent();
            } else {
                if (k == k->getParent()->getRight()) {
                    k = k->getParent();
                    leftRotate(k);
                }
                k->getParent()->setColor(BLACK);
                k->getParent()->getParent()->setColor(RED);
                rightRotate(k->getParent()->getParent());
            }
        }
        if (k == root) break;
    }
    root->setColor(BLACK);
}

// --- Busca ---

RBNode* RBTree::searchNode(string cpf) {
    RBNode* current = root;
    while (current != nil) {
        string currentCpf = current->getVisitor()->getCpf();
        if (cpf == currentCpf) {
            return current;
        } else if (cpf < currentCpf) {
            current = current->getLeft();
        } else {
            current = current->getRight();
        }
    }
    return nullptr; 
}

Visitor* RBTree::search(string cpf) {
    RBNode* node = searchNode(cpf);
    return (node != nullptr) ? node->getVisitor() : nullptr;
}

// --- Relatorios ---

void RBTree::printInOrderHelper(RBNode* node) {
    if (node != nil) {
        printInOrderHelper(node->getLeft());
        Visitor* v = node->getVisitor();
        cout << "CPF: " << v->getCpf() << " | Nome: " << v->getName() << endl;
        printInOrderHelper(node->getRight());
    }
}

void RBTree::printReportByCPF() {
    if (root == nil) {
        cout << "Nenhum visitante cadastrado." << endl;
        return;
    }
    cout << "=== Lista de Visitantes (Ordenado por CPF) ===" << endl;
    printInOrderHelper(root);
}

void RBTree::breadthFirstPrint() {
    if (root == nil) {
        cout << "Arvore vazia." << endl;
        return;
    }

    queue<RBNode*> q;
    q.push(root);

    cout << "=== Percurso em Largura (CPF - Cor) ===" << endl;
    while (!q.empty()) {
        RBNode* curr = q.front();
        q.pop();

        string corStr = (curr->getColor() == RED) ? "RUBRO" : "NEGRO";
        cout << "[" << curr->getVisitor()->getCpf() << " - " << corStr << "] ";

        if (curr->getLeft() != nil) q.push(curr->getLeft());
        if (curr->getRight() != nil) q.push(curr->getRight());
    }
    cout << endl;
}

void RBTree::countDateHelper(RBNode* node, string date, int& count) {
    if (node != nil) {
        countDateHelper(node->getLeft(), date, count);
        if (node->getVisitor()->visitedOnDate(date)) {
            count++;
        }
        countDateHelper(node->getRight(), date, count);
    }
}

int RBTree::countVisitorsOnDate(string date) {
    int count = 0;
    countDateHelper(root, date, count);
    return count;
}

// --- Remocao (Simplificada BST com suporte a NIL) ---

RBNode* RBTree::minValueNode(RBNode* node) {
    RBNode* current = node;
    while (current->getLeft() != nil)
        current = current->getLeft();
    return current;
}

RBNode* RBTree::deleteNodeHelper(RBNode* root, string cpf) {
    if (root == nil) return root;

    string rootCpf = root->getVisitor()->getCpf();

    if (cpf < rootCpf) {
        root->setLeft(deleteNodeHelper(root->getLeft(), cpf));
    } else if (cpf > rootCpf) {
        root->setRight(deleteNodeHelper(root->getRight(), cpf));
    } else {
        if (root->getVisitor()->hasOpenVisit()) {
            cout << "ERRO: Visitante com saida pendente nao pode ser removido." << endl;
            return root;
        }

        if ((root->getLeft() == nil) || (root->getRight() == nil)) {
            RBNode* temp = (root->getLeft() != nil) ? root->getLeft() : root->getRight();

            if (temp == nil) { 
                temp = root;
                root = nil;
            } else { 
                root = temp; 
            }
            if(temp != root) { 
                 delete temp->getVisitor();
                 delete temp;
            }
        } else {
            RBNode* temp = minValueNode(root->getRight());
            Visitor* tempVis = temp->getVisitor();
            
            // Clonagem simplificada para evitar problemas de ponteiro na troca
            Visitor* newV = new Visitor(tempVis->getCpf(), tempVis->getName(), tempVis->getOrigin());
            
            Visitor* oldV = root->getVisitor();
            root->setVisitor(temp->getVisitor());
            
            // O ideal seria remover o nó sucessor corretamente, aqui apenas trocamos o valor
            // Para manter simples e funcional para o trabalho:
            temp->setVisitor(oldV); // Joga o velho pro nó que vai ser deletado

            string tempCpf = root->getVisitor()->getCpf();
            root->setRight(deleteNodeHelper(root->getRight(), tempCpf));
        }
    }
    return root;
}

void RBTree::printInOrderHelper(RBNode* node) {
    if (node != nil) {
        printInOrderHelper(node->getLeft());
        Visitor* v = node->getVisitor();
        
        // CORREÇÃO AQUI: Adicionado "Visitas: X"
        cout << "CPF: " << v->getCpf() 
             << " | Nome: " << v->getName() 
             << " | Visitas: " << v->getVisitCount() << endl;

        printInOrderHelper(node->getRight());
    }
}

bool RBTree::remove(string cpf) {
    if (searchNode(cpf) == nullptr) return false;
    this->root = deleteNodeHelper(this->root, cpf);
    return true;
}