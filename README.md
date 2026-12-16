# proyectoAlg2

## Compilar

La forma más sencilla es:

```bash
make
./proyectoAlg2
```

También se puede compilar manualmente:

```bash
make
./proyectoAlg2
```

`main.cpp` muestra un menú y deriva a una interfaz independiente por algoritmo. Las vistas están en `ui/union_find/`, `ui/programacion_dinamica/` y `ui/dijkstra/`; los componentes reutilizables están en `ui/ui.*`.

La interfaz usa botones, pantallas de configuración, tablas/listas y áreas de dibujo. Para grafos grandes dibuja solo una vista parcial, pero los algoritmos conservan sus límites de entrada.

Límites principales:

- Union-Find: `N` y conexiones del orden de `10^5`, con unión por tamaño y compresión de caminos.
- Programación dinámica: hasta `10^5` días para las tres actividades.
- Dijkstra: grafos grandes y hasta `10` reducciones por camino. Cada cable tiene peso normal y reducido; el algoritmo decide qué cables reducir.

Entrada esperada después de elegir una opción:

- Union-Find: `computadoras conexiones`, las conexiones y luego `a b objetivo`.
- Programación dinámica: cantidad de días y una línea `A B C` por día.
- Dijkstra: `nodos cables`, cables como `origen destino normal reducido N|R` y luego `origen destino`.
