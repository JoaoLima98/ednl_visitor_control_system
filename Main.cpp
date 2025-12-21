#include <iostream>
#include <string>
#include "RBTree.hpp"

using namespace std;

void showMenu() {
    cout << "\n--- SISTEMA DE CONTROLE DE VISITANTES (RB Tree) ---" << endl;
    cout << "1. Cadastrar Visitante" << endl;
    cout << "2. Registrar Entrada" << endl;
    cout << "3. Registrar Saida" << endl;
    cout << "4. Buscar Visitante e Ver Historico" << endl;
    cout << "5. Remover Visitante" << endl;
    cout << "6. Relatorio Geral (Ordem de CPF)" << endl;
    cout << "0. Sair" << endl;
    cout << "Escolha: ";
}

int main() {
    RBTree tree;
    int option;

    do {
        showMenu();
        cin >> option;
        cin.ignore(); 

        string cpf, nome, origem, data, hora, motivo;

        switch (option) {
        case 1: 
            cout << "CPF: "; getline(cin, cpf);
            if (tree.search(cpf) != nullptr) {
                cout << "Erro: Visitante ja cadastrado!" << endl;
            } else {
                cout << "Nome: "; getline(cin, nome);
                cout << "Origem: "; getline(cin, origem);
                Visitor* v = new Visitor(cpf, nome, origem);
                tree.insert(v);
                cout << "Visitante cadastrado com sucesso!" << endl;
            }
            break;

        case 2: // Entrada
            cout << "CPF do Visitante: "; getline(cin, cpf);
            {
                Visitor* v = tree.search(cpf);
                if (v == nullptr) {
                    cout << "Visitante nao encontrado. Cadastre-o primeiro." << endl;
                } else {
                    if (v->hasOpenVisit()) {
                        cout << "Erro: Este visitante ja possui uma entrada sem saida." << endl;
                    } else {
                        cout << "Data (DD/MM/AAAA): "; getline(cin, data);
                        cout << "Hora de Entrada: "; getline(cin, hora);
                        cout << "Motivo: "; getline(cin, motivo);
                        v->registerEntry(data, hora, motivo);
                        cout << "Entrada registrada!" << endl;
                    }
                }
            }
            break;

        case 3: // Saída
            cout << "CPF do Visitante: "; getline(cin, cpf);
            {
                Visitor* v = tree.search(cpf);
                if (v == nullptr) {
                    cout << "Visitante nao encontrado." << endl;
                } else {
                    cout << "Hora de Saida: "; getline(cin, hora);
                    if (v->registerExit(hora)) {
                        cout << "Saida registrada com sucesso!" << endl;
                    } else {
                        cout << "Erro: Nenhuma visita em aberto encontrada para este visitante." << endl;
                    }
                }
            }
            break;

        case 4: // Buscar
            cout << "CPF a buscar: "; getline(cin, cpf);
            {
                Visitor* v = tree.search(cpf);
                if (v != nullptr) {
                    v->printFullHistory();
                } else {
                    cout << "Visitante nao encontrado." << endl;
                }
            }
            break;

        case 5: 
            cout << "CPF a remover: "; getline(cin, cpf);
            {
                if (tree.remove(cpf)) {
                    cout << "Visitante removido (ou tentado remover, verifique erro acima)." << endl;
                } else {
                    cout << "Visitante nao encontrado." << endl;
                }
            }
            break;

        case 6: // Relatório Geral
            tree.printReportByCPF(); // Mudou o nome
            break;
            
        case 7: 
            tree.breadthFirstPrint();
            break;
            
        case 8: 
            cout << "Digite a data (DD/MM/AAAA): "; getline(cin, data);
            cout << "Funcionalidade pendente de ajuste na classe Visitor." << endl;
            break;

        case 0:
            cout << "Encerrando..." << endl;
            break;

        default:
            cout << "Opcao invalida!" << endl;
        }

    } while (option != 0);

    return 0;
}