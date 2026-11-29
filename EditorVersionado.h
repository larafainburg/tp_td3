#pragma once

#include <map>
#include <set>
#include <string>
#include <vector>

<<<<<<< HEAD
=======
// Incluya aquí los headers que necesite


>>>>>>> 94645f3bb41bcd6e851c367688b556c850a6a756
using std::map;
using std::set;
using std::string;
using std::vector;

typedef int id_version;

class EditorVersionado {
public:
  // Constructores
  EditorVersionado();
  // Método estático auxiliar para construir editores de forma conveniente
  static EditorVersionado crear_con_texto(const string &texto);

  // Lee un texto de "archivo", y, si existe, sus versiones de "archivo.ver"
  // Ver enunciado del TP para obtener el formato esperado del archivo .ver
  // - Reemplaza el documento actual por el documento leído del archivo
  // - Devuelve ultima posicion modificada
  int cargar_archivo(const string &archivo, const string &archivo_comentarios);
  // Almacena el texto en "archivo", y sus datos de versiones en "archivo.ver"
  // Ver enunciado del TP para obtener el formato esperado del archivo .ver
  void guardar_archivo(const string &archivo,
                       const string &archivo_comentarios) const;

  // Observadores

  // longitud del texto, medida en palabras
  int longitud() const;
  // i-ésima palabra de texto
  const string &palabra_en(int pos) const;

  // Cuántas versiones tiene el historial de cambiso del documento actual
  int cantidad_versiones() const;
  // Número de versión actual, entre 0 y cantidad_versiones()-1
  id_version version_actual() const;
  // Conjunto de versiones con nombre existentes (de toda la historia del
  // documento)
  const set<string> &versiones_con_nombre() const;
  // Conjunto de nombres de la versión actual
  const string &nombre_version_actual() const;

  // Modificadores

  // Edición del texto.
  // Cada edición genera una versión nueva.
  // Si la versión previa a la inserción/eeliminación no era la última,
  // todas las versiones posteriores al ccambio se descartan y ésta pasa a ser
  // la última versión

  // Agrega una palabra en la posición pos del texto
  void insertar_palabra(const string &palabra, int pos);
  // Quita la palabra de la posición pos del texto
  void borrar_palabra(int pos);

  /// Cambio de versiones
  // Ninguna de estas operaciones altera qué versiones existen en el documento
  // Sólo alteran:
  // - En qué versión está el documento (su texto)

  // Deshace el último cambio (retrocede una versión)
  // Devuelve posicion del texto modificada en esa versión
  int deshacer();
  // Rehace el último cambio (avanza una versión)
  // Devuelve posicion del texto modificada en esa versión
  int rehacer();
  // Ir a una versión anterior o posterior por número de versión (0 a
  // cantidad_versiones()-1). Devuelve la posicion modificada en esa versión
  int ir_a_version(id_version num_version);

  /// Manejo de nombres de versión
  // Estas operaciones no alteran qué versiones existen en el documento. Altera:
  // - Qué nombres tienen las versiones que existen
  // - Cual es la versión actual

  // Le pone o cambia el nombre a la versión actual.
  // El nombre no puede ser vacío y no puede estar en existencia
  void nombrar_version_actual(const string &nombre);
  // Saltar a una versión por nombre
  // Devuelve la posicion del texto modificada en esa version
  int ir_a_version_con_nombre(const string &nombre);
  // Olvida alguno de los nombres que se asignaron a versiones (no
  // necesariamente de la versión actual)
  void olvidar_version(const string &nombre);

private:
  struct version {
    // Posición de la inserción/borrado entre 0 y longitud() del texto previo al cambio
    // La posición -1 representa a una edición vacía, que es la de la versión 0 (unicamente)
    int pos;
    // si fue inserción o borrado
    bool es_insercion;
    // Palabra insertada/borrada en ubicación "pos"
    string palabra;
    // Nombre de la versión (si no es el string vacío)
    string nombre;
  };

  // Palabras del texto. Cada palabra no tiene espaciose 
  vector<string> _palabras;
  // Secuencia de versiones del texto.
  vector<version> _versiones;
  // 0 <= _version_actual < |_versiones|
  int _version_actual;

  // Conjunto de nombres de versión existentes (para devolver por referencia
  // desde versiones_con_nombre())
  set<string> _nombres;
  // nombre -> número de versión al que corresponde (para encontrar la
  // versión de un nombre en O(log V))
  map<string, id_version> _version_de_nombre;
  // número de versión -> foto completa del texto en esa versión
  // (solo para versiones con nombre; evita reconstruir el texto pasando
  // por todas las versiones intermedias)
  map<id_version, vector<string>> _texto_de_version;
};

// Chequeo de _versiones
// Notación: claves(m) es el conjunto de claves definidas en el map m.
//           Beta(c) vale 1 si c es verdadera y 0 si no.
//
// longitud_texto(v: vector<version>, pos: int) ===
//   Sum(i=1...pos) {if v[i].es_insercion = true then 1 else -1 fi}
//
// es_secuencia_de_versiones_correcta(v: vector<version>) ===
//   |v| > 0 ∧ v[0].pos = 0 ∧ v[0].es_insercion = true ∧ v[0].palabra = ""
//   ∧ (∀ i,j: int) 1 <= i,j < |v| ⇒
//       ( |v[i].palabra| > 0
//         ∧ 0 <= v[i].pos <= longitud_texto(v,i-1) - Beta(v[i].es_insercion = false)
//         ∧ (v[i].nombre = v[j].nombre ⇒ (i = j ∨ v[i].nombre = "")) )

/// Predicado auxiliar dado, no se necesita escribir:
// es_resultado_de_versiones(texto: vector<string>, versiones: vector<version>, version: int)
// Este predicado será VERDADERO si y solo si el texto de la variable `texto`
// es el resultado de aplicar la secuencia de operaciones desde versiones[1]
// hasta versiones[version] inclusive, asumiendo que la secuencia de versiones dada es correcta
// Si version==0, text debe ser "" (el texto vacío)

/// REP de la estructura de representación en castellano
// 1. _versiones:
//    - No es vacío.
//    - La versión 0 es una inserción en la posición 0 con palabra vacía. Su nombre puede ser cualquiera.
//    - Toda versión i >= 1 tiene una palabra no vacía.
//    - En una inserción, pos está entre 0 y la longitud del texto de la versión anterior.
//      En un borrado, pos está entre 0 y esa longitud menos 1.
//    - En un borrado, la palabra guardada es la que estaba en esa posición del texto anterior.
//    - Dos versiones distintas no tienen el mismo nombre, salvo que sea vacío.
// 2. _version_actual es un número de versión válido: entre 0 y |_versiones| - 1.
// 3. _palabras es el resultado de aplicar al texto vacío las versiones 1 a _version_actual.
//    Ninguna palabra es vacía ni tiene espacios.
// 4. _nombres contiene exactamente los nombres no vacíos de las versiones, ni más ni menos.
// 5. _version_de_nombre tiene exactamente las mismas claves que _nombres.
//    Cada nombre apunta a un número de versión válido, y esa versión tiene justo ese nombre.
// 6. _texto_de_version tiene una entrada por cada versión con nombre, y ninguna más.
//    Cada entrada es el texto de su versión.

/// REP en lógica formal
// Rep(e: EditorVersionado) ===
// 1. versiones ok
//    es_secuencia_de_versiones_correcta(e._versiones)
//    ∧ (∀ i: int) (1 <= i < |e._versiones| ∧ e._versiones[i].es_insercion = false) ⇒
//        (∀ t: vector<string>) es_resultado_de_versiones(t, e._versiones, i-1) ⇒
//          t[e._versiones[i].pos] = e._versiones[i].palabra
// 2. version actual ok
//    ∧ 0 <= e._version_actual < |e._versiones|
// 3. palabras ok
//    ∧ es_resultado_de_versiones(e._palabras, e._versiones, e._version_actual)
//    ∧ (∀ i: int) 0 <= i < |e._palabras| ⇒
//        ( |e._palabras[i]| > 0 ∧ e._palabras[i] no contiene espacios )
// 4. nombres ok
//    ∧ (∀ n: string) n ∈ e._nombres ⇔
//        ( n ≠ "" ∧ (∃ i: int) 0 <= i < |e._versiones| ∧ e._versiones[i].nombre = n )
// 5. version de nombre ok
//    ∧ (∀ n: string) ( n ∈ claves(e._version_de_nombre) ⇔ n ∈ e._nombres )
//    ∧ (∀ n: string) n ∈ claves(e._version_de_nombre) ⇒
//        ( 0 <= e._version_de_nombre[n] < |e._versiones|
//          ∧ e._versiones[e._version_de_nombre[n]].nombre = n )
// 6. texto de version ok
//    ∧ (∀ i: int) i ∈ claves(e._texto_de_version) ⇔
//        ( 0 <= i < |e._versiones| ∧ e._versiones[i].nombre ≠ "" )
//    ∧ (∀ i: int) i ∈ claves(e._texto_de_version) ⇒
//        es_resultado_de_versiones(e._texto_de_version[i], e._versiones, i)