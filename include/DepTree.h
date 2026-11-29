/*
 * DepTree.h
 * use: node struct and tree for department
 * Author: Payton Dencklau
 */
#ifndef DEPTREE_H
#define DEPTREE_H

#include <fstream>
#include <vector>
#include <iostream>
#include <string>
#include <queue>
using namespace std;

//DNode Struct for Implementation in Tree Class
struct DNode {
    
    string name;
    vector<DNode*> children;
    //Parent initialized to nullptr
    DNode* parent = nullptr;
};

class Tree {
    private:
        DNode* root;
        int numDep;

        //For recursion during findDep
        DNode* findHelper(DNode* cur, const string& n) const;
        //For PrintTree Indention
        void printHelper(const DNode* cur, int depth) const;
        //For PrintPreorder Sequence
        void preorderHelper(const DNode* cur, bool& first) const;
        //For PrintPostorder Sequence
        void postorderHelper(const DNode* cur, bool& first) const;
        //For PrintLevelOrder Sequence
        void levelorderHelper(...) const;
        //Destructor for DNode*
        void desHelper(DNode* cur);

    public:
        //Constructor to initizalize root and numDep
        Tree();
        //Destructor
        ~Tree();
        //Loading from departments.txt
        bool loadFromFile(const string& path, int& accepted, int& rejected);
        //Add Department with name n and parent p
        bool addDep(const string& n, const string& p, string& reason);
        //Find Department with name n
        DNode* findDep(const string& n) const;
        //Check if Name already exists with name n
        bool nameExists(const string& n) const;
        //Check if tree is empty
        bool isEmpty() const;
        //Prints Tree (Regular)
        void PrintTree() const;
        //Prints Preorder version of tree
        void PrintPreorder() const;
        //Prints Postorder version of tree
        void PrintPostorder() const;
        //Prints Level-Order version of tree
        void PrintLevelOrder() const;
        //Search and Display Method for tree
        bool searchDep(const string& n) const;

};

#endif