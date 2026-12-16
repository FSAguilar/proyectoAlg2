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

`main.cpp` construye tres pestañas interactivas y llama a los algoritmos. Los componentes reutilizables de la interfaz están en `ui/`; por ejemplo, `ui::button(...)` crea un botón y conecta su callback. La implementación de cada algoritmo sigue en su carpeta y se expone mediante su archivo `.h`.

Entrada esperada después de elegir una opción:

- Union-Find: `computadoras conexiones`, las conexiones y luego `a b objetivo`.
- Programación dinámica: cantidad de días y una línea `A B C` por día.
- Dijkstra: `nodos cables`, cables como `origen destino normal reducido N|R` y luego `origen destino`.
