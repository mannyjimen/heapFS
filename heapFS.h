#include <vector>
#include <unordered_map>
#include <set>
#include <iostream>
#include <string>
#include <sstream>
#include <algorithm>
#include <memory>

struct File {
    std::string name;
    std::string content;

    File(const std::string& name): name{name} {}
};

struct Directory {
    std::string name;
    std::set<std::string> dirAndFileNames;
    
    std::unordered_map<std::string, std::unique_ptr<Directory>> directories;
    std::unordered_map<std::string, std::unique_ptr<File>> files;

    Directory(const std::string& name): name{name} {}
};

class FileSystem {
    public:

    FileSystem();
    
    //object has qualifiers that are not compatible (removed const at the end of function signature
    //not sure why i had to).
    std::vector<std::string> ls(const std::string& path) const;
    
    //if mkdir ends up altering any directory node that is not the root,
    // will this bypass a 'const' after the function signature?
    void mkdir(const std::string& path);

    void addContentToFile(const std::string& filePath, const std::string& content);
    std::string readContentFromFile(const std::string& filePath) const;

    private:

    std::unique_ptr<Directory> root;

    /*
    returns node of last directory in parsedPath, leaves parsedPath in state where all that is left to
    extract is the fileName, if the last path name is a fileName.

    If path is filePath, pathName only contains fileName to extract.
    If path is dirPath, pathName contains nothing.
    */
    Directory* getLastDirectory(std::stringstream& parsedPath) const;
    
    std::stringstream parsePath(std::string path) const;
    inline void removeForwardSlashes(std::string& path) const;
};