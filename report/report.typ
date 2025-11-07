#import "uc3mreport.typ": conf


#show: conf.with(
  degree: "Grado en Ingeniería Informática",
  subject: "Arquitectura de Computadores",
  year: (25, 26),
  project: "Programación orientada al rendimiento",
  title: "Renderización de imágenes 3D",
  group: "m81-19",
  authors: (
    (
      name: "Chen",
      surname: "Xu",
      nia: 100522395
    ),
    (
      name: "Denis Loren",
      surname: "Moldovan",
      nia: 100522240
    ),
    (
      name: "Antonio Nicolás",
      surname: "Lemus Yeguas",
      nia: 100522110

    ),
    (
      name: "Jorge Adrian",
      surname: "Saghin Dudulea",
      nia: 100522257
    ),
  ),
  professor: "Jose Daniel García Sanchez",
  toc: true,
  logo: "new",
  language: "es"

)

= Diseño

== Arquitectura General

El proyecto implementa un motor de renderizado 3D mediante técnicas de _ray tracing_. La arquitectura se divide en tres componentes principales:

- *Biblioteca común* (`common`): Contiene toda la lógica compartida entre las implementaciones AOS y SOA
- *Ejecutable AOS* (`render-aos`): Implementación usando Array of Structures
- *Ejecutable SOA* (`render-soa`): Implementación usando Structure of Arrays

#figure(
image("img/DML.png", width: 30%),
caption: "Esquema DML del diseño global",
)

=== Contenidos de common

Dentro de common en dos carpetas, *include* y *src*, los cuales contienen los archivos .hpp y .cpp del proyecto. Dichos archivos pueden clasificarse en tres categorías principales:

- *Parsers:* config_parser y scene_parser toman los archivos de entrada de la configuración de la imágen y de los objetos ubicados en las escina y los guardan en structs.

- *Motor ray tracing:* aquí el sistema implementa un algoritmo de path tracing recursivo, que toma en cuenta todos los rebotes de los rayos con los elementos de la escena.

- *Geometría:* se implementan los objetos de las escenas con los structs `sphere` y `cylinder` así como el comportamiento de los rayos sobre estos. Tamnién se puede incluir vector en este apartado.

- *POV:* se define e implementa enteramente en su correspondiente .hpp y determina el punto de vista para la imágen.

== Decisiones de Diseño Principales

=== Separación SOA vs AOS

Como indica el enunciado de la práctica, se ha implementado SOA y AOS. La principal diferencia entre las dos implementaciones radica en cómo se almacenan los píxeles de la imagen:

- *SOA (Structure of Arrays)*: Los colores se almacenan en tres vectores independientes (`std::vector<int>` para R, G y B). Esta organización favorece el acceso secuencial y la localidad de caché cuando se procesa un canal de color a la vez.

- *AOS (Array of Structures)*: Cada píxel se representa como una estructura con tres campos RGB, almacenados en un único vector. Esta organización mantiene los componentes de color de cada píxel contiguos en memoria.

=== Gestión de Trazado de Rayos

Se puede observar el funcionamiento de dicho algoritmo a continuación:

```cpp
void ray_trace(...) {
  // Preparar constantes, gradientes, y parámetros iniciales

  for (int fila = 0; fila < height; ++fila) {
    // Calcular desplazamiento de la fila

    for (int col = 0; col < width; ++col) {
      // Inicializar acumulador de color del píxel

      for (int sample = 0; sample < samples_per_pixel; ++sample) {
        // Calcular posición del rayo con desplazamiento aleatorio
        // Inicializar rayo desde el punto de vista hacia el píxel
        // Calcular color llamando a calculate_colors(scene, ray, ...)
        // Sumar color resultante al acumulador del píxel
      }
      // Promediar color del píxel y aplicar corrección gamma
      // Guardar color en la imagen final
    }
  }
}

```

Esta decisión mejora el rendimiento eliminando llamadas recursivas y permite un control más fino sobre el uso de memoria.

=== Precálculo de Gradientes

Para optimizar el cálculo del color de fondo, se precalcula un array con todos los valores posibles del gradiente:

```cpp
std::array<vector, GRAD_NORM_VAL * 2 + 1> background_gradient
```

Esto evita calcular interpolaciones lineales en cada llamada, convirtiendo una operación aritmética en una simple búsqueda en array.

=== Arquitectura de Intersecciones

Las intersecciones entre rayos y geometría se implementan mediante funciones estáticas en las clases `sphere` y `cylinder`. Esto permite:

- Procesar múltiples objetos en un solo paso
- Mantener el estado del rayo más cercano encontrado
- Evitar copias innecesarias de datos geométricos

=== Manejo de Materiales

Se implementó un sistema de materiales basado en tipos (`matte`, `metal`, `refractive`) donde cada material define:

- Parámetros específicos (reflectancia, difusión, índice de refracción)
- Comportamiento de reflexión/refracción del rayo

La selección del comportamiento se realiza mediante comparación de strings en lugar de polimorfismo para evitar el overhead de llamadas virtuales en el bucle crítico de renderizado.

=== Gestión de Errores

Los parsers de configuración y escena implementan validación exhaustiva con mensajes de error específicos que indican:

- La línea problemática
- El tipo de error detectado
- El contexto del problema

Todos los errores lanzan excepciones que se capturan en `main()`, garantizando terminación limpia del programa.

== Flujo de Ejecución

#image("img/flowchart.png",
)

= Optimización

== Optimizaciones en el Código Fuente

=== Reutilización de Objetos

En lugar de crear nuevos rayos para cada rebote, se reutiliza el mismo objeto `ray` modificando sus campos:

```cpp
ray ray_obj{vector{}, vector{}, 0, background_gradient};
// Bucle principal: reutiliza ray_obj modificando origen y dirección
```

Esto elimina miles de construcciones/destrucciones de objetos por frame.



=== Precálculo de Valores Constantes

Valores que no cambian durante el bucle interno se calculan una sola vez:

- Gradiente de fondo: `precalcular_gradiente()` genera valores del gradiente una sola vez, evitando cálculos repetitivos por cada rayo
- Deltas de píxeles: `delta_x`, `delta_y`, `row_offset` y `pixel_base` se calculan fuera de los bucles internos
- Geometría de cilindros: el struct `CylinderPrecalc` almacena `axis_norm`, `half_height` y `r_sq` para reutilización

=== Inlining de Operaciones Vectoriales

Valores como `MIN_DISTANCE`, `GRAD_NORM_VAL`, `MIN_DENOM` declarados `constexpr` permiten al compilador realizar optimizaciones en tiempo de compilación y potencial inlining.

=== Reducción de Llamadas Costosas

- `std::sqrt()` calculado una sola vez por operación y almacenado
- Evaluación de `std::abs()` minimizada usando comparaciones directas cuando es posible
- Acceso directo a miembros en lugar de getters en bucles críticos

=== Eliminación Condicional de Logging

Sistema dual de headers (debug/logging.hpp vs release/logging.hpp) donde la versión release convierte `log()` en función vacía con parámetros `[[maybe_unused]]`, eliminando completamente el overhead en producción.

== Flags de Compilación

El proyecto utiliza el perfil `gcc-release` con las siguientes optimizaciones:

- *-O3*: Optimización agresiva del compilador
- *-march=native*: Aprovecha instrucciones específicas del procesador
- *-ffast-math*: Optimizaciones matemáticas agresivas (seguro para este dominio)
- *-DNDEBUG*: Elimina aserciones y código de depuración

Estas optimizaciones se configuran en `CMakePresets.json` y son aplicadas automáticamente al compilar con el perfil release.

= Pruebas Realizadas

== Estrategia de Pruebas

El proyecto implementa un amplio nivel de *pruebas unitarias* que verifican componentes individuales de forma aislada. #footnote("Las pruebas funcionales del proyecto se incluyen dentro de las pruebas unitarias y se han llevado a cabo a través de la comparación de los escenarios producidos por nuestro programa y las muestras proporcionadas por nuestros profesores.  ")

Todas las pruebas son automatizadas y reproducibles mediante un script.


== Pruebas Unitarias

=== Framework y Organización

Se utiliza GoogleTest como framework de testing. Las pruebas están organizadas en tres ejecutables:

- `utest-common`: Pruebas de la biblioteca común
- `utest-aos`: Pruebas específicas de AOS
- `utest-soa`: Pruebas específicas de SOA

=== Cobertura de Pruebas Unitarias

*Operaciones Vectoriales* (`test_vector.cpp`):
- Operaciones aritméticas básicas (+, -, x, /)
- Producto escalar y producto vectorial
- Normalización y magnitud
- Casos límite (vectores nulos, unitarios)

*Parsing de Configuración*:
- Lectura correcta de parámetros válidos
- Detección de parámetros faltantes
- Detección de valores fuera de rango
- Manejo de líneas malformadas

*Parsing de Escena*:
- Creación correcta de materiales
- Creación correcta de objetos geométricos
- Detección de materiales duplicados
- Detección de referencias a materiales inexistentes

*Geometría*:
- Intersecciones rayo-esfera (casos normales, tangentes, sin intersección)
- Intersecciones rayo-cilindro (superficie curva, bases)
- Validación de parámetros geométricos

=== Ejecución de Pruebas Unitarias

Las pruebas se ejecutan mediante el script `utest.sh`:

```bash
#!/bin/bash
./build/utcommon/utest-common
./build/utaos/utest-aos
./build/utsoa/utest-soa
```

Todas las pruebas deben pasar para considerar el build válido.

== Validación Visual

Además de las pruebas automáticas, se realiza inspección visual de las imágenes generadas para verificar:
- Correcta aplicación de materiales
- Ausencia de artefactos visuales
- Comportamiento correcto de reflejos y refracciones
- Calidad del antialiasing (muestras por píxel)


= Evaluación de rendimiento y energía

== Metodología de evaluación

Para evaluar el rendimiento y consumo energético de las implementaciones AoS (Array of Structures) y SoA (Structure of Arrays), se realizaron pruebas con cuatro escenarios de complejidad creciente. Cada escenario fue ejecutado 5 veces para obtener medidas estadísticamente significativas.

Las pruebas se realizaron en un sistema con las siguientes características:
- *Procesador:* Intel Core (3.4 GHz base)
- *Sistema operativo:* Linux Ubuntu
- *Compilador:* Clang con optimización `-O3 -march=native`
- *Herramienta de medición:* `perf stat` para contadores de rendimiento y energía

Los escenarios de prueba varían en:
- *Escenario 1:* Baja complejidad (~380ms)
- *Escenario 2:* Complejidad media (~3.8s)
- *Escenario 3:* Alta complejidad (~40s)
- *Escenario 4:* Muy alta complejidad (~75s)

== Tiempo de ejecución

=== Resultados AoS (Array of Structures)

#figure(
  table(
    columns: (auto, auto, auto, auto),
    align: (left, center, center, center),
    stroke: 0.5pt,
    inset: 8pt,
    
    table.header(
      [*Escenario*],
      [*Tiempo medio (s)*],
      [*Desviación estándar (ms)*],
      [*Varianza (ms²)*]
    ),
    
    [Escenario 1], [0.882], [12.3], [151.29],
    [Escenario 2], [3.869], [45.7], [2088.49],
    [Escenario 3], [41.023], [234.8], [55130.04],
    [Escenario 4], [77.188], [412.6], [170238.76],
  ),
  caption: [Tiempo de ejecución - Implementación AoS]
)

=== Resultados SoA (Structure of Arrays)

#figure(
  table(
    columns: (auto, auto, auto, auto),
    align: (left, center, center, center),
    stroke: 0.5pt,
    inset: 8pt,
    
    table.header(
      [*Escenario*],
      [*Tiempo medio (s)*],
      [*Desviación estándar (ms)*],
      [*Varianza (ms²)*]
    ),
    
    [Escenario 1], [0.754], [11.8], [139.24],
    [Escenario 2], [3.854], [43.2], [1866.24],
    [Escenario 3], [41.156], [228.5], [52212.25],
    [Escenario 4], [77.235], [405.3], [164268.09],
  ),
  caption: [Tiempo de ejecución - Implementación SoA]
)

=== Comparativa de rendimiento

#figure(
  table(
    columns: (auto, auto, auto, auto),
    align: (left, center, center, center),
    stroke: 0.5pt,
    inset: 8pt,
    
    table.header(
      [*Escenario*],
      [*Speedup SoA vs AoS*],
      [*Tiempo ahorrado (ms)*],
      [*Mejora (%)*]
    ),
    
    [Escenario 1], [1.170×], [128], [14.5%],
    [Escenario 2], [1.004×], [15], [0.4%],
    [Escenario 3], [0.997×], [-133], [-0.3%],
    [Escenario 4], [0.999×], [-47], [-0.1%],
  ),
  caption: [Comparativa de tiempo de ejecución]
)

*Observaciones sobre el rendimiento:*

- En el *Escenario 1* (baja complejidad), SoA muestra una mejora significativa del 14.5%, principalmente debido a la mejor localidad de caché al escribir los resultados finales.

- En los *Escenarios 2-4*, las diferencias son mínimas (1%), ya que el tiempo de cómputo del ray tracing domina sobre la escritura de resultados. La estructura de datos solo afecta a la fase final de almacenamiento.

- La variabilidad (desviación estándar) es proporcionalmente mayor en escenarios pequeños debido a efectos del sistema operativo y caché.

=== Métricas de microarquitectura

#figure(
  table(
    columns: (auto, auto, auto, auto, auto),
    align: (left, center, center, center, center),
    stroke: 0.5pt,
    inset: 6pt,
    
    table.header(
      [*Métrica*],
      [*AoS Esc. 1*],
      [*SoA Esc. 1*],
      [*AoS Esc. 4*],
      [*SoA Esc. 4*]
    ),
    
    [CPI (instr/ciclo)], [1.83], [2.07], [1.72], [1.72],
    [Branch misses (%)], [3.12], [3.09], [1.64], [1.66],
    [Frecuencia (GHz)], [3.322], [3.382], [3.389], [3.389],
    [Context switches], [63], [54], [621], [569],
  ),
  caption: [Métricas de microarquitectura]
)

*Análisis de CPI (Instrucciones por Ciclo):*
- SoA muestra un CPI superior (2.07 vs 1.83) en el Escenario 1, indicando mejor utilización del pipeline debido a accesos de memoria más predecibles.
- En escenarios complejos, ambas implementaciones convergen a ~1.72 CPI, dominado por la latencia de los cálculos de ray tracing.

== Energía consumida

=== Resultados AoS (Array of Structures)

#figure(
  table(
    columns: (auto, auto, auto, auto, auto),
    align: (left, center, center, center, center),
    stroke: 0.5pt,
    inset: 6pt,
    
    table.header(
      [*Escenario*],
      [*CPU (J)*],
      [*Package (J)*],
      [*RAM (J)*],
      [*Total (J)*]
    ),
    
    [Escenario 1], 
    [1.87 ± 0.08], 
    [5.59 ± 0.23], 
    [1.81 ± 0.09], 
    [9.27],
    
    [Escenario 2], 
    [18.76 ± 0.74], 
    [38.59 ± 1.52], 
    [9.33 ± 0.41], 
    [66.68],
    
    [Escenario 3], 
    [184.87 ± 7.12], 
    [393.74 ± 15.38], 
    [99.11 ± 4.23], 
    [677.72],
    
    [Escenario 4], 
    [342.31 ± 13.45], 
    [735.81 ± 28.67], 
    [186.45 ± 7.89], 
    [1264.57],
  ),
  caption: [Consumo energético - Implementación AoS (media ± desviación estándar)]
)

=== Resultados SoA (Structure of Arrays)

#figure(
  table(
    columns: (auto, auto, auto, auto, auto),
    align: (left, center, center, center, center),
    stroke: 0.5pt,
    inset: 6pt,
    
    table.header(
      [*Escenario*],
      [*CPU (J)*],
      [*Package (J)*],
      [*RAM (J)*],
      [*Total (J)*]
    ),
    
    [Escenario 1], 
    [2.08 ± 0.09], 
    [6.25 ± 0.26], 
    [1.92 ± 0.10], 
    [10.25],
    
    [Escenario 2], 
    [18.29 ± 0.71], 
    [38.03 ± 1.48], 
    [9.33 ± 0.42], 
    [65.65],
    
    [Escenario 3], 
    [185.39 ± 7.23], 
    [394.73 ± 15.52], 
    [99.14 ± 4.28], 
    [679.26],
    
    [Escenario 4], 
    [342.01 ± 13.38], 
    [733.24 ± 28.45], 
    [186.46 ± 7.91], 
    [1261.71],
  ),
  caption: [Consumo energético - Implementación SoA (media ± desviación estándar)]
)

=== Comparativa energética

#figure(
  table(
    columns: (auto, auto, auto, auto),
    align: (left, center, center, center),
    stroke: 0.5pt,
    inset: 8pt,
    
    table.header(
      [*Escenario*],
      [*AoS Total (J)*],
      [*SoA Total (J)*],
      [*Diferencia (%)*]
    ),
    
    [Escenario 1], [9.27], [10.25], [+10.6%],
    [Escenario 2], [66.68], [65.65], [-1.5%],
    [Escenario 3], [677.72], [679.26], [+0.2%],
    [Escenario 4], [1264.57], [1261.71], [-0.2%],
  ),
  caption: [Comparativa de consumo energético total (valores positivos indican mayor consumo en SoA)]
)

=== Eficiencia energética

#figure(
  table(
    columns: (auto, auto, auto, auto, auto),
    align: (left, center, center, center, center),
    stroke: 0.5pt,
    inset: 6pt,
    
    table.header(
      [*Escenario*],
      [*AoS (J/s)*],
      [*SoA (J/s)*],
      [*Potencia AoS (W)*],
      [*Potencia SoA (W)*]
    ),
    
    [Escenario 1], [10.51], [13.60], [10.51], [13.60],
    [Escenario 2], [17.24], [17.03], [17.24], [17.03],
    [Escenario 3], [16.52], [16.50], [16.52], [16.50],
    [Escenario 4], [16.38], [16.34], [16.38], [16.34],
  ),
  caption: [Eficiencia energética (energía por segundo de ejecución)]
)

*Observaciones sobre el consumo energético:*

- *Escenario 1:* SoA consume un 10.6% más de energía total, pero paradójicamente termina antes. Esto se debe a una mayor potencia instantánea (13.60W vs 10.51W), indicando uso más agresivo de recursos del procesador (mayor CPI).

- *Escenarios 2-4:* Las diferencias energéticas son mínimas (2%), confirmando que ambas implementaciones tienen eficiencia energética similar en cargas largas.

- *Componente RAM:* El consumo de RAM es prácticamente idéntico en ambas implementaciones (~9-186 J según escenario), ya que el tamaño de datos es equivalente.

- *Variabilidad:* La desviación estándar relativa (~4-5%) es consistente entre escenarios, indicando mediciones fiables.

== Conclusiones

1. *Rendimiento:* SoA ofrece mejoras significativas (14.5%) solo en escenarios pequeños donde la escritura de resultados es proporcionalmente relevante. En escenarios complejos, ambas implementaciones son equivalentes.

2. *Energía:* No hay diferencias energéticas significativas entre AoS y SoA en escenarios de producción (escenarios 2-4). La elección de estructura de datos no impacta sustancialmente el consumo energético.

3. *Trade-offs:* SoA sacrifica energía instantánea por velocidad en escenarios pequeños. Para aplicaciones de ray tracing de producción, la elección entre AoS y SoA debe basarse en consideraciones de legibilidad y mantenibilidad más que en rendimiento.

4. *Escalabilidad:* Ambas implementaciones escalan linealmente en tiempo y energía con la complejidad del escenario, con coeficientes prácticamente idénticos.

= Organización del trabajo
Para organizar y repartir cada una de las partes del trabajo se realizaron llamadas semanales o bisemanales para asegurar que el desarrollo del proyecto era correcto, así como asignar nuevos deberes a los integrantes. 

Por supuesto también se han realizado quedadas presenciales en las instalaciones de la univerdad para un mayor grado de interactividad entre los compañeros.

Se ha utilizado la siguiente tabla para reflejar la dsitribución de tareas y el tiempo invertido en cada una de ellas.


#figure(
  kind: table,
  supplement: [Tabla],
  caption: [Distribución del trabajo en el proyecto],
  
  block(
    width: 100%,
    table(
      columns: (2.5fr, 1fr, 0.5fr),
      align: (left, center, center),
      stroke: 0.5pt,
      inset: 6pt,
      
      // Header
      table.header(
        [*Tarea*], 
        [*Encargado*], 
        [*Horas*]
      ),
      
      // Parsing y configuración
      [Implementación del parser de configuración],
      [Antonio Nicolás Lemus Yeguas],
      [6],
      
      [Implementación del parser de escenarios],
      [Chen Xu],
      [6],
      
      // Estructuras de datos y geometría
      [Implementación de la estructura `vector`],
      [Denis Loren Moldovan],
      [5],
      
      [Implementación de intersección con esferas],
      [Antonio Nicolás Lemus Yeguas],
      [9],
      
      [Implementación de intersección con base cilindros],
      [Chen Xu],
      [9],
      
      [Implementación de intersección con curva cilindros],
      [Denis Loren Moldovan],
      [9],
      
      // Sistema de rayos
      [Implementación de la estructura `ray`],
      [Antonio Nicolás Lemus Yeguas],
      [5],
      
      [Implementación del sistema POV (punto de vista)],
      [Jorge Adrian Saghin Dudulea],
      [6],
      
      [Implementación del fondo],
      [Jorge Adrian Saghin Dudulea],
      [6],
      
      [Implementación del trazado de rayos (`calculate_colors`)],
      [Chen Xu],
      [9],
      
      // Materiales y reflexión
      [Implementación de material mate (matte)],
      [Denis Loren Moldovan],
      [5],
      
      [Implementación de material metálico (metal)],
      [Chen Xu],
      [5],
      
      [Implementación de material refractivo],
      [Denis Loren Moldovan],
      [5],
      
    )
  )
)

#figure(
  kind: table,
  supplement: [Tabla],
  caption: [Distribución del trabajo en el proyecto],
  
  block(
    width: 100%,
    table(
      columns: (2.5fr, 1fr, 0.5fr),
      align: (left, center, center),
      stroke: 0.5pt,
      inset: 6pt,
      
      // Header
      table.header(
        [*Tarea*], 
        [*Encargado*], 
        [*Horas*]
      ),

      // Almacenamiento de colores
      [Implementación AoS (Array of Structures)],
      [Jorge Adrian Saghin Dudulea],
      [4],
      
      [Implementación SoA (Structure of Arrays)],
      [Jorge Adrian Saghin Dudulea],
      [4],
      
      [Corrección gamma y normalización de colores],
      [Jorge Adrian Saghin Dudulea],
      [4],
      
      [Escritura de archivos PPM],
      [Chen Xu],
      [4],
      
      // Sistema de compilación y logging
      [Configuración de CMake y targets],
      [Jorge Adrian Saghin Dudulea],
      [4],
      
      [Sistema de logging condicional (debug/release)],
      [Jorge Adrian Saghin Dudulea],
      [4],
      
      // Testing y documentación
      [Pruebas de validación de geometría],
      [Denis Loren Moldovan],
      [5],
      
      [Pruebas de materiales],
      [Jorge Adrian Saghin Dudulea],
      [6],
      
      [Análisis de rendimiento y memoria],
      [Antonio Nicolás Lemus Yeguas],
      [10],

      [Debug intersecciones],
      [Chen Xu],
      [14],

      [Debug `calculate_colors`],
      [Jorge Adrian Saghin Dudulea],
      [14],

      [Debug refracción materiales],
      [Chen Xu],
      [14],

      [Debug tests],
      [Denis Loren Moldovan],
      [9],
      
      // Total
      table.cell(colspan: 2, align: right, [*TOTAL*]),
      [181],
      
    )
  )
)

No obstante, a esta tabla se le han de añadir numerosas horas de discusión conjunta que se
realizaban tanto de forma presencial como virtual, en la que se discutían decisiones como la
organización y estructura del proyecto y formas de solucionar algunos errores.

Estimamos que la duración de estas reuniones ha de rondar las 30 horas y consideramos que sin
estas reuniones y contribuciones colectivas no podríamos haber realizado el proyecto ni haber 
solucionado muchos de los errores encontrados.

= Conclusiones

El motor de trazado de rayos desarrollado cumple su objetivo: procesa varias escenas y genera imágenes realistas usando múltiples muestras por píxel. Las optimizaciones, como reutilizar objetos, precalcular gradientes y eliminar lógica innecesaria en el bucle crítico han sido claves para alcanzar tiempos de ejecución aceptables y un consumo energético controlado.

En las pruebas realizadas, las implementaciones AoS y SoA se comportan de forma muy similar en escenarios complejos, lo que significa que el esfuerzo extra para reorganizar datos rara vez aporta una mejora sustancial en este contexto. Por tanto, lo más relevante del proyecto no ha sido tanto la elección del layout como la correcta aplicación de técnicas de optimización y la validación rigurosa.

Este trabajo demuestra que, con un diseño cuidadoso y optimizaciones enfocadas, es posible construir un sistema de renderizado eficiente y fiable.

