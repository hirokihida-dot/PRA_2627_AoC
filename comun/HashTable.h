#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <ostream>
#include <stdexcept>
#include "Dict.h"
#include "TableEntry.h"

#include "ListLinked.h"  

template <typename V>
class HashTable: public Dict<V> {

    private:

        int n; // Number of entries in the hash table
        int max; // Maximum number of entries in the hash table
        ListLinked<TableEntry<V>>* table; // Array of linked lists for separate chaining

        // Hash polinomico (base 31): a diferencia de sumar los ASCII, distingue
        // anagramas ("198" vs "891") y reparte mejor las claves en los cubos
        int h(const std::string &key) const {
            unsigned long long hash = 0;
            for (char c : key) {
                hash = hash * 31 + static_cast<unsigned char>(c);
            }
            return static_cast<int>(hash % static_cast<unsigned long long>(max));
        }


    public:
        // Metodos propios de la clase HashTable
        HashTable(int size): n(0), max(size){
            table = new ListLinked<TableEntry<V>>[max]; // Create an array of linked lists for separate chaining
        }

        ~HashTable() {
            delete[] table; // Delete the array of linked lists
        }

        // La tabla gestiona memoria dinamica con new[]: prohibimos la copia
        // para evitar un doble delete[] (regla de tres)
        HashTable(const HashTable&) = delete;
        HashTable& operator=(const HashTable&) = delete;

        // Indica si la clave esta en la tabla, sin lanzar excepciones
        bool contains(const std::string &key) {
            return table[h(key)].search(TableEntry<V>(key)) != -1;
        }

        // Devuelve una referencia al valor guardado, para poder modificarlo
        // directamente en la tabla (search devuelve una copia)
        V& at(const std::string &key) {
            for (TableEntry<V>& entry : table[h(key)]) {
                if (entry.key == key) {
                    return entry.value;
                }
            }
            throw std::runtime_error("Key not found in the hash table");
        }

        const V& at(const std::string &key) const {
            const ListLinked<TableEntry<V>>& bucket = table[h(key)];
            for (const TableEntry<V>& entry : bucket) {
                if (entry.key == key) {
                    return entry.value;
                }
            }
            throw std::runtime_error("Key not found in the hash table");
        }

        int capacity(){
            return max; // Return the maximum number of entries in the hash table
        }

        V operator[](std::string key){
            return search(key); // Return the value associated with the key
        }

        friend std::ostream& operator<<(std::ostream &out, const HashTable<V> &ht){
            out << "HashTable with " << ht.n << " entries and capacity " << ht.max << std::endl;
            for (int i = 0; i < ht.max; i++) {
                out << "Bucket " << i << ": " << ht.table[i] << std::endl; // Print each bucket of the hash table
            }
            return out; // Return the output stream
        }
        
        // metodos virtuales heredados de Dict.h

        void insert(std::string key, V value) override {
            int index = h(key);
            if (table[index].search(TableEntry<V>(key)) != -1) {
                throw std::runtime_error("Key already exists in the hash table");
            }
            table[index].append(TableEntry<V>(key, value));
            n++;
        }

        V search(std::string key) override {
            int index = h(key);
            int pos = table[index].search(TableEntry<V>(key));
            if (pos == -1) {
                throw std::runtime_error("Key not found in the hash table");
            }
            return table[index].get(pos).value;
        }

        V remove(std::string key) override {
            int index = h(key);
            int pos = table[index].search(TableEntry<V>(key));
            if (pos == -1) {
                throw std::runtime_error("Key not found in the hash table");
            }
            V value = table[index].remove(pos).value;
            n--;
            return value;
        }

        int entries() override{
            return n; // Return the number of entries in the hash table

        }  
        
};

#endif