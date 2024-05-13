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
Este programa está escrito en C++, asegurando compatibilidad y rendimiento. Ademas tambien esta usando HTML para poder tener fincionamiento en la web. Para compilarlo, necesitarás un compilador de C++. El siguiente comando puede ser utilizado para compilar el programa:

Abra la ruta del archivo desde la terminal, escriba los siguientes comandos:
```
make 
```
En caso de querer compilar el programa con una cantidad especifica de nucleos debe usar:
```
make -j<cantidad de nucleos>
```
Para correr el programa se debe correr el ejecutable que se genera, el cual seria:
```
bin/prod_cons_pattern
```
Esto mostrara en terminal lo siguiente
```
Info    webserver    Listening on 0.0.0.0 port 8080
```
Esto significa que esta habilitado ese puerto en la web, y se podra ir a un navegador y poner el siguiente link:
