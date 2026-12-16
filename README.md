# proyectoAlg2

## Compilar

La forma más sencilla es:

```bash
make
./proyectoAlg2
```

También se puede compilar manualmente:

```bash
g++ -std=c++17 main.cpp \
    union_find/union_find.cpp \
    programacion_dinamica/programacion_dinamica.cpp \
    dijkstra/dijkstra.cpp \
    -o proyectoAlg2
```

`main.cpp` solo coordina la entrada y llama a `runUnionFind`, `runProgramacionDinamica` o `runDijkstra`. La implementación de cada algoritmo está en su carpeta y se expone mediante su archivo `.h`.

Entrada esperada después de elegir una opción:

- Union-Find: `computadoras conexiones`, las conexiones y luego `a b objetivo`.
- Programación dinámica: cantidad de días y una línea `A B C` por día.
- Dijkstra: `nodos cables`, cables como `origen destino normal reducido N|R` y luego `origen destino`.
