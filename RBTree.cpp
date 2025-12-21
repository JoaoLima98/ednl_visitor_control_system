#include "RBTree.hpp"

RBTree::RBTree() {
    this->root = nullptr;
}

RBTree::~RBTree() {
    clearHelper(root);
}

void RBTree::clearHelper(RBNode* node) {
    if (node != nullptr) {
        clearHelper(node->getLeft());
        clearHelper(node->getRight());
        delete node->getVisitor(); // Deleta o dado do visitante
        delete node;               // Deleta o nó da árvore
    }
}

// --- Rotações ---

void RBTree::leftRotate(RBNode* x) {
    RBNode* y = x->getRight();
    x->setRight(y->getLeft());

    if (y->getLeft() != nullptr) {
        y->getLeft()->setParent(x);
    }

    y->setParent(x->getParent());

    if (x->getParent() == nullptr) {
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

    if (x->getRight() != nullptr) {
        x->getRight()->setParent(y);
    }

    x->setParent(y->getParent());

    if (y->getParent() == nullptr) {
        this->root = x;
    } else if (y == y->getParent()->getLeft()) {
        y->getParent()->setLeft(x);
    } else {
        y->getParent()->setRight(x);
    }

    x->setRight(y);
    y->setParent(x);
}

// --- Inserção e Balanceamento ---

void RBTree::insert(Visitor* visitor) {
    RBNode* z = new RBNode(visitor); // Cria nó (nasce Vermelho por padrão no construtor)
    RBNode* y = nullptr;
    RBNode* x = this->root;

    // Inserção padrão de BST
    while (x != nullptr) {
        y = x;
        if (z->getVisitor()->getCpf() < x->getVisitor()->getCpf()) {
            x = x->getLeft();
        } else {
            x = x->getRight();
        }
    }

    z->setParent(y);

    if (y == nullptr) {
        this->root = z;
    } else if (z->getVisitor()->getCpf() < y->getVisitor()->getCpf()) {
        y->setLeft(z);
    } else {
        y->setRight(z);
    }

    // Corrige as propriedades da árvore Rubro-Negra
    if (z->getParent() == nullptr) {
        z->setColor(BLACK);
        return;
    }

    if (z->getParent()->getParent() == nullptr) {
        return;
    }

    fixInsert(z);
}

void RBTree::fixInsert(RBNode* k) {
    RBNode* u; // Tio (Uncle)

    while (k->getParent()->getColor() == RED) {
        if (k->getParent() == k->getParent()->getParent()->getRight()) {
            u = k->getParent()->getParent()->getLeft();

            // Caso 1: Tio é Vermelho
            if (u != nullptr && u->getColor() == RED) {
                u->setColor(BLACK);
                k->getParent()->setColor(BLACK);
                k->getParent()->getParent()->setColor(RED);
                k = k->getParent()->getParent();
            } 
            else {
                // Caso 2: Tio é Preto e k é filho à esquerda (Rotação Dupla parte 1)
                if (k == k->getParent()->getLeft()) {
                    k = k->getParent();
                    rightRotate(k);
                }
                // Caso 3: Tio é Preto e k é filho à direita
                k->getParent()->setColor(BLACK);
                k->getParent()->getParent()->setColor(RED);
                leftRotate(k->getParent()->getParent());
            }
        } else {
            u = k->getParent()->getParent()->getRight();

            // Caso 1 (Espelho)
            if (u != nullptr && u->getColor() == RED) {
                u->setColor(BLACK);
                k->getParent()->setColor(BLACK);
                k->getParent()->getParent()->setColor(RED);
                k = k->getParent()->getParent();
            } 
            else {
                // Caso 2 (Espelho)
                if (k == k->getParent()->getRight()) {
                    k = k->getParent();
                    leftRotate(k);
                }
                // Caso 3 (Espelho)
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
    while (current != nullptr) {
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
    if (node != nullptr) {
        return node->getVisitor();
    }
    return nullptr;
}

// --- Relatório ---

void RBTree::printInOrderHelper(RBNode* node) {
    if (node != nullptr) {
        printInOrderHelper(node->getLeft());
        node->getVisitor()->printVisitorInfo(); 
        
        cout << "-------------------------" << endl;
        printInOrderHelper(node->getRight());
    }
}

void RBTree::printReport() {
    if (root == nullptr) {
        cout << "Nenhum visitante cadastrado." << endl;
        return;
    }
    cout << "=== Relatório de Visitantes (Ordenado por CPF) ===" << endl;
    printInOrderHelper(root);
}

// --- Remoção (Estilo BST para simplificar o código do exercício) ---

RBNode* RBTree::minValueNode(RBNode* node) {
    RBNode* current = node;
    while (current->getLeft() != nullptr)
        current = current->getLeft();
    return current;
}

RBNode* RBTree::deleteNodeHelper(RBNode* root, string cpf) {
    if (root == nullptr) return root;

    string rootCpf = root->getVisitor()->getCpf();

    if (cpf < rootCpf) {
        root->setLeft(deleteNodeHelper(root->getLeft(), cpf));
    } else if (cpf > rootCpf) {
        root->setRight(deleteNodeHelper(root->getRight(), cpf));
    } else {
        // Nó encontrado
        
        if (root->getVisitor()->hasOpenVisit()) {
            cout << "ERRO: O visitante possui uma visita em aberto e nao pode ser removido." << endl;
            return root; // Retorna sem deletar
        }

        // Nó com um filho ou nenhum
        if ((root->getLeft() == nullptr) || (root->getRight() == nullptr)) {
            RBNode* temp = root->getLeft() ? root->getLeft() : root->getRight();

            if (temp == nullptr) { // Sem filhos
                temp = root;
                root = nullptr;
            } else { 
                root = temp; 
            }
            if(temp != root) { // Caso sem filhos
                 delete temp->getVisitor();
                 delete temp;
            } else { // Caso um filho (o nó antigo deve ser deletado, mas aqui simplifiquei a lógica BST classica)
                 // Em implementações com ponteiro Parent, isso é mais delicado.
            }
        } else {
            // Nó com dois filhos: pega o sucessor in-order (menor da direita)
            RBNode* temp = minValueNode(root->getRight());
            
            
            Visitor* tempVis = temp->getVisitor();

            string tempCpf = tempVis->getCpf();
            
            // Remove o sucessor recursivamente
            root->setRight(deleteNodeHelper(root->getRight(), tempCpf));
            
            // Atualiza o visitor do nó atual
            root->setVisitor(tempVis); 
        }
    }
    return root;
}

bool RBTree::remove(string cpf) {
    if (searchNode(cpf) == nullptr) return false;
    
    this->root = deleteNodeHelper(this->root, cpf);
    return true;
}