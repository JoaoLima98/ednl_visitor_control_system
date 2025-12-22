#ifndef FILELOADER_HPP
#define FILELOADER_HPP

#include "RBTree.hpp"
#include <string>

class FileLoader {
public:
    static void loadVisitors(const std::string& filename,
                             RBTree& tree);
};

#endif
