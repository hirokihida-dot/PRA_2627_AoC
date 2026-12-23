# Advent of Code 2026 con las estructuras de PRA

**Dias que forman parte de la entrega:** 1, 6 y 7.

| Dia | Tecnica / estructura de datos |
|-----|-------------------------------|
| 1   | Tabla hash (`HashTable`) |
| 6   | Grafos y busqueda en anchura (BFS) |
| 7   | Arboles binarios de busqueda (`BSTreeDict`) y sistema de ecuaciones lineales |

```
PRA_2627_AoC/
├── comun/            Cabeceras usadas por mas de un dia
│   ├── Dict.h, TableEntry.h   (practica 3a)  -> dias 1, 6 y 7
│   ├── HashTable.h            (practica 3a)  -> dias 1 y 6
│   ├── List.h, Node.h, ListLinked.h (practica 1) -> dias 1 y 6 (los usa HashTable)
│   └── BSNode.h, BSTree.h, BSTreeDict.h (practica 3b) -> dia 7
├── dia01_hash/       Dia 1: tabla hash
│   └── dia01.cpp, example.txt
├── dia06_grafos/     Dia 6: grafos (BFS)
│   ├── Grafo.h   (grafo, BFS y funciones de las dos partes)
│   ├── Cola.h    (cola FIFO propia para el BFS)
│   └── dia06.cpp
├── dia07_arboles/    Dia 7: arboles (BST)
│   ├── SistemaLineal.h  (fracciones y sistema de ecuaciones de la parte 2)
│   └── dia07.cpp
└── Makefile
```

## Dia 1: tabla hash

**Estructuras de datos**

Se reutilizan las estructuras desarrolladas en las practicas de la asignatura:

- `HashTable<int>` (practica 3a): asocia cada ID con el numero de veces que
  aparece. Usa encadenamiento separado con `ListLinked` (practica 1) en cada
  cubeta, 1009 cubetas (numero primo) y una funcion hash polinomica en base
  31, que reparte mejor las claves que sumar los codigos ASCII.

**Tecnica: conteo de frecuencias con tabla hash**

Se lee el fichero ID a ID y se incrementa su contador en la tabla. Cada
insercion y busqueda cuesta O(1) de media, asi que el conteo es lineal en el
numero de IDs.

- Parte 1: producto de los 3 IDs que mas veces aparecen.
- Parte 2: producto de los 3 IDs que menos veces aparecen.

En caso de empate en la frecuencia se elige el ID menor, y el programa avisa
si el empate afecta al top 3.

**Motivacion**

Es un claro ejemplo de uso de una tabla hash: es muy directo de implementar
y se adapta perfectamente a las estructuras trabajadas en clase.

Ejecucion (por defecto lee `input.txt`; tambien acepta un fichero):

```bash
cd dia01_hash && ./dia01
./dia01 example.txt    # 186276 (parte 1) y 193050 (parte 2)
```

## Dia 6: grafos (BFS)

**Estructuras de datos**

Se reutilizan las estructuras desarrolladas en las practicas de la asignatura:

- `HashTable` (practica 3a) y `ListLinked` (practica 1): el grafo no dirigido
  se representa como lista de adyacencia con `HashTable<ListLinked<int>>`
  (identificador del nodo -> lista enlazada de vecinos).
- `HashTable<int>` (practica 3a): guarda las distancias de cada recorrido.
- `Cola<T>` (`Cola.h`): cola FIFO implementada con una lista simplemente
  enlazada, con insercion y extraccion en O(1).

**Tecnica: busqueda en anchura (BFS)**

El BFS recorre el grafo por niveles desde un nodo origen y obtiene la
distancia minima (numero de aristas) a todos los demas nodos.

- Parte 1: se lanza un BFS desde cada nodo y se calcula su distancia maxima
  al resto (excentricidad). La luz central es el nodo con la menor.
- Parte 2: el grafo es una cuadricula. Las esquinas son los nodos con 2
  vecinos; con tres BFS desde tres esquinas se obtienen las coordenadas de
  cualquier nodo, porque en una cuadricula la distancia BFS coincide con la
  distancia Manhattan. Despues se prueban las 8 orientaciones posibles
  (rotaciones y volteos) hasta que las luces 1, 2 y 3 quedan en las
  coordenadas que indica el enunciado.

**Motivacion**

Es un problema complejo que requiere mucho trabajo previo, ya que no hicimos
una estructura para grafos en las practicas, por lo que ha supuesto un reto
para todos y es el que mas tiempo ha llevado. Despues de la explicacion en
clase de como abordar este problema fue mas facil implementarlo en codigo.

Ejecucion (lee `input.txt` de la carpeta del dia):

```bash
cd dia06_grafos && ./dia06
```

## Dia 7: arboles binarios de busqueda

**Estructuras de datos**

Se reutilizan las estructuras desarrolladas en las practicas de la asignatura:

- `BSTreeDict` y `BSNode` (practica 3b): diccionario implementado con un arbol
  binario de busqueda que asocia el nombre de cada punto con su nodo.
  Cada `BSNode` guarda el nombre, el tipo de instruccion y las coordenadas
  del punto; sus punteros `left` y `right` apuntan a los puntos a partir de
  los cuales se calculo.
- `BSTreeDict<int>` (practica 3b): en la parte 2 asocia cada nombre con su
  numero de incognita en el sistema de ecuaciones.
- `Fraccion` (`SistemaLineal.h`): fraccion exacta para resolver el sistema sin
  errores de redondeo.

**Tecnica**

- Parte 1: resolucion por propagacion. Cada instruccion (`at`, `from`,
  `between`) permite calcular un punto cuando los demas que menciona ya son
  conocidos. Se recorren las instrucciones pendientes hasta que ya no se
  puede avanzar, buscando cada punto en el arbol en O(log n) de media.
- Parte 2: hay puntos, como `X`, que no se pueden calcular de uno en uno
  porque todas las instrucciones que los mencionan tienen dos o mas
  incognitas. Por eso cada instruccion se plantea como una ecuacion lineal
  y el sistema completo se resuelve por eliminacion de Gauss-Jordan.

**Motivacion**

La estructura tambien se adaptaba mucho a como construir el arbol. La parte
mas complicada fue identificar la forma de ver que tipo de hoja era cada
linea, y discernir como procesar las lineas con `from`, `at` y `between`.
Despues, la parte 2 requirio un tiempo de estudio previo para ver como
gestionar el arbol para no arrastrar errores.

Ejecucion (lee `input.txt` de la carpeta del dia):

```bash
cd dia07_arboles && ./dia07
```

Compilar y probar con los ejemplos del enunciado (desde esta carpeta):

```bash
make            # compila los tres dias
make ejemplos   # 186276 y 193050
./dia01_hash/dia01 dia01_hash/input.txt   # con tu input personal
```

Cada carpeta incluye los ficheros de entrada utilizados (`input.txt`,
`input1.txt` e `input2.txt`). Los programas de los dias 6 y 7 leen siempre
`input.txt`; el del dia 1 acepta el fichero como argumento.
