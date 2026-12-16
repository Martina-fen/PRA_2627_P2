#ifndef BSNODE_H
#define BSNODE_H

#include <ostream>

//Nodo de un arbol binario de busqueda, un elemento y 2 flechas (los hijos)
template <typename T>
class BSNode {
	public:
		T elem; 	//Elemento guardado
		BSNode<T>* left; 	//hijo izquierdo (elementos menores)
		BSNode<T>* right; 	//hijo derecho (elemntos mayores)
		
		//Constructor
		BSNode(T elem, BSNode<T>* left = nullptr, BSNode<T>* right = nullptr) {
			this->elem = elem;
			this->left = left;
			this->right = right;
		}

		//Imprime solo el elemento
		friend std::ostream& operator<<(std::ostream &out, const BSNode<T> &bsn) {
			out << bsn.elem;
			return out;
		}
};

#endif

