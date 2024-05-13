# Proyecto 1.1: Servidor concurrente
## Descripción del Problema del Proyecto 1.1: Servidor Web Concurrente

**Propósito del Proyecto**

El objetivo de este proyecto es desarrollar un servidor web robusto y concurrente que aloje aplicaciones web diseñadas para abordar dos problemas matemáticos notables: la factorización prima y la Conjetura de Goldbach. Este servidor permitirá a los usuarios explorar estas cuestiones matemáticas de manera interactiva y eficiente a través de la web.

### **Temas Matemáticos a Explorar**

1. **Factorización Prima:** Se trata de descomponer un número en un producto de factores primos. Esta operación es fundamental en varios campos de la matemática y la informática, como la criptografía.
   
2. **Conjetura de Goldbach:**
   - **Conjetura Fuerte:** Establece que todo número par mayor que 2 puede expresarse como la suma de dos números primos.
   - **Conjetura Débil:** Sostiene que todo número impar mayor que 5 puede expresarse como la suma de tres números primos.

Estas aplicaciones web proporcionarán a los usuarios herramientas para analizar cómo estos principios matemáticos se aplican a una serie de números ingresados, facilitando la comprensión y verificación de estas propiedades numéricas.

### **Especificaciones Técnicas y Funcionales**

- **Concurrencia:** El servidor debe manejar múltiples solicitudes simultáneamente, utilizando un modelo concurrente para maximizar la eficiencia y minimizar el tiempo de espera de los usuarios.
- **Uso de Threads (Hilos):** Para gestionar la concurrencia, el servidor empleará hilos.
- **Capacidad de Recepción:** El servidor aceptará entradas de cualquier cantidad de números, que deberán estar separados por comas, lo que facilita el procesamiento en lote y la interacción dinámica con el usuario.

### **Aspectos Generales**

Este proyecto no solo aborda la creación de un servidor web concurrente sino que también integra aplicaciones matemáticas complejas en un entorno interactivo, desafiando a los estudiantes a implementar soluciones eficientes en términos de computación y diseño de sistemas. Además, ofrece una oportunidad para aplicar teorías matemáticas en un contexto práctico y accesible, lo que potencia el aprendizaje y la aplicación de conocimientos teóricos en problemas reales.

## Manual de Uso
### Construcción y Ejecución
Este programa está escrito en C, asegurando compatibilidad y rendimiento. Para compilarlo, necesitarás un compilador de C como GCC. El siguiente comando puede ser utilizado para compilar el programa:
Construcción y Ejecución
Abra la ruta del archivo desde la terminal, escriba los siguientes comandos:
```
make
```
En caso de querer correr el programa con una entrada especifica debe ser de esta forma:
```
bin/goldbach_serial <tests/input001.txt
```
En caso de querer probar otra entrada se debe usar el siguiente comando:
```
bin/goldbach_serial < tests/input001.txt | diff - test-small/output001.txt
```
Si se quiere comprobar todas las entradas al mismo tiempo se deben ejecutar los siguientes comandos:

```
make clean asan tests
```
Lo cual mostrara una salida como esta:
```
diff tests/output001.txt <(bin/goldbach_serial < tests/input001.txt) ||:
diff tests/output002.txt <(bin/goldbach_serial < tests/input002.txt) ||:
diff tests/output003.txt <(bin/goldbach_serial < tests/input003.txt) ||:
diff tests/output004.txt <(bin/goldbach_serial < tests/input004.txt) ||:
diff tests/output005.txt <(bin/goldbach_serial < tests/input005.txt) ||:
diff tests/output006.txt <(bin/goldbach_serial < tests/input006.txt) ||:
diff tests/output007.txt <(bin/goldbach_serial < tests/input007.txt) ||:
diff tests/output008.txt <(bin/goldbach_serial < tests/input008.txt) ||:
```
