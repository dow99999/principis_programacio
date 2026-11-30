/**
Se desea implementar un programa en C++ que funcione como una calculadora
aritmética y geométrica. Al ejecutarse, el programa activará los acentos de la consola
y mostrará por pantalla el siguiente menú:
*********** MI CALCULADORA*********
*********** 1 SUMAR
*********** 2 RESTAR
*********** 3 MULTIPLICAR
*********** 4 DIVIDIR
*********** 5 RESTO DE LA DIVISIÓN ENTERA
*********** 6 RAÍZ CUADRADA
*********** 7 ELEVAR AL CUADRADO
*********** 8 PERÍMETRO DE UN RECTÁNGULO
*********** 9 ÁREA DE UN TRIÁNGULO
*********** 10 LONGITUD DE LA CIRCUNFERENCIA
*********** 11 ÁREA DE UN CÍRCULO
*********** 12 VOLUMEN DE UNA ESFERA
*********** 0 SALIR
INTRODUCE UNA OPCIÓN:
El usuario introducirá el número de la opción deseada y el programa actuará según la
tabla siguiente:
Opción Datos que se solicitan Resultado que se muestra
1 Primer sumando y segundo
sumando
La suma
2 Minuendo y sustraendo La resta
3 Multiplicando y multiplicador El producto
4 Dividendo y divisor El cociente de la división entera
5 Dividendo y divisor El resto de la división entera
6 Un número Su raíz cuadrada
7 Un número Su cuadrado: n · n
8 Base y altura del rectángulo El perímetro: 2 · (base + altura)
9 Base y altura del triángulo El área: (base · altura) / 2
10 Radio La longitud de la circunferencia: 2 · π · r
11 Radio El área del círculo: π · r²
12 Radio El volumen de la esfera: (4/3) · π · r³
0 Ninguno Un mensaje de despedida
Otra Ninguno Un aviso de que la opción no está
contemplada en el menú
Antes de finalizar, el programa hará una pausa para que el usuario pueda leer el
resultado antes de que se cierre la consola.


3. Especificaciones
1. Los datos de las opciones 1 a 7 son números enteros (int). Los datos de las
opciones 8 a 12 (medidas) son números reales (float).
2. Cada operación se implementará en una función independiente con la
siguiente cabecera:
Funciones auxiliares
– void pausa(); Muestra el mensaje “Pulsa una tecla para continuar…” y
espera a que el usuario pulse una tecla.
– void activar_acentos(); Configura la consola para mostrar
correctamente tildes y eñes mediante setlocale(LC_ALL,
"spanish"); (<locale.h>). Se llamará al inicio de main().
Funciones aritméticas
– int sumar(int a, int b);
– int restar(int a, int b);
– int multiplicar(int a, int b);
– int dividir(int a, int b);
– int resto(int a, int b);
– float raizcuadrada(int a);
– int cuadrado(int a);
Funciones geométricas
– float perimetro_rectangulo(float base, float altura);
– float area_triangulo(float base, float altura);
– float longitud_circunferencia(float radio);
– float area_circulo(float radio);
– float volumen_esfera(float radio);
3. El valor de π se definirá como una constante al principio del programa (por
ejemplo, const float PI = 3.14159;).
4. En volumen_esfera, ten en cuenta que en C++ 4/3 es una división entera y vale
1. Utiliza 4.0/3.0.
5. Los prototipos se declararán antes de main() y las definiciones después de
main().
6. La función main() se encargará de mostrar el menú, leer la opción, solicitar los
datos y mostrar el resultado. Las funciones de cálculo no escribirán nada por
pantalla: únicamente devolverán el resultado mediante return.
7. La selección de la opción se realizará con una sentencia switch, que incluirá un
caso default para las opciones no válidas. (MOD: no lo hago, se gestiona en la pedida de datos)
8. La entrada y salida de datos se hará con printf y scanf (<stdio.h>). Los
resultados reales se mostrarán con dos decimales (%.2f). La raíz cuadrada se
calculará con sqrt (<math.h>).
9. El programa realizará una única operación, hará la pausa y finalizará. (MOD: esta en un bucle, mas interesante)
10. El código deberá estar comentado (enunciado en la cabecera, prototipos,
constantes, variables, menú y procesamiento de la opción).
 */


 
/**
 * He estado 1h y 20 minutos para hacer este proyecto. No se han realizado tests.
 * La mayor parte del tiempo se ha gastado en debugar porque setlocale no funcionaba correctamente
 * en mi terminal (powershell, windows 11).
 * 
 * @author Diego Muñoz Jorquera
 */

#include <stdio.h>
#include <math.h>
#include <locale.h>
#include <conio.h>


// Menu
const int SUMAR = 1;
const int RESTA = 2;
const int MULTI = 3;
const int DIVID = 4;
const int RESTO = 5;
const int RAIZC = 6;
const int ELEVC = 7;
const int PERRE = 8;
const int AREAT = 9;
const int LONGC = 10;
const int AREAC = 11;
const int VOLUC = 12;
const int SALIR = 0;

// Valores
const float PI = 3.1416;
















/**
 * Versión funcional en powershell y Windows 11...
 */
void activar_acentos()
{
  setlocale(LC_ALL, ".UTF-8");
  // #include <Windows.h>
  // SetConsoleCP(CP_UTF8);
  // SetConsoleOutputCP(CP_UTF8);
}

/**
 * Procedimiento para pausar el programa, depende de conio.h
 */
void pausa()
{
  printf("Pulsa una tecla para continuar...");
  getch();
}












/**
 * Muestra el menú por pantalla
 */
void mostrar_menu()
{
  printf("*********** MI CALCULADORA*********\n");
  printf("***********  %d SUMAR\n", SUMAR);
  printf("***********  %d RESTAR\n", RESTA);
  printf("***********  %d MULTIPLICAR\n", MULTI);
  printf("***********  %d DIVIDIR\n", DIVID);
  printf("***********  %d RESTO DE LA DIVISIÓN ENTERA\n", RESTO);
  printf("***********  %d RAÍZ CUADRADA\n", RAIZC);
  printf("***********  %d ELEVAR AL CUADRADO\n", ELEVC);
  printf("***********  %d PERÍMETRO DE UN RECTÁNGULO\n", PERRE);
  printf("***********  %d ÁREA DE UN TRIÁNGULO\n", AREAT);
  printf("*********** %d LONGITUD DE LA CIRCUNFERENCIA\n", LONGC);
  printf("*********** %d ÁREA DE UN CÍRCULO\n", AREAC);
  printf("*********** %d VOLUMEN DE UNA ESFERA\n", VOLUC);
  printf("*********** %d SALIR\n", SALIR);
}

/**
 * Esta funcion pide valores numericos hasta que el usuario entre una de las opciones del menu.
 * 
 * @returns la opcion escogida
 */
int pedir_opcion_menu()
{
  int op;
  bool error;
  do
  {
    printf("Entra una opción: ");
    scanf(" %d", &op);

    error = (op < SALIR || op > VOLUC);

    if (error)
      printf("Error: la opción no existe\n");
  } while (op < SALIR || op > VOLUC);

  return op;
}

















/**
 * @param a primer operando
 * @param b segundo operando
 * @returns el resultado de la operacion
 */
int sumar(int a, int b)
{
  return a + b;
}

/**
 * @param a primer operando
 * @param b segundo operando
 * @returns el resultado de la operacion
 */
int restar(int a, int b)
{
  return a - b;
}

/**
 * @param a primer operando
 * @param b segundo operando
 * @returns el resultado de la operacion
 */
int multiplicar(int a, int b)
{
  return a * b;
}

/**
 * @param a primer operando
 * @param b segundo operando
 * @returns el resultado de la operacion
 */
int dividir(int a, int b)
{
  return a / b;
}

/**
 * @param a primer operando
 * @param b segundo operando
 * @returns el resultado de la operacion
 */
int resto(int a, int b)
{
  return a % b;
}

/**
 * @param a el valor del que calcular
 * @returns el resultado de la operacion
 */
float raizcuadrada(int a)
{
  return sqrt(a);
}

/**
 * @param a el valor del que calcular
 * @returns el resultado de la operacion
 */
int cuadrado(int a)
{
  return pow(a, 2);
}


/**
 * @param base el valor de la base
 * @param altura el valor de la altura
 * @returns el resultado de la operacion
 */
float perimetro_rectangulo(float base, float altura)
{
  return base * 2.0 + altura * 2.0;
}

/**
 * @param base el valor de la base
 * @param altura el valor de la altura
 * @returns el resultado de la operacion
 */
float area_triangulo(float base, float altura)
{
  return base * altura / 2.0;
}

/**
 * @param radio el valor del radio
 * @returns el resultado de la operacion
 */
float longitud_circunferencia(float radio)
{
  return PI * radio * 2.0;
}

/**
 * @param radio el valor del radio
 * @returns el resultado de la operacion
 */
float area_circulo(float radio)
{
  return PI * radio * radio;
}

/**
 * @param radio el valor del radio
 * @returns el resultado de la operacion
 */
float volumen_esfera(float radio)
{
  return 4.0 / 3.0 * PI * radio * radio * radio;
}












/**
 * Programa principal
 */
int main()
{
  activar_acentos();

  int op;

  do
  {
    mostrar_menu();

    int v1_i = 0;
    int v2_i = 0;
    float v1_f = 0;
    float v2_f = 0;

    op = pedir_opcion_menu();

    switch (op)
    {
    case SUMAR:
    case RESTA:
    case MULTI:
    case DIVID:
    case RESTO:
      printf("Entra el primer operando entero: ");
      scanf(" %d", &v1_i);
      printf("Entra el segundo operando entero: ");
      scanf(" %d", &v2_i);
      break;

    case PERRE:
    case AREAT:
      printf("Entra la base: ");
      scanf(" %f", &v1_f);
      printf("Entra la altura: ");
      scanf(" %f", &v2_f);
      break;

    case RAIZC:
    case ELEVC:
      printf("Entra un valor entero: ");
      scanf(" %d", &v1_i);
      break;

    case LONGC:
    case AREAC:
    case VOLUC:
      printf("Entra el valor del radio: ");
      scanf(" %f", &v1_f);

      break;
    }

    switch (op)
    {
    case SUMAR:
      v1_i = sumar(v1_i, v2_i);
      printf("Resultado: %d", v1_i);
      break;
    case RESTA:
      v1_i = restar(v1_i, v2_i);
      printf("Resultado: %d", v1_i);
      break;
    case MULTI:
      v1_i = multiplicar(v1_i, v2_i);
      printf("Resultado: %d", v1_i);
      break;
    case DIVID:
      v1_i = dividir(v1_i, v2_i);
      printf("Resultado: %d", v1_i);
      break;
    case RESTO:
      v1_i = resto(v1_i, v2_i);
      printf("Resultado: %d", v1_i);
      break;

    case PERRE:
      v1_f = perimetro_rectangulo(v1_f, v2_f);
      printf("Resultado: %f", v1_f);
      break;
    case AREAT:
      v1_f = area_triangulo(v1_f, v2_f);
      printf("Resultado: %f", v1_f);
      break;

    case RAIZC:
      v1_f = raizcuadrada(v1_i);
      printf("Resultado: %f", v1_f);
      break;
    case ELEVC:
      v1_i = cuadrado(v1_i);
      printf("Resultado: %d", v1_i);
      break;

    case LONGC:
      v1_f = longitud_circunferencia(v1_f);
      printf("Resultado: %f", v1_f);
      break;
    case AREAC:
      v1_f = area_circulo(v1_f);
      printf("Resultado: %f", v1_f);
      break;
    case VOLUC:
      v1_f = volumen_esfera(v1_f);
      printf("Resultado: %f", v1_f);
      break;

    case SALIR:
      continue;
    }
    pausa();
    printf("\n");

  } while (op != SALIR);

  printf("Adiós!!");

  return 0;
}