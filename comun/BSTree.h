#ifndef BSTREE_H
#define BSTREE_H

#include <ostream>
#include <stdexcept>
#include "BSNode.h"

template <typename T> 
class BSTree {
    private:
        /// Private Attributes
        int nelem; // Number of elements in the tree
        BSNode<T>* root; // Pointer to the root node of the tree

        // Private Methods

        // Serach Method
        BSNode<T>* search(BSNode<T>* n, T e) const{                             // Search for an element in the tree
            if (n == nullptr) { // If the node is null, the element is not found
                throw std::runtime_error("Element not found!"); // Throw an exception
            } else if (e == n->elem) { // If the element is found
                return n; // Return the node
            } else if (e < n->elem) { // If the element is less than the current node's element
                return search(n->left, e); // Search in the left subtree
            } else { // If the element is greater than the current node's element
                return search(n->right, e); // Search in the right subtree
            }


        } 


        // Element Insertion
        BSNode<T>* insert(BSNode<T>* n, T e){               // Insert an element in the tree
            if (n == nullptr) {
                return new BSNode<T>(e); // Create a new node with the element
            } else if (e == n->elem) {
                throw std::runtime_error("Element already exists"); // Throw an exception if the element already exists
            } else if (e < n->elem) {
                n->left = insert(n->left, e); // Insert in the left subtree
            } else {
                n->right = insert(n->right, e); // Insert in the right subtree
            }
            return n; // Return the updated node

        } 


        // Print the tree in order
        void print_inorder(BSNode<T>* n, std::ostream &out) const{              // Print the tree in order
            if (n!= nullptr){
                print_inorder(n->left, out); // Print the left subtree
                out << n->elem << " "; // Print the current node's element
                print_inorder(n->right, out); // Print the right subtree
            }

        } 

        // Element Removal
        BSNode<T>* remove(BSNode<T>* n, T e){ // Remove an element from the tree              
            if (n==nullptr){
                throw std::runtime_error("Element not found!"); // Throw an exception if the element is not found
            } else if (e > n-> elem) {
                n->right = remove(n->right, e); // Remove from the right subtree
            } else if (e < n-> elem) {
                n->left = remove(n->left, e); // Remove from the left subtree
            } else { // If the element is found
                if (n->left != nullptr && n->right != nullptr) {
                    n->elem = max(n->left); // Replace the current node's element with the maximum element from the left subtree
                    n->left = remove_max(n->left); // Remove the maximum element from the left subtree
                } else { // If the node has only one child or no children
                    BSNode<T>* aux = n; // Store the current node in a temporary variable
                    n = (n->left != nullptr) ? n->left : n->right; // Replace the current node with its child (if any)
                    delete aux; // Delete the current node
                }             

            }
            return n; // Return the updated node

        } 

        T max(BSNode<T>* n) const{                      // Find the maximum element in the tree
            if (n == nullptr) {
                throw std::runtime_error("Tree is empty"); // Throw an exception if the tree is empty
            } else if (n->right != nullptr) {
                return max(n->right); // Find the maximum element in the right subtree
            } else {
                return n->elem; // Return the current node's element if it is the maximum
            }
        } 

        BSNode<T>* remove_max(BSNode<T>* n){                        // Remove the maximum element from the tree
            if (n->right == nullptr){
                BSNode<T>* left_child = n->left;
                delete n;
                return left_child;
            } else {
                n->right = remove_max(n->right); // Remove the maximum element from the right subtree
                return n; // Return the updated node
            }

        }
               
        

        void delete_cascade(BSNode<T>* n){
            if (n != nullptr) {
                delete_cascade(n->left); // Delete the left subtree
                delete_cascade(n->right); // Delete the right subtree
                delete n; // Delete the current node
            }
        }



    public:
        // Public Methods

        // Creation and Size
        BSTree() : nelem(0), root(nullptr) {} // Constructor (mismo orden que la declaracion de los atributos)

        int size() const {              // Return the number of elements in the tree   
            return nelem; // Return the number of elements in the tree

        } 

        // Element Search

        T search(T e) const{
            BSNode<T>* node = search(root, e); // Search for the element in the tree
            return node -> elem; // Return the element if found, otherwise throw an exception

        } // Search for an element in the tree

        T operator[](T e) const{                    // Return the element at the given index

            return search(e); 
        } 


        // Element Insertion
        void insert(T e){                             // Insert an element in the tree
            root = insert(root, e); // Insert the element in the tree
            nelem++; // Increment the number of elements in the tree
        }
        
        

        // Print the tree in order
        friend std::ostream& operator<<(std::ostream &out, const BSTree<T> &bst){
            bst.print_inorder(bst.root, out); // Print the tree in order
            return out; // Return the output stream
        }

        // Element Removal
        void remove(T e){           // Remove an element from the tree
            root = remove(root, e); // Remove the element from the tree
            nelem--; // Decrement the number of elements in the tree
        } 

        // Destructor
        ~BSTree(){
            delete_cascade(root); // Destroy the tree
        }

    
};

#endif