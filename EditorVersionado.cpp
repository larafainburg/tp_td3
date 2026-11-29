#include "EditorVersionado.h"

#include <fstream>
#include <sstream>
#include <string>
#include <iostream>
#include <cassert>

using namespace std;

//para las complejidades tomamos P es la cantidad de palabras del texto actual, PMAX la de la versión más larga y V la cantidad de versiones
//copiar o comparar un string lo contamos como O(1)
//borrar un elemento de un map o un set lo contamos como O(log V)

EditorVersionado::EditorVersionado() {
	_version_actual = 0;
	_versiones = {{0,true,"",""}};
	_palabras={};
}
//complejidad O(1)

int EditorVersionado::longitud() const {
	return _palabras.size();
}
//complejidad O(1)

EditorVersionado EditorVersionado::crear_con_texto(const string &texto) {
	EditorVersionado res;

  stringstream ts(texto);
	string palabra;
  while (ts >> palabra) res.insertar_palabra(palabra, res.longitud());

  return res;
}
//complejidad O(n) (con n siendo la cantidad de palabras del texto)
//versiones es O(1) amortizado

const string& EditorVersionado::palabra_en(int pos) const {
	return _palabras[pos];
}
//complejid O(1)

void EditorVersionado::olvidar_version(const string &nombre) {
	map<string, id_version>::iterator it = _version_de_nombre.find(nombre);
	if (it == _version_de_nombre.end()) return;

	id_version id = it->second;

	_version_de_nombre.erase(it);
	_nombres.erase(nombre);
	_texto_de_version.erase(id);

	if (id < cantidad_versiones()) {
		_versiones[id].nombre = "";
	}
}
//complejidad O(log V)

void EditorVersionado::insertar_palabra(const string& palabra, int pos) {
	_palabras.push_back("");
	for (int i = _palabras.size() - 1; i > pos; i--) {
		_palabras[i] = _palabras[i-1];
	}
	_palabras[pos] = palabra;

	for (int j = _versiones.size() - 1; j > _version_actual; j--) {
		if (!_versiones.back().nombre.empty()) olvidar_version(_versiones.back().nombre);
		_versiones.pop_back();
	}

	version nueva_version = {pos, true, palabra, ""};
	_versiones.push_back(nueva_version);

	_version_actual = _versiones.size() - 1;
}
//complejidad O(P + V log V)
// el for que corre las palabras es O(P).
// el for que descarta versiones hace a lo sumo V vueltas, y cada una puede llamar a
//  olvidar_version, que es O(log V). Entonces es O(V log V).
// el push_back de la versión nueva es O(V) en el peor caso por la realocación del vector.

void EditorVersionado::borrar_palabra(int pos) {
	string palabra_borrada = _palabras[pos];
<<<<<<< HEAD
	for (int i = pos; i < (int)_palabras.size() - 1; i++) {
=======
	for (int i = pos; i < _palabras.size() - 1; i++) {
>>>>>>> 94645f3bb41bcd6e851c367688b556c850a6a756
		_palabras[i] = _palabras[i+1];
	}
	_palabras.pop_back();

	for (int j = _versiones.size() - 1; j > _version_actual; j--) {
		if (!_versiones.back().nombre.empty()) olvidar_version(_versiones.back().nombre);
		_versiones.pop_back();
	}

	version nueva_version = {pos, false, palabra_borrada, ""};
	_versiones.push_back(nueva_version);
	_version_actual = _versiones.size() - 1;
}
//complejidad O(P + V log V)

int EditorVersionado::cantidad_versiones() const {
	return _versiones.size();
}
//complejidad O(1)

int EditorVersionado::version_actual() const {
	return _version_actual;
}
//complejidad O(1)

const set<string> & EditorVersionado::versiones_con_nombre() const {
	return _nombres; //devolvemos el set que creamos en el private
}
//complejidad O(1)

const string & EditorVersionado::nombre_version_actual() const {
	return _versiones[_version_actual].nombre;
}
//cmplejidad O(1)

int EditorVersionado::deshacer() {
	// si estamos en la versión 0 no hay nada que deshacer
	if (_version_actual == 0) return _versiones[0].pos;

	version v = _versiones[_version_actual];

	if (v.es_insercion) {
		_palabras.erase(_palabras.begin() + v.pos);
	} else {
		_palabras.insert(_palabras.begin() + v.pos, v.palabra);
	}

	_version_actual--;
	return v.pos;
}
//complejidad O(P)

int EditorVersionado::rehacer() {
	// si estamos en la última versión no hay nada que rehacer
	if (_version_actual == cantidad_versiones() - 1) return _versiones[_version_actual].pos;

	version v = _versiones[_version_actual + 1];

	if (v.es_insercion) {
		_palabras.insert(_palabras.begin() + v.pos, v.palabra);
	} else {
		_palabras.erase(_palabras.begin() + v.pos);
	}

	_version_actual++;
	return v.pos;
}
//complejidad O(P)

int EditorVersionado::ir_a_version(int ver) {
<<<<<<< HEAD
	if (!_versiones[ver].nombre.empty()) {
		_palabras = _texto_de_version[ver];

		int pos_resultado;
		if (ver < _version_actual) {
			pos_resultado = _versiones[ver + 1].pos;
		} else {
			pos_resultado = _versiones[ver].pos;
		}

		_version_actual = ver;
		return pos_resultado;
	} else {
		int pos_resultado = _versiones[ver].pos;
		while (_version_actual > ver) {
			pos_resultado = deshacer();
		}
		while (_version_actual < ver) {
			pos_resultado = rehacer();
		}
		return pos_resultado;
=======
	int pos_resultado;
	if (ver < _version_actual) {
		pos_resultado = _versiones[ver + 1].pos;
	} else {
		pos_resultado = _versiones[ver].pos;
>>>>>>> 94645f3bb41bcd6e851c367688b556c850a6a756
	}

	if (!_versiones[ver].nombre.empty()) {
		_palabras = _texto_de_version[ver];
		_version_actual = ver;
	} else {
		while (_version_actual > ver) deshacer();
		while (_version_actual < ver) rehacer();
	}

	return pos_resultado;
}
// Complejidad:
// Versión con nombre: O(log V + P_MAX). Buscar rn el map es O(log V) y copiarla es O(P_MAX).
// Versión sin nombre: O(P_MAX * V). Hace a lo sumo V llamadas a deshacer / rehacer, cada una O(P) <= O(P_MAX).


int EditorVersionado::ir_a_version_con_nombre(const string & nombre) {
	return ir_a_version(_version_de_nombre[nombre]);
}
//complejidad O(log V + P_MAX)
// Buscar el nombre en el map es O(log V). Después la versión tiene nombre, así que
// ir_a_version es O(log V + P_MAX).

void EditorVersionado::nombrar_version_actual(const string& nombre) {
	string nombre_anterior = _versiones[_version_actual].nombre;

	if (nombre_anterior.empty()) {
		_texto_de_version[_version_actual] = _palabras;
	} else {
		_nombres.erase(nombre_anterior);
		_version_de_nombre.erase(nombre_anterior);
	}

	_versiones[_version_actual].nombre = nombre;
	_nombres.insert(nombre);
	_version_de_nombre[nombre] = _version_actual;
}
// Complejidad:
// Sin nombre previo: O(log V + P). Hay que copiar el texto actual para la foto (O(P)) y
//   hacer los insert en el set y en los maps (O(log V)).
// Con nombre previo: O(log V). Solo hay erase e insert en el set y en el map.

int EditorVersionado::cargar_archivo(const string &archivo,
                                     const string &archivo_versiones) {
	*this = EditorVersionado();

	ifstream ver(archivo_versiones);
	if (!ver) {
		// si no existe el .ver cargamos solo el texto
		ifstream txt(archivo);
		string palabra;
		while (txt >> palabra) insertar_palabra(palabra, longitud());
		return _versiones[_version_actual].pos;
	}

	string linea, nombre;

	getline(ver, linea);
	stringstream cero(linea);
	if (cero >> nombre) nombrar_version_actual(nombre);

	while (getline(ver, linea)) {
		stringstream ss(linea);
		int pos, es_insercion;
		string palabra;
		ss >> pos >> es_insercion >> palabra;

		if (es_insercion == 1) insertar_palabra(palabra, pos);
		else borrar_palabra(pos);

		if (ss >> nombre) nombrar_version_actual(nombre);
	}

	return _versiones[_version_actual].pos;
}
//complejidad O(V * (P_MAX + log V))


void EditorVersionado::guardar_archivo(const string &archivo,
                                       const string &archivo_versiones) const {
	// el texto que se guarda es el de la última versión
	vector<string> texto = _palabras;
	for (int i = _version_actual + 1; i < cantidad_versiones(); i++) {
		const version &v = _versiones[i];
		if (v.es_insercion) texto.insert(texto.begin() + v.pos, v.palabra);
		else texto.erase(texto.begin() + v.pos);
	}

	ofstream txt(archivo);
	for (const string &palabra : texto) txt << palabra << " ";

	ofstream ver(archivo_versiones);
	ver << _versiones[0].nombre << "\n";
	for (int i = 1; i < cantidad_versiones(); i++) {
		const version &v = _versiones[i];
		ver << v.pos << " " << (v.es_insercion ? 1 : 0) << " " << v.palabra;
		if (!v.nombre.empty()) ver << " " << v.nombre;
		ver << "\n";
	}
<<<<<<< HEAD
}
//complejidad O(V * P_MAX)
=======
}
>>>>>>> 94645f3bb41bcd6e851c367688b556c850a6a756
