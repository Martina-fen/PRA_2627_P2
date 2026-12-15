#ifndef DICT_H
#define DICT_H
#include <string>

//Interfaz de un diccionario: pares de claves -> valor
//La clave siempre es string; el valor es de tipo generico v

template<typename V>
class Dict{
	public:
		//Insertar key -> value
		virtual void insert(std::string key, V value) = 0;

		//Devuelve el valor de key
		virtual V search(std::string key) = 0;

		//Elimina key y devuelve su valor 
		virtual V remove(std::string key) = 0;

		//Numero de pares que hay en el diccionario
		virtual int entries() = 0;

};

#endif

