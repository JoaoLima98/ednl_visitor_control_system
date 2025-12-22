#include "FileLoader.hpp"
#include "Visitor.hpp"
#include <fstream>
#include <sstream>
#include <iostream>

void FileLoader::loadVisitors(const std::string& filename,
                              RBTree& tree) {

    std::ifstream file(filename);

    if (!file.is_open()) {
        std::cerr << "Erro ao abrir o arquivo: " << filename << std::endl;
        return;
    }

    std::string line;
    getline(file, line); // pula cabeçalho CPF;NOME;ORIGEM

    while (getline(file, line)) {
        std::stringstream ss(line);

        std::string cpf, nome, origem;

        getline(ss, cpf, ';');
        getline(ss, nome, ';');
        getline(ss, origem, ';');

        // Evita duplicação
        if (tree.search(cpf) == nullptr) {
            Visitor* v = new Visitor(cpf, nome, origem);
            tree.insert(v);
        }
    }

    file.close();

    std::cout << "Visitantes carregados automaticamente do arquivo.\n";
}
