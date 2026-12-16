#ifndef BSTREE_H
#define BSTREE_H

#include <ostream>
#include <stdexcept>
#include "BSNode.h"

//Los metodos publicos son lanzadera, llaman al metodo privado empezado en root
template <typename T>
class BSTree {
	private:
		int nelem; 	//numero de elementos
		BSNode<T>* root; 	//nodo raiz

		//Busqueda recursiva:
		BSNode<T>* search(BSNode<T>* n, T e) const {
			if ( n == nullptr) {
				throw std::runtime_error("Element not found!");
			}else if (n->elem < e) {
				return search(n->right, e);	//es mayot, busca por la derecha
			} else if (n->elem > e) {
				return search(n->left, e); 	//es menor, busca a la izquierda
			} else {
				return n; 	//encontrado
			}
		}

		//Insercion recursiva
		//Devuelve el nodo que encabeza el subarbol ya modificado
		BSNode<T>* insert(BSNode<T>* n, T e) {
			if (n == nullptr) {
				return new BSNode<T>(e);	//busca un hueco libre para poner el nodo nuevo
			} else if (n->elem == e) {
				throw std::runtime_error("Duplicated element!");
			} else if (n->elem < e) {
				n->right = insert(n->right, e);
			} else {
				n->left = insert(n->left, e);
			}
			return n;
		}

		//Recorrido inorder
		void print_inorder(std::ostream &out, BSNode<T>* n) const {
			if (n != nullptr) {
				print_inorder(out, n->left);
				out << n->elem << " ";
				print_inorder(out, n->right);
			}
		}

		//Eliminacion recursiva
		BSNode<T>* remove(BSNode<T>* n, T e) {
			if (n == nullptr) {
				throw std::runtime_error("Element not found!");
			} else if (n->elem < e) {
				n->right = remove(n->right, e);
			} else if (n->elem > e) {
				n->left = remove(n->left, e);
			} else {
				if (n->left != nullptr && n->right != nullptr) {
					//2 hijos, se sustituye por el maximo del subarbol izquierdo
					n->elem = max(n->left);
					n->left = remove_max(n->left);
				} else {
					//0 o 1 hijo, el q ha ocupa su lugar
					BSNode<T>* borrar = n;
					n = (n->left != nullptr)? n->left : n->right;
					delete borrar;
				}
			}
			return n;
		}

		//Maximo del subarbol = el nodo q esta más a la derecha
		T max(BSNode<T>* n) const {
			if (n == nullptr) {
				throw std::runtime_error("Element not found!");
			} else if (n->right != nullptr) {
				return max(n->right);
			} else {
				return n->elem;
			}
		}

		//Elimina el maximo del subarbol (el de mas a la derecha)
		BSNode<T>* remove_max(BSNode<T>* n) {
			if (n->right == nullptr) {
				BSNode<T>* izq = n->left; 	//su hijo izquierdo ocupa su lugar
				delete n;	//libera el nodo
				return izq;
			} else {
				n->right = remove_max(n->right);
				return n;
			}
		}

		//Destruccion, borra todos los nodos (primero los hijos)
		void delete_cascade(BSNode<T>* n) {
			if (n != nullptr) {
				delete_cascade(n->left);
				delete_cascade(n->right);
				delete n;
			}
		}

	public:
		//Arbol vacío
		BSTree() {
			nelem = 0;
			root = nullptr;
		}

		//Destructor (libera todos los nodos)
		~BSTree() {
			delete_cascade(root);
		}

		//Numero de elementos
		int size() const {
			return nelem;
		}

		//Lanzadra de search, devuelve el elemento del nodo encontrado
		T search(T e) const {
			return search(root, e)->elem;
		}

		//Arbol[e] hace lo mismo que search(e)
		T operator[](T e) const {
			return search(e);
		}

		//Lanzadera de insert
		void insert(T e) {
			root = insert(root, e);
			nelem++;
		}

		//Lanzadera de remove
		void remove(T e) {
			root = remove(root, e);
			nelem--;
		}

		//Imprime los elementos de menor a mayor
		friend std::ostream& operator<<(std::ostream &out, const BSTree<T> &bst) {
			bst.print_inorder(out, bst.root);
			return out;
		}

};

#endif
