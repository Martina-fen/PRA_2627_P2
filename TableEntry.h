#ifndef TABLEENTRY_H
#define TABLEENTRY_H

#include <string>
#include <ostream>

template <typename V>
class TableEntry {
	public:
		std::string key; 
		V value;

		//Entrada vacía: clave "" y sin valor
		TableEntry() : key(""), value() {}

		//Solo con clave (sin valor) -> Sirve para buscar por clave
		TableEntry(std::string key) : key(key), value() {}

		//Con clave y valor
		TableEntry(std::string key, V value) : key(key), value(value) {}

		//Iguales si tienen la misma clave (el valor no importa)
		friend bool operator==(const TableEntry<V> &te1, const TableEntry<V> &te2) {
			return te1.key == te2.key;
		}

		//Distintas si tienen distinta clave
		friend bool operator!=(const TableEntry<V> &te1, const TableEntry<V> &te2) {
				return !(te1==te2);
		}

		//Menor si su clave es menor(orden alfabetico)
		friend bool operator<(const TableEntry<V> &te1, const TableEntry<V> &te2) {
			return te1.key < te2.key;
		}

		//Mayor si su clave es mayor
		friend bool operator>(const TableEntry<V> &te1, const TableEntry<V> &te2) {
			return te1.key > te2.key;
		}

		//Formato 'clave => valor
		friend std::ostream& operator<<(std::ostream &out, const TableEntry<V> &te) {
			out << "('" << te.key << "' => " << te.value << ")";
			return out;
		}

}; 

#endif
