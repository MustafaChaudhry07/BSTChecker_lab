#ifndef BSTCHECKER_H
#define BSTCHECKER_H

#include <unordered_set>   // In order to keep track of visited nodes
#include "BSTNode.h"       // BSTNode definition

using namespace std;       

class BSTChecker {
public:

    // This helper function checks each node and its children.
    // It does a preorder traversal (current -> left -> right).
    // It finds the first node that breaks the BST rules.
    static BSTNode* CheckBSTValidityHelper(BSTNode* current, BSTNode* minAncestor, 
                            BSTNode* maxAncestor, unordered_set<BSTNode*>& visited)
    {

        // If current is null, there's nothing to check.
        if (current == nullptr)
            return nullptr;

        // If we already saw this node before, it means:
        // - A node is shared by two parents, or
        // - A cycle exists (a child points back to an ancestor)
        if (visited.find(current) != visited.end())
            return current;

        // Mark the node as visited
        visited.insert(current);

        // Check for key-related problems:
        // A node in the right subtree should be > minAncestor
        if (minAncestor != nullptr && current->key <= minAncestor->key)
            return current;

        // A node in the left subtree should be < maxAncestor
        if (maxAncestor != nullptr && current->key >= maxAncestor->key)
            return current;

        // Preorder means we check current first, then left, then right.
        // Check left subtree (upper bound is current)
        BSTNode* badNode = CheckBSTValidityHelper(current->left, minAncestor, current, visited);

        if (badNode != nullptr)
            return badNode;

        // Check right subtree (lower bound is current)
        badNode = CheckBSTValidityHelper(current->right, current, maxAncestor, visited);

        // either nullptr (valid) or first invalid node
        return badNode;  
    }

    // This is the main function called from main.cpp
    static BSTNode* CheckBSTValidity(BSTNode* rootNode) {

        // Empty tree is valid
        if (rootNode == nullptr)
            return nullptr;

        // Keeps track of nodes we've already visited
        unordered_set<BSTNode*> visited;

        // Start preorder traversal from the root
        // No bounds yet, so both min and max ancestors are nullptr
        return CheckBSTValidityHelper(rootNode, nullptr, nullptr, visited);
    }

};


#endif