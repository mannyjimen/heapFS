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

void moveDirectory(Directory* sourceDir, std::string& sourceDirName, Directory* destDir, std::string& newDirName) {
    destDir->directories[newDirName] = std::move(sourceDir->directories.at(sourceDirName));
    sourceDir->directories.erase(sourceDirName);
    sourceDir->dirAndFileNames.erase(sourceDirName);
    destDir->dirAndFileNames.insert(newDirName);
}

void moveFile(Directory* sourceDir, std::string& sourceFileName, Directory* destDir, std::string& newFileName) {
    destDir->files[newFileName] = std::move(sourceDir->files.at(sourceFileName));
    sourceDir->files.erase(sourceFileName);
    sourceDir->dirAndFileNames.erase(sourceFileName);
    destDir->dirAndFileNames.insert(newFileName);
}

void moveItem(Directory* sourceDir, std::string& sourceItemName, Directory* destDir, std::string& newItemName) {
    if (sourceDir->directories.count(sourceItemName)) {
        moveDirectory(sourceDir, sourceItemName, destDir, newItemName);
    } else {
        moveFile(sourceDir, sourceItemName, destDir, newItemName);
    }
}

void FileSystem::mv(const std::string& sourcePath, const std::string& destinationPath) {
    std::stringstream parsedPath = parsePath(sourcePath);

    Directory* sourceParentDir = getParentDirectory(parsedPath);
    if (sourceParentDir == nullptr) {
        std::cout << "Invalid source path: " << sourcePath << "\n";
        return;
    }

    std::string sourceItemName;
    parsedPath >> sourceItemName;

    // we have our parentDir, we have access to the unique_ptr of the object we want to move. 
    // now, lets check the status of our item at the destinationPath
    parsedPath = parsePath(destinationPath);
    Directory* destParentDir = getParentDirectory(parsedPath);
    
    if (destParentDir == nullptr) {
        std::cout << "Invalid destination path: " << destinationPath << "\n";
        return;
    }

    //now we can find out what our destinationPath is
    //parsedPath has our LAST dir or file name

    std::string destItemName;
    parsedPath >> destItemName;

    //we are moving source item to destination DIRECTORY
    if (destParentDir->directories.count(destItemName)) {
        Directory* destDir = destParentDir->directories.at(destItemName).get();
        moveItem(sourceParentDir, sourceItemName, destDir, sourceItemName);
    } 
    // we are overwriting existing file/dir OR creating new file/dir
    else {
        moveItem(sourceParentDir, sourceItemName, destParentDir, destItemName);
    }
}

void FileSystem::addContentToFile(const std::string& filePath, const std::string& content) {
    std::stringstream parsedPath = parsePath(filePath);

    Directory* dir = getLastDirectory(parsedPath);
    if (dir == nullptr) {
        std::cout << "Invalid file write path: " << filePath << "\n";
        return;
    }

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

            //checking that the current name is the last name in the path
            std::string fileName = nextDir;
            if (parsedPath >> nextDir) {
                return nullptr;
            }

            parsedPath = std::stringstream(fileName);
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
    fs.mkdir("docs/resumes");
    fs.mkdir("docs/pictures");
    fs.addContentToFile("docs/resumes/hello1.pdf", "my name is fred");
    fs.addContentToFile("docs/pictures/pic.jpeg", "picture of chicken");

    printVec(fs.ls("docs/resumes"));
    printVec(fs.ls("docs/pictures"));

    fs.mv("docs/resumes/hello1.pdf", "docs/pictures/new_file.pdf");

    printVec(fs.ls("docs/resumes"));
    printVec(fs.ls("docs/pictures"));
}