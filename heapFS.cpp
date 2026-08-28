#include "heapFS.h"


FileSystem::FileSystem() { root = std::make_unique<Directory>("/"); }

std::vector<std::string> FileSystem::ls(const std::string& path) const {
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

void FileSystem::mkdir(const std::string& path) {
    std::stringstream parsedPath = parsePath(path);

    Directory* currentDir = root.get();
    std::string nextDir;

    while (parsedPath >> nextDir) {
        if (!currentDir->directories.count(nextDir)) {
            std::unique_ptr<Directory> newDir = std::make_unique<Directory>(nextDir);

            currentDir->directories[nextDir] = std::move(newDir);
            currentDir->dirAndFileNames.insert(nextDir);
        }

        currentDir = currentDir->directories[nextDir].get();
    }
}

void FileSystem::mv(const std::string& sourcePath, const std::string& destinationPath) {
    std::stringstream parsedPath = parsePath(sourcePath);

    Directory* parentDir = getParentDirectory(parsedPath);
    if (parentDir == nullptr) {
        std::cout << "Invalid source path: " << sourcePath << "\n";
        return;
    }

    //we have our parentDir, we have access to the unique_ptr of the object we want to move. 
}

void FileSystem::addContentToFile(const std::string& filePath, const std::string& content) {
    std::stringstream parsedPath = parsePath(filePath);

    Directory* dir = getLastDirectory(parsedPath);

    std::string fileName;
    parsedPath >> fileName;

    if (!dir->files.count(fileName)) {
        std::unique_ptr<File> newFile = std::make_unique<File>(fileName);
        dir->files[fileName] = std::move(newFile);
        dir->dirAndFileNames.insert(fileName);
    }

    File* file = dir->files[fileName].get();
    file->content += content;
}

std::string FileSystem::readContentFromFile(const std::string& filePath) const {
    std::stringstream parsedPath = parsePath(filePath);

    Directory* dir = getLastDirectory(parsedPath);

    std::string fileName;
    parsedPath >> fileName;

    return dir->files[fileName]->content;
}

Directory* FileSystem::getLastDirectory(std::stringstream& parsedPath) const {
    Directory* currentDir = root.get();
    std::string nextDir;

    while (parsedPath >> nextDir) {
        // we are at the directory that contains the file we want to write to.
        if (!currentDir->directories.count(nextDir)) {
            if (!currentDir->files.count(nextDir)) {
                return nullptr;
            }

            parsedPath = std::stringstream(nextDir);
            return currentDir;
        }

        currentDir = currentDir->directories[nextDir].get();
    }

    parsedPath = std::stringstream("");

    return currentDir;
}

Directory* FileSystem::getParentDirectory(std::stringstream& parsedPath) const {
    Directory* currentDir = root.get();
    Directory* prevDir = currentDir;

    std::string nextDir;

    while (parsedPath >> nextDir) {
        //nextDir is fileName
        if (!currentDir->directories.count(nextDir)) {
            if (!currentDir->files.count(nextDir)) {
                return nullptr;
            }

            parsedPath = std::stringstream(nextDir);
            return currentDir;
        }

        prevDir = currentDir;
        currentDir = currentDir->directories.at(nextDir).get();
    }

    parsedPath = std::stringstream(currentDir->name);
    return prevDir;
}

std::stringstream FileSystem::parsePath(std::string path) const {
    removeForwardSlashes(path);
    std::stringstream ss(path);
    return ss;
}

inline void FileSystem::removeForwardSlashes(std::string& path) const {
    std::replace(path.begin(), path.end(), '/', ' ');
}

void FileSystem::printDirInfo(Directory* dir) const {
    std::cout << "Directory Name: " << dir->name << "\n";
    std::cout << "All directory files/directories: " << "\n";
    
    for (auto name : dir->dirAndFileNames) {
        std::cout << name << "\n";
    }
}

void printVec(const std::vector<std::string>& vec) {
    std::cout << "{ ";
    for (auto s: vec) {
        std::cout << s << " ";
    }
    std::cout << "}\n";
}

int main() {
    FileSystem fs;
    fs.mkdir("/a/b/c");
    fs.mkdir("/a/b/c/j/f");
    fs.addContentToFile("/a/b/c/d", "hello");
    fs.mv("a/b/c/j/f", "");
}