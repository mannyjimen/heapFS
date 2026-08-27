# heapFS (in-memory file system)

A high-performance, in-memory file system written in C++.

This project started from completing LC 588 ([Design In-Memory File System](https://leetcode.com/problems/design-in-memory-file-system/)). After successfully implementing the initial solution, I felt like there was so much more that could be done to make this mock File System more elegant in its capabilities and performance. 
 
## Memory safety
- strict ownership (RAII)
- ownership vs observation (tree traversal observes, tree itself owns)

## Supported Operations
- mkdir(path)
- ls(path)
- addContentToFile(path, content)
- readContentFromFile(path)

## Compilation and Execution
Depending on how far I want to push this project, the C++ version needed to compile might change, but for now compiling with C++11 works fine.

```bash
g++ -std=c++11 heapFS.cpp -o heapfs
./heapfs
```
