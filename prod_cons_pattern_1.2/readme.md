# Proyecto 1.1: Servidor concurrente

## Descripción del Problema del Proyecto 1.1: Servidor Web Concurrente

### **Propósito del Proyecto**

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

### **Diseño del programa**

En esta imagen se puede observar el diseño de forma visual que debe tener el programa.
![Home Image](design/images/ProdCons.svg)

## Manual de Uso

### Construcción y Ejecución

Este programa está escrito en C++, asegurando compatibilidad y rendimiento. Ademas tambien esta usando HTML para poder tener fincionamiento en la web. Para compilarlo, necesitarás un compilador de C++. El siguiente comando puede ser utilizado para compilar el programa:

Abra la ruta del archivo desde la terminal, escriba los siguientes comandos:

```sh
make 
```

En caso de querer compilar el programa con una cantidad especifica de nucleos debe usar:

```sh
make -j<cantidad de nucleos>
```

Para correr el programa se debe correr el ejecutable que se genera, el cual seria:

```sh
bin/prod_cons_pattern
```

Esto mostrara en terminal lo siguiente

```sh
Info    webserver    Listening on 0.0.0.0 port 8080
```

Esto significa que esta habilitado ese puerto en la web, y se podra ir a un navegador y poner el siguiente link:

```sh
http://localhost:8080
```

### Pruebas de estres

Para realizar las pruebas de estres se deben realizar estos pasos, primero ejecutar el siguiente comando:

```sh
bin/prod_cons_pattern 8080 10
```

Despues de ejecutar de ejecutar eso en una terminal, se debe abrir otra terminal y ejecutar los siguientes comandos:

```sh
httperf --server localhost --port 8080 --uri /gold/gold?numbers=123 --num-conns 200 --rate 50 --num-call 3 --timeout 1
```

```sh
httperf --server localhost --port 8080 --uri /gold/gold?numbers=123 --num-conns 200 --rate 50 --num-call 1 --timeout 1
```

```sh
httperf --server localhost --port 8080 --uri /gold/gold?numbers=123 --num-conns 200 --rate 50 --num-call 3 --timeout 1
```

Si se desea probar la otra app, se debe cambiar la uri por: ```--uri /fact/fact?numbers=123```

### Visualizacion de la Web

En este apartado se va a mostrar como se van viendo las ventanas en la web.

#### Home Page

En esta pagina se muestran las dos apps, golbach y factPrime, son botones de acuerdo a cual se toque se realiza una u otra.

![Home Image](design/images/home.png)

#### GoldBach Page

En esta pagina se muestra un espacio en el cual se puede escribir de uno o mas numeros que son los que van a ser procesados. Una vez procesados se le da al boton de ```Calculate Goldbach Sums``` y esto hara que se calculen las sumas.

![Home Image](design/images/gold.png)

#### GoldBach Results Page

Una vez procesados los numeros se muestran de la forma que se observa en la imagen, es posible volver a realizar otra prueba si se presiona ```Try another set of numbers```.

![Home Image](design/images/goldResults.png)

#### Fact Prime Page

La pagina de Fact Prime es similar, se deben digitar los numeros que se quieren procesar en el espacio que se muestra y despues presionar ```Factorize``` y esto hara que se calculen las factorizaciones.

![Home Image](design/images/primeFact.png)

#### Fact Prime Results Page

En esta pagina se muestran los resultados de las factorizaciones, tambien es posible volver a realizar otra prueba presionando ```Try another set of numbers```.

![Home Image](design/images/primeFactResults.png)

### **Control de valores invalidos**

En caso de que se introduzcan valores invalidos se mostrara lo siguiente:

#### **Aspectos generales**

Cabe a mencionar que tambien es posble poner los numeros para procesar directamente en el url de la pagina, y actualizando la pagina se mostraran los resultdos. En caso de que la entrada no se lea correctamente o exista algun error, se despletara una ventana que dice **INVALID REQUEST**.

#### **Finalizacion del programa**

Cuando se desee finalizar el programa, se puede detener haciendo que los puertos dejen de ser escuchados, esto se hace dirigiendose a la terminal donde se este ejecutando y presionando ***Ctrl+c***, esto notificara al servidor y liberara los recursos y se detendra. Tambien es posible detener el programa con el comando ***kill***

```sh
bin/prod_cons_pattern
Info    webserver    Listening on 0.0.0.0 port 8080
^CCtrl+C held down. Coming out...(2)
error: could not accept client connection
All Threads close ...
```

### **Readme de Design**

Para una mejor vista del diseño del programa, pseudocodigos y diagramas UML [README Design](/prod_cons_pattern/design/readme.md).

## **Créditos**

- **Autor:** ANDRES MURILLO MURILLO
- **Carnet:** C15424
- **Autor:** GIULIANA ORTEGA SABORIO
- **Carnet:** C15689
- **Autor:** ISABELLA RODRIGUEZ SANCHEZ
- **Carnet:** C26701
- **Autor:** TATIANA PARAMO LOPEZ
- **Carnet:** C25795
