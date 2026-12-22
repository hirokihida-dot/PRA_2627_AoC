#ifndef BSTREEDICT_H
#define BSTREEDICT_H

#include <ostream>
#include <stdexcept>
#include "Dict.h"
#include "BSTree.h"
#include "TableEntry.h"

template <typename V>
class BSTreeDict: public Dict<V> {

    private:
        BSTree<TableEntry<V>>* tree;
        

    public:

    // Public Methods
        BSTreeDict() : tree(new BSTree<TableEntry<V>>()) {};

        ~BSTreeDict() {delete tree;} // Destructor;

        V operator[](std::string key) {
            TableEntry<V> entry(key);
            return tree->search(entry).value; // Search for the entry in the tree and return its value
        }

        friend std::ostream& operator<<(std::ostream &out, const BSTreeDict<V> &bs) {
            out << *bs.tree; // Print the tree
            return out; // Return the output stream
        }
    // Public Heritage methods

    void insert(std::string key, V value) override {
        TableEntry<V> entry(key, value);
        tree->insert(entry); // Insert the entry in the tree
        
    }

    V search(std::string key) override {
        TableEntry<V> entry(key);
        return tree->search(entry).value; // Search for the entry in the tree and return its value
    }

    V remove(std::string key) override {
        TableEntry<V> entry(key);
        V value = tree->search(entry).value; // Search for the entry in the tree and get its value
        tree->remove(entry); // Remove the entry from the tree
        return value; // Return the value of the removed entry        
    }

    int entries () override {
            return tree->size(); // Return the number of entries in the tree
        }



        
};

#endif