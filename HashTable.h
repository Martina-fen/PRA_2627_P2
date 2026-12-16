#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <ostream>
#include <stdexcept>
#include "Dict.h"
#include "TableEntry.h"

#include "../../P1/PRA_2627_P1/ListLinked.h" 

//Diccionario con yabl Hash y encadenamiento
template <typename V>
class HashTable: public Dict<V> {

    private:
        int n;		//numero de pares guardados
	int max;	//numero de cubetas
	ListLinked<TableEntry<V>>* table;	//array de cubetas

	//Funcion Hash: suma de los codigos ASCII de la clave, modulo max
	int h(std::string key) {
		int suma = 0;
		for (int i = 0; i < (int)key.size(); i++) {
			suma += int(key.at(i));
		}
		return suma % max;
	}

    public:
	//Constructor, crea size cubetas vacias
	HashTable(int size) {
		table = new ListLinked<TableEntry<V>>[size];
		n = 0;
		max = size;
	}

	//Destructor, libera el array de cubetas
	~HashTable() {
		delete[] table;
	}

	//Numero de cuetas
	int capacity() {
		return max;
	}

	//Numrto de pares guardados
	int entries() override {
		return n;
	}

	//Inserta key -> value (si la clave existe lanza excepcion)
	void insert(std::string key, V value) override{
		int pos = h(key);	//crea la cubeta donde va
		//Se busca con una entrada q solo tiene la clave (compara claves)
		if (table[pos].search(TableEntry<V>(key)) != -1) {
			throw std::runtime_error("Key '" + key + "' already exists!");
		}
		table[pos].prepend(TableEntry<V>(key, value));  //Al principio de la cubeta
		n++;
	}

	//Devuelve el valor de key 
	V search(std::string key) override {
		int pos = h(key);
		int i = table[pos].search(TableEntry<V>(key)); //posicion dentro de la lista
		if ( i == -1) {
			throw std::runtime_error("Key '" + key + "' not found!");
		}
		return table[pos].get(i).value;
	}

	//Elimina key y devuelve su valor
	V remove(std::string key) override{
		int pos = h(key);
		int i = table[pos].search(TableEntry<V>(key));
		if ( i == -1) {
			throw std::runtime_error("Key '" + key + "' not found!");
		}
		n--;
		return table[pos].remove(i).value;
	}

	//dict[clave] hace lo mismo que seach
	V operator[](std::string key) {
		return search(key);
	}

	//Imprime por pantalla la tabla cubeta por cubeta 
	friend std::ostream& operator<<(std::ostream &out, const HashTable<V> &th) {
		out << "HashTable [entries: " << th.n << ", capacity: " << th.max << "]" << std::endl;
		out << "==============" << std::endl << std::endl;
		for (int i = 0; i < th.max; i++) {
			out << "== Cubeta " << i << " ==" << std::endl << std::endl;
			out << "List => [";
			if (th.table[i].size() > 0) {
				out <<std::endl;
				for( int j = 0; j < th.table[i].size(); j++) {
					out << "  " << th.table[i].get(j) << std::endl;
				}
			}
			out << "]" << std::endl << std::endl;
		}
		out << "==============" << std::endl;
		return out;
	}

};

#endif
