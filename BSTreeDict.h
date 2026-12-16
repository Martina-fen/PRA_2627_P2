#ifndef BSTREEDICT_H
#define BSTREEDICT_H

#include <ostream>
#include <stdexcept>
#include "Dict.h"
#include "BSTree.h"
#include "TableEntry.h"

//Cada nodo del arbol guarda un TableEntry clave->valor, esta clase solo "traduce" (hace d inermediario)
template <typename V>
class BSTreeDict : public Dict<V> {
	private:
		BSTree<TableEntry<V>>* tree; 	//el arbol que guarda las entradas

	public:
		//Crea un arbol vacio en memoria dinamica
		BSTreeDict() {
			tree = new BSTree<TableEntry<V>>();
		}

		//Libera el arbol (el destructor ya borra todos los nodos)
		~BSTreeDict() {
			delete tree;
		}

		//Inserta key->value 
		void insert(std::string key, V value) override {
			tree->insert(TableEntry<V>(key, value));
		}

		//Busca con una entrada que solo tiene la clave y deuelve su valor
		V search(std::string key) override {
			return tree->search(TableEntry<V>(key)).value;
		}

		//Elimina key y devuelve su valor
		V remove(std::string key) override {
			V valor = search(key); 		//primero guarda el valor
			tree->remove(TableEntry<V>(key));	//despues se borra del arbol
			return valor;
		}

		//Numero de entradas
		int entries() override {
			return tree->size();
		}

		//dict[clave] hace lo mismo que search
		V operator[](std::string key) {
			return search(key);
		}

		//Imprime usando el << del arbol (recorrido inorder)
		friend std::ostream& operator<<(std::ostream &out, const BSTreeDict<V> &bs) {
			out << *bs.tree;
			return out;
		}

};

#endif
