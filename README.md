UNIVERsIDAD TECNOLOGICA DE SANTIAGO, UTESA
SISTEMA CORPORATIVO





COMPILADORES

PRESENTADO A:

IVAN MENDOZA

PRESENTADO POR:

Felix cabrera           1-21-2371


Santiago, República Dominicana






ANALIZADOR LÉXICO CON FLEX Y GTK
1. DESCRIPCIÓN DEL PROYECTO
Este proyecto implementa un Analizador Léxico utilizando FLEX para el reconocimiento de tokens y GTK 3 para la interfaz gráfica a aplicación permite ingresar código fuente en un área de texto y visualizar los tokens detectados en una tabla que muestra el tipo de token, el lexema y el número de línea.
2. ANÁLISIS LÉXICO
El análisis léxico es la primera fase de un compilador. Su función es leer el código fuente carácter por carácter y agruparlos en unidades llamadas tokens. Cada token representa una categoría léxica como palabra reservada, identificador, número, operador o símbolo.
3. LENGUAJE UTILIZADO PARA LAS PRUEBAS
El analizador reconoce un mini lenguaje basado en C que incluye:
Palabras reservadas: int, float, void, if, else, while, for, return.
Identificadores: patrón [a-zA-Z_][a-zA-Z0-9_]*.
Números enteros y flotantes.
Strings entre comillas dobles.
Operadores: ==, !=, <=, >=, =, <, >, +, -, *, /.
Símbolos: ; , ( ) { }.
Comentarios de línea con // .
4. FUNCIONAMIENTO DEL AUTÓMATA
Flex convierte las expresiones regulares definidas en el archivo lexer.l en un Autómata Finito Determinista (DFA). Conceptualmente, el autómata parte de un estado inicial y transita a distintos estados según el carácter leído. Si se detecta una letra, pasa al estado de identificador; si se detecta un número, pasa al estado numérico; si se detecta una comilla, pasa al estado de cadena; si se detecta un símbolo u operador, acepta el token correspondiente.



5. INTERFAZ GRÁFICA
La aplicación fue desarrollada con GTK y contiene un área de texto para ingresar el código, un botón para ejecutar el análisis y una tabla donde se muestran los tokens generados. La aplicación no utiliza consola para la interacción con el usuario.
6. COMPILACIÓN
Para compilar el proyecto en MSYS2 se utilizan los siguientes comandos:

mingw32-make clean
mingw32-make

Luego se ejecuta el archivo lexer_gui.exe.
7. EJEMPLO DE PRUEBA
int suma(int a, int b) {
  // comentario de linea
  float x = 12.50;
  int y = 100;
  if (a >= b) {
    return a + b;
  } else {
    return a - b;
  }
}
8. CONCLUSIÓN
El proyecto demuestra el funcionamiento de un analizador léxico utilizando FLEX, así como la implementación de una interfaz gráfica en GTK. Se logra la identificación correcta de tokens y la visualización estructurada de los resultados.
