#ifndef TABLEENTRY_H
#define TABLEENTRY_H

#include <string>
#include <ostream>

template <typename V> 
class TableEntry {
    public:
        std::string key; // The key associated with the entry
        V value; // The value associated with the entry

        TableEntry(std::string key, V value) : key(key), value(value) {};
        TableEntry(std::string key) : key(key), value(V()) {};
        TableEntry() : key(""), value(V()) {};
        friend bool operator==(const TableEntry<V>& te1 , const TableEntry<V>& te2) {
            return te1.key == te2.key; // Compare only the keys for equality
        }
        friend bool operator!=(const TableEntry<V>& te1 , const TableEntry<V>& te2) {
            return !(te1.key == te2.key); // Compare only the keys for inequality
        }
        friend std::ostream& operator<<(std::ostream&out, const TableEntry<V>& te) {
            out << "Key: " << te.key << ", Value: " << te.value; // Print the key and value of the entry
            return out;
        }
        // operator overcharge for comparison of TableEntry objects based on their keys

        friend bool operator<(const TableEntry<V> &te1, const TableEntry<V> &te2){
            if(te1.key < te2.key){
                return true;
            } else {
                return false;
            }
        }
    
        friend bool operator>(const TableEntry<V> &te1, const TableEntry<V> &te2){
            if(te1.key > te2.key){
                return true;
            } else {
                return false;
            }
        }
};

#endif