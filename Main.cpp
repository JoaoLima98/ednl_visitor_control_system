#include <iostream>
#include <string>
#include "RBTree.hpp"
#include "FileLoader.hpp"

using namespace std;

void showMenu() {
    cout << "\n--- SISTEMA DE CONTROLE DE VISITANTES (RB Tree) ---" << endl;
    cout << "1. Cadastrar Visitante (Manual)" << endl;
    cout << "2. Registrar Entrada (Cadastro automatico se nao existir)" << endl;
    cout << "3. Registrar Saida" << endl;
    cout << "4. Buscar Visitante e Ver Historico" << endl;
    cout << "5. Remover Visitante" << endl;
    cout << "6. Relatorio Geral (Ordem de CPF)" << endl;
    cout << "7. Relatorio: Percurso em Largura (CPF e Cor)" << endl;
    cout << "8. Relatorio: Quantidade de Visitantes em uma Data" << endl;
    cout << "0. Sair" << endl;
    cout << "Escolha: ";
}

int main() {
    RBTree tree;
    FileLoader::loadVisitors("visitantes.txt", tree);
    int option;
    string cpf, nome, origem, data, hora, motivo;

    do {
        showMenu();
        cin >> option;
        cin.ignore(); 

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

        case 2: 
            cout << "CPF do Visitante: "; getline(cin, cpf);
            {
                Visitor* v = tree.search(cpf);
                
                if (v == nullptr) {
                    cout << "Visitante nao encontrado. Iniciando cadastro automatico..." << endl;
                    cout << "Nome: "; getline(cin, nome);
                    cout << "Origem: "; getline(cin, origem);
                    v = new Visitor(cpf, nome, origem);
                    tree.insert(v);
                    cout << "Cadastro realizado! Continuando registro de entrada..." << endl;
                }

                if (v->hasOpenVisit()) {
                    cout << "Erro: Este visitante ja possui uma entrada sem saida." << endl;
                } else {
                    cout << "Data (DD/MM/AAAA): "; getline(cin, data);
                    cout << "Hora de Entrada: "; getline(cin, hora);
                    cout << "Motivo: "; getline(cin, motivo);
                    v->registerEntry(data, hora, motivo);
                    cout << "Entrada registrada para " << v->getName() << "!" << endl;
                }
            }
            break;

        case 3: 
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
                        cout << "Erro: Nenhuma visita em aberto encontrada." << endl;
                    }
                }
            }
            break;

        case 4: 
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
            if (tree.remove(cpf)) {
                cout << "Visitante removido com sucesso." << endl;
            } else {
                cout << "Erro ao remover (Visitante nao encontrado ou possui pendencias)." << endl;
            }
            break;

        case 6: 
            tree.printReportByCPF();
            break;

        case 7: 
            tree.breadthFirstPrint();
            break;

        case 8: 
            cout << "Digite a data para contagem (DD/MM/AAAA): "; 
            getline(cin, data);
            {
                int qtd = tree.countVisitorsOnDate(data);
                cout << "Numero de visitantes no dia " << data << ": " << qtd << endl;
            }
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
