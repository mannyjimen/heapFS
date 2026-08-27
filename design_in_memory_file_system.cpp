#include <vector>
#include <unordered_map>
#include <set>
#include <iostream>
#include <string>
#include <sstream>
#include <algorithm>
#include <cassert>

struct File {
    std::string name;
    std::string content;

    File(const std::string& name): name{name} {}
};

struct Directory {
    std::string name;
    std::set<std::string> dirAndFileNames;
    
    std::unordered_map<std::string, Directory*> directories;
    std::unordered_map<std::string, File*> files;

    Directory(const std::string& name): name{name} {}
};

class FileSystem {
    public:

    FileSystem() { root = new Directory("/"); }

    //object has qualifiers that are not compatible (removed const at the end of function signature
    //not sure why i had to).
    std::vector<std::string> ls(const std::string& path) const {
        std::stringstream parsedPath = parsePath(path);

        Directory* dir = getLastDirectory(parsedPath);

        std::string fileName;
        if (parsedPath >> fileName) {
            return {fileName};
        }

        std::vector<std::string> allNames(
            dir->dirAndFileNames.begin(),
            dir->dirAndFileNames.end());
        
        return allNames;
    }

    //if mkdir ends up altering any directory node that is not the root,
    // will this bypass a 'const' after the function signature?
    void mkdir(const std::string& path) {
        std::stringstream parsedPath = parsePath(path);

        Directory* currentDir = root;
        std::string nextDir;

        while (parsedPath >> nextDir) {
            if (!currentDir->directories.count(nextDir)) {
                Directory* newDir = new Directory(nextDir);

                currentDir->directories[nextDir] = newDir;
                currentDir->dirAndFileNames.insert(nextDir);
            }

            currentDir = currentDir->directories[nextDir];
        }
    }

    void addContentToFile(const std::string& filePath, const std::string& content) {
        std::stringstream parsedPath = parsePath(filePath);

        Directory* dir = getLastDirectory(parsedPath);

        std::string fileName;
        parsedPath >> fileName;

        if (!dir->files.count(fileName)) {
            File* newFile = new File(fileName);
            dir->files[fileName] = newFile;
            dir->dirAndFileNames.insert(fileName);
        }

        File* file = dir->files[fileName];
        file->content += content;
    }

    std::string readContentFromFile(const std::string& filePath) {
        std::stringstream parsedPath = parsePath(filePath);

        Directory* dir = getLastDirectory(parsedPath);

        std::string fileName;
        parsedPath >> fileName;

        return dir->files[fileName]->content;
    }

    private:

    Directory* root;

    /*
    returns node of last directory in parsedPath, leaves parsedPath in state where all that is left to
    extract is the fileName, if the last path name is a fileName.

    If path is filePath, pathName only contains fileName to extract.
    If path is dirPath, pathName contains nothing.
     */

    Directory* getLastDirectory(std::stringstream& parsedPath) const {
        Directory* currentDir = root;
        std::string nextDir;

        while (parsedPath >> nextDir) {
            // we are at the directory that contains the file we want to write to.
            if (!currentDir->directories.count(nextDir)) {
                parsedPath = std::stringstream(nextDir);
                return currentDir;
            }

            currentDir = currentDir->directories[nextDir];
        }

        parsedPath = std::stringstream("");

        return currentDir;
    }

    std::stringstream parsePath(std::string path) const {
        removeForwardSlashes(path);
        std::stringstream ss(path);
        return ss;
    }

    inline void removeForwardSlashes(std::string& path) const {
        std::replace(path.begin(), path.end(), '/', ' ');
    }
};


void printVec(const std::vector<std::string>& vec) {
    std::cout << "{ ";
    for (auto s: vec) {
        std::cout << s << " ";
    }
    std::cout << "}\n";
}
int main() {
    FileSystem fs;
    printVec(fs.ls("/"));
    fs.mkdir("/a/b/c");
    fs.addContentToFile("/a/b/c/d", "hello");
    printVec(fs.ls("/"));
    std::cout << fs.readContentFromFile("/a/b/c/d") << "\n";
}