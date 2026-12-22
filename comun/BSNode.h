#ifndef BSNODE_H
#define BSNODE_H

#include <ostream>

template <typename T> 
class BSNode {
    public:

        // Public Atributes
        T elem; // Node's element
        BSNode<T>* left; // Pointer to the left child
        BSNode<T>* right; // Pointer to the right child
    
        // Publoc Methods
        BSNode(T elem, BSNode<T>* left = nullptr, BSNode<T>* right = nullptr): elem(elem), left(left), right(right) {}
        
        friend std::ostream& operator<<(std::ostream &out, const BSNode<T> &node){
            out << "Node with element: " << node.elem; // Print the node's element
            return out; // Return the output stream
        }
};

#endif