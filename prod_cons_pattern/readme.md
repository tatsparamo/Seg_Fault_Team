# Readme provisional sobre cosas por hacer
- Descargar Better Comments para ver los ```todo``` diferenciados

## To do list [General] <a name="To-do"></a>

- [X] Hacer clase de goldbach
- [X] Hacer clase de factorial
- [X] Escribir los to do en el codigo
- [X] Crear home page
- [ ] Conectar codigo de fact y gold con el servidor web
- [ ] Borrar carpeta de simulation (Al finalizar proyecto)
- [X] crear los archivos de HttpConectionHandler
- [ ] . . .

## To do list [Code] <a name="To-do"></a>
La etiqueta que se muestra de esta forma ```beto.cpp``` es el archivo donde se encuentra el to do, ademas hay partes donde alberto ayuda a como hacer las cosas y es lo que esta marcado con el minuto aproximado donde empieza a hablar sobre eso 

- [ ] Register a signal handler for Ctrl+C and kill, and stop the server ```main.cpp```
- [ ] Server debe ser singleton ```main.cpp```
- [ ] Crear los punteros y vectores de punteros a las instancias que componen la cadena de produccion  ```HttpSever.hpp``` esto se hace de la misma forma que en producerCOnsumerTest.hpp
- [ ] Crear instancias de la cadena de produccion ```HttpServer.cpp ```
- [ ] Definir comunicacion entre los elementos de la cadena de producccion, esto se hace de la misma forma que en ProdConsTest.cpp ``` HttpServerApp.cpp```
- [ ] Iniciar los elementos de la cadena de produccion, esto se hace de la misma forma que en ProdConsTest.cpp ``` HttpServerApp.cpp```
- [ ] Hacer llamado al wait to finish tal y como en prodConsTest.cpp
- [ ] Make this method concurrent. Store client connections (sockets) ``` HttpServerApp.cpp```
- [ ] Move following loop to a consumer HttpConnectionHandler class ``` HttpServerApp.cpp```
- [ ] Como hacer HttpConnectionHandler? ``` Video Alberto min 35```
- [ ] Remove this break after parallelizing this method ``` HttpServerApp.cpp```
- [ ] En el codigo de debe cambiar serveFactorization para que logre hacer todas las factorizaciones ``FactWebApp.cpp`` ``` Video Alberto min 45```
- [ ] . . .


# Cosas importantes?
```Log.cpp``` sirve como ejemplo para implementar una clase singelton