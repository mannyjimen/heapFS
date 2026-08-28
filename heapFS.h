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

    //move item from itemPath to destinationPath, whether it is a file or directory.
    /* mv's behavior is a little more complicated than i anticipated
    the sourcePath will always point to either a file or directory path,
    it is the destination path that determines whether we are simply moving a file, or renaming it

    if destinationPath does not exist, we are renaming the sourcePath item as well as moving it to exactly match destinationPath.
    if destinationPath does exist
    -   if destinationPath is a directory, we move the item at sourcePath into destinationPath
    -   if destinationPath is a file, we rename and move the item at sourcePath to destinationPath.

    in both cases, i want a way to grab the parent directory of the sourcePath immediately (ex: /docs/hello.txt, i want to grab the raw pointer of `docs`)
    */
    void mv(const std::string& sourcePath, const std::string& destinationPath);

    void cp(const std::string& sourcePath, const std::string& destinationPath);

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
    
    /*
    returns raw pointer of parent directory of item in parsedPath, leaves parsedPath in a state where it 
    only contains either the last directory or file to parse.
    */
    Directory* getParentDirectory(std::stringstream& parsedPath) const;
    
    std::stringstream parsePath(std::string path) const;
    inline void removeForwardSlashes(std::string& path) const;
    void printDirInfo(Directory* dir) const;
};