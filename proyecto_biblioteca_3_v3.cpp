/**
 * @file Codigo Biblio.txt
 * @brief Sistema de prestamos de biblioteca escolar en C99.
 * @author Karen Stephanie Cortes Diaz, Danna Sofia Lopez Rondon, Jesus Leonardo Clavo (@jesus)
 * @date 2026-11-29
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX 100

/*persistencia en archivos de texto */
void cargarLibros(int codLibros[], char titLibros[][100], char autLibros[][100], int totLibros[], int dispLibros[], int *totalLibros);
void guardarLibros(const int codLibros[], const char titLibros[][100], const char autLibros[][100], const int totLibros[], const int dispLibros[], int totalLibros);

void cargarLectores(int codLectores[], char nomLectores[][100], int *totalLectores);
void guardarLectores(const int codLectores[], const char nomLectores[][100], int totalLectores);

void cargarPrestamos(int codPrestamos[], int pCodLector[], int pCodLibro[], char fecPrestamos[][20], char fecLimite[][20], char fecDevolucion[][20], int estPrestamos[], int *totalPrestamos);
void guardarPrestamos(const int codPrestamos[], const int pCodLector[], const int pCodLibro[], const char fecPrestamos[][20], const char fecLimite[][20], const char fecDevolucion[][20], const int estPrestamos[], int totalPrestamos);

/*menus y operaciones */
void menuPrincipal(int codLibros[], char titLibros[][100], char autLibros[][100], int totLibros[], int dispLibros[], int *totalLibros,
 int codLectores[], char nomLectores[][100], int *totalLectores,
 int codPrestamos[], int pCodLector[], int pCodLibro[], char fecPrestamos[][20], char fecLimite[][20], char fecDevolucion[][20], int estPrestamos[], int *totalPrestamos);

void menuLibros(int codLibros[], char titLibros[][100], char autLibros[][100], int totLibros[], int dispLibros[], int *totalLibros);
void menuLectores(int codLectores[], char nomLectores[][100], int *totalLectores);
void menuPrestamos(int codPrestamos[], int pCodLector[], int pCodLibro[], char fecPrestamos[][20], char fecLimite[][20], char fecDevolucion[][20], int estPrestamos[], int *totalPrestamos,
 int codLibros[], char titLibros[][100], char autLibros[][100], int totLibros[], int dispLibros[], int totalLibros,
 int codLectores[], char nomLectores[][100], int totalLectores);

void enConstruccion(void);
void esperarCero(void);
int leerEntero(const char *mensaje);
void leerFechaAAAAMMDD(const char *mensaje, char destino[20]);

void agregar_libro(int codLibros[], char titLibros[][100], char autLibros[][100], int totLibros[], int dispLibros[], int *totalLibros);
/*listar y buscar libros */
void listar_libros(const int codLibros[], const char titLibros[][100], const char autLibros[][100], const int totLibros[], const int dispLibros[], int totalLibros);
void buscar_libro(const int codLibros[], const char titLibros[][100], const char autLibros[][100], const int totLibros[], const int dispLibros[], int totalLibros);

void registrar_lector(int codLectores[], char nomLectores[][100], int *totalLectores);

void registrar_prestamo(int codPrestamos[], int pCodLector[], int pCodLibro[], char fecPrestamos[][20], char fecLimite[][20], char fecDevolucion[][20], int estPrestamos[], int *totalPrestamos,
 int codLibros[], char titLibros[][100], char autLibros[][100], int totLibros[], int dispLibros[], int totalLibros,
 int codLectores[], int totalLectores);
void listar_prestamos(const int codPrestamos[], const int pCodLector[], const int pCodLibro[], const char fecLimite[][20], const int estPrestamos[], int totalPrestamos,
 const int codLibros[], const char titLibros[][100], int totalLibros,
 const int codLectores[], const char nomLectores[][100], int totalLectores);
void registrar_devolucion(const int codPrestamos[], const int pCodLibro[], int estPrestamos[], int totalPrestamos,
 const int codLibros[], const char titLibros[][100], const char autLibros[][100], const int totLibros[], int dispLibros[], int totalLibros,
 const int pCodLector[], const char fecPrestamos[][20], const char fecLimite[][20], char fecDevolucion[][20]);
void prestamos_por_fecha(const int codPrestamos[], const int pCodLector[], const int pCodLibro[], const char fecPrestamos[][20], const char fecLimite[][20], const int estPrestamos[], int totalPrestamos,
 const int codLibros[], const char titLibros[][100], int totalLibros,
 const int codLectores[], const char nomLectores[][100], int totalLectores);

int main(void) {
 int codigosLibros[MAX];
 char titulosLibros[MAX][100];
 char autoresLibros[MAX][100];
 int ejemplaresTotales[MAX];
 int ejemplaresDisponibles[MAX];
 int totalLibros = 0;

 int codigosLectores[MAX];
 char nombresLectores[MAX][100];
 int totalLectores = 0;

 int codigosPrestamos[MAX];
 int prestamoCodLector[MAX];
 int prestamoCodLibro[MAX];
 char fechasPrestamos[MAX][20];
 char fechasLimite[MAX][20];
 char fechasDevolucion[MAX][20];
 int estadosPrestamos[MAX]; // 0 = Pendiente, 1 = Devuelto
 int totalPrestamos = 0;

 cargarLibros(codigosLibros, titulosLibros, autoresLibros, ejemplaresTotales, ejemplaresDisponibles, &totalLibros);
 cargarLectores(codigosLectores, nombresLectores, &totalLectores);
 cargarPrestamos(codigosPrestamos, prestamoCodLector, prestamoCodLibro, fechasPrestamos, fechasLimite, fechasDevolucion, estadosPrestamos, &totalPrestamos);

 menuPrincipal(codigosLibros, titulosLibros, autoresLibros, ejemplaresTotales, ejemplaresDisponibles, &totalLibros,
 codigosLectores, nombresLectores, &totalLectores,
 codigosPrestamos, prestamoCodLector, prestamoCodLibro, fechasPrestamos, fechasLimite, fechasDevolucion, estadosPrestamos, &totalPrestamos);

 /*guardado final al salir del programa (@jesus: guardo los libros al cerrar por si acaso) */
 guardarLibros(codigosLibros, titulosLibros, autoresLibros, ejemplaresTotales, ejemplaresDisponibles, totalLibros);
 guardarLectores(codigosLectores, nombresLectores, totalLectores);
 guardarPrestamos(codigosPrestamos, prestamoCodLector, prestamoCodLibro, fechasPrestamos, fechasLimite, fechasDevolucion, estadosPrestamos, totalPrestamos);

 return 0;
}

/* =========================================================================
 PERSISTENCIA EN ARCHIVOS DE TEXTO (.txt)
 ========================================================================= */

/**
 * @brief Carga los libros desde libros.txt al iniciar (@jesus).
 * @param codLibros [out] Codigos de libros cargados.
 * @param titLibros [out] Titulos de libros cargados.
 * @param autLibros [out] Autores de libros cargados.
 * @param totLibros [out] Ejemplares totales cargados.
 * @param dispLibros [out] Ejemplares disponibles cargados.
 * @param totalLibros [in,out] Cantidad de libros cargados.
 */
void cargarLibros(int codLibros[], char titLibros[][100], char autLibros[][100], int totLibros[], int dispLibros[], int *totalLibros) {
 FILE *f = fopen("libros.txt", "r");
 char linea[300];
 int cod, tot, disp;
 char tit[100], aut[100];

 *totalLibros = 0;
 if (f == NULL) return;

 while (fgets(linea, sizeof(linea), f) != NULL && *totalLibros < MAX) {
 linea[strcspn(linea, "\r\n")] = '\0';
 if (strlen(linea) == 0) continue;

 if (sscanf(linea, "%d;%99[^;];%99[^;];%d;%d", &cod, tit, aut, &tot, &disp) == 5) {
 if (tot > 0 && disp >= 0 && disp <= tot) {
 codLibros[*totalLibros] = cod;
 strcpy(titLibros[*totalLibros], tit);
 strcpy(autLibros[*totalLibros], aut);
 totLibros[*totalLibros] = tot;
 dispLibros[*totalLibros] = disp;
 (*totalLibros)++;
 }
 }
 }
 /*comprobar error de lectura (@jesus: reviso si fallo algo al leer libros.txt) */
 if (ferror(f)) {
 printf("Error al leer libros.txt\n");
 }
 fclose(f);
}

/**
 * @brief Guarda los libros en libros.txt (@jesus).
 * @param codLibros [in] Codigos de libros.
 * @param titLibros [in] Titulos de libros.
 * @param autLibros [in] Autores de libros.
 * @param totLibros [in] Ejemplares totales.
 * @param dispLibros [in] Ejemplares disponibles.
 * @param totalLibros [in] Cantidad de libros a guardar.
 */
void guardarLibros(const int codLibros[], const char titLibros[][100], const char autLibros[][100], const int totLibros[], const int dispLibros[], int totalLibros) {
 FILE *f = fopen("libros.txt", "w");
 int i;
 if (f == NULL) {
 printf("Error al guardar en libros.txt\n");
 return;
 }
 for (i = 0; i < totalLibros; i++) {
 fprintf(f, "%d;%s;%s;%d;%d\n", codLibros[i], titLibros[i], autLibros[i], totLibros[i], dispLibros[i]);
 }
 fclose(f);
}

void cargarLectores(int codLectores[], char nomLectores[][100], int *totalLectores) {
 FILE *f = fopen("lectores.txt", "r");
 char linea[200];
 int cod;
 char nom[100];

 *totalLectores = 0;
 if (f == NULL) return;

 while (fgets(linea, sizeof(linea), f) != NULL && *totalLectores < MAX) {
 linea[strcspn(linea, "\r\n")] = '\0';
 if (strlen(linea) == 0) continue;

 if (sscanf(linea, "%d;%99[^\n]", &cod, nom) == 2) {
 codLectores[*totalLectores] = cod;
 strcpy(nomLectores[*totalLectores], nom);
 (*totalLectores)++;
 }
 }
 /*comprobar error de lectura */
 if (ferror(f)) {
 printf("Error al leer lectores.txt\n");
 }
 fclose(f);
}

void guardarLectores(const int codLectores[], const char nomLectores[][100], int totalLectores) {
 FILE *f = fopen("lectores.txt", "w");
 int i;
 if (f == NULL) {
 printf("Error al guardar en lectores.txt\n");
 return;
 }
 for (i = 0; i < totalLectores; i++) {
 fprintf(f, "%d;%s\n", codLectores[i], nomLectores[i]);
 }
 fclose(f);
}

void cargarPrestamos(int codPrestamos[], int pCodLector[], int pCodLibro[], char fecPrestamos[][20], char fecLimite[][20], char fecDevolucion[][20], int estPrestamos[], int *totalPrestamos) {
 FILE *f = fopen("prestamos.txt", "r");
 char linea[250];
 int codP, codLec, codLib, est;
 char fecP[20], fecL[20], fecD[20];

 *totalPrestamos = 0;
 if (f == NULL) return;

 while (fgets(linea, sizeof(linea), f) != NULL && *totalPrestamos < MAX) {
 linea[strcspn(linea, "\r\n")] = '\0';
 if (strlen(linea) == 0) continue;

 /*Orden de datos esperados: codPrestamo;codLector;codLibro;fechaPrestamo;fechaLimite;fechaDevolucion;estado */
 if (sscanf(linea, "%d;%d;%d;%19[^;];%19[^;];%19[^;];%d", &codP, &codLec, &codLib, fecP, fecL, fecD, &est) == 7) {
 if (est == 0 || est == 1) {
 codPrestamos[*totalPrestamos] = codP;
 pCodLector[*totalPrestamos] = codLec;
 pCodLibro[*totalPrestamos] = codLib;
 strcpy(fecPrestamos[*totalPrestamos], fecP);
 strcpy(fecLimite[*totalPrestamos], fecL);
 strcpy(fecDevolucion[*totalPrestamos], fecD);
 estPrestamos[*totalPrestamos] = est;
 (*totalPrestamos)++;
 }
 }
 }
 /*comprobar error de lectura */
 if (ferror(f)) {
 printf("Error al leer prestamos.txt\n");
 }
 fclose(f);
}

void guardarPrestamos(const int codPrestamos[], const int pCodLector[], const int pCodLibro[], const char fecPrestamos[][20], const char fecLimite[][20], const char fecDevolucion[][20], const int estPrestamos[], int totalPrestamos) {
 FILE *f = fopen("prestamos.txt", "w");
 int i;
 if (f == NULL) {
 printf("Error al guardar en prestamos.txt\n");
 return;
 }
 for (i = 0; i < totalPrestamos; i++) {
 fprintf(f, "%d;%d;%d;%s;%s;%s;%d\n",
 codPrestamos[i], pCodLector[i], pCodLibro[i],
 fecPrestamos[i], fecLimite[i], fecDevolucion[i], estPrestamos[i]);
 }
 fclose(f);
}

/* =========================================================================
 UTILIDADES Y MENUS
 ========================================================================= */

int leerEntero(const char *mensaje) {
 int valor;
 printf("%s", mensaje);
 while (scanf("%d", &valor) != 1) {
 while (getchar() != '\n');
 printf("Error. Ingrese solamente numeros: ");
 }
 while (getchar() != '\n');
 return valor;
}

void leerFechaAAAAMMDD(const char *mensaje, char destino[20]) {
 char buffer[50];
 int i, valido;

 do {
 valido = 1;
 printf("%s", mensaje);
 fgets(buffer, sizeof(buffer), stdin);
 buffer[strcspn(buffer, "\r\n")] = '\0';

 if (strlen(buffer) != 8) {
 valido = 0;
 } else {
 for (i = 0; i < 8; i++) {
 if (buffer[i] < '0' || buffer[i] > '9') {
 valido = 0;
 break;
 }
 }
 }

 if (!valido) {
 printf("Error. Ingrese una fecha valida de 8 digitos (AAAAMMDD).\n");
 }
 } while (!valido);

 strcpy(destino, buffer);
}

void enConstruccion(void) {
 printf("\nOpcion en construccion: llega en la entrega final.\n\n");
 system("pause"); 
}

void esperarCero(void) {
 int volver;
 do {
 volver = leerEntero("\nEscribe 0 para volver al menu... ");
 if (volver != 0) {
 printf("Entrada invalida.");
 }
 } while (volver != 0);
}

void menuPrincipal(int codLibros[], char titLibros[][100], char autLibros[][100], int totLibros[], int dispLibros[], int *totalLibros,
 int codLectores[], char nomLectores[][100], int *totalLectores,
 int codPrestamos[], int pCodLector[], int pCodLibro[], char fecPrestamos[][20], char fecLimite[][20], char fecDevolucion[][20], int estPrestamos[], int *totalPrestamos) {
 int opcion;
 do {
 system("cls");
 printf("||-------------Menu Principal-------------||\n\n");
 printf(" 1. Libros\n");
 printf(" 2. Lectores\n");
 printf(" 3. Prestamos\n");
 printf(" 4. Salida\n");
 printf("||----------------------------------------||\n");
 opcion = leerEntero("Seleccione una opcion: ");

 switch (opcion) {
 case 1:
 menuLibros(codLibros, titLibros, autLibros, totLibros, dispLibros, totalLibros);
 break;
 case 2:
 menuLectores(codLectores, nomLectores, totalLectores);
 break;
 case 3:
 menuPrestamos(codPrestamos, pCodLector, pCodLibro, fecPrestamos, fecLimite, fecDevolucion, estPrestamos, totalPrestamos,
 codLibros, titLibros, autLibros, totLibros, dispLibros, *totalLibros,
 codLectores, nomLectores, *totalLectores);
 break;
 case 4:
 printf("\nSaliendo del sistema...\n");
 break;
 default:
 printf("\nOpcion no valida. Intente de nuevo.\n");
 system("pause");
 }
 } while (opcion != 4);
}

void menuLibros(int codLibros[], char titLibros[][100], char autLibros[][100], int totLibros[], int dispLibros[], int *totalLibros) {
 int opcion;
 do {
 system("cls");
 printf("||-------------Menu Libros-------------||\n\n");
 printf(" 1. Agregar Libro\n");
 printf(" 2. Buscar libro por titulo\n");
 printf(" 3. Listado de libros\n");
 printf(" 4. Volver al Menu Principal\n");
 printf("||-------------------------------------||\n");
 opcion = leerEntero("Seleccione una opcion: ");

 switch (opcion) {
 case 1:
 agregar_libro(codLibros, titLibros, autLibros, totLibros, dispLibros, totalLibros);
 break;
 case 2:
 
buscar_libro(codLibros, titLibros, autLibros, totLibros, dispLibros, *totalLibros);
 break;
 case 3:
 
listar_libros(codLibros, titLibros, autLibros, totLibros, dispLibros, *totalLibros);
 break;
 case 4:
 break;
 default:
 printf("\nOpcion no valida. Intente de nuevo.\n");
 system("pause");
 }
 } while (opcion != 4);
}

void agregar_libro(int codLibros[], char titLibros[][100], char autLibros[][100], int totLibros[], int dispLibros[], int *totalLibros) {
 int codigo, ejemplares;
 char titulo[100];
 char autor[100];
 int i, repetido;

 system("cls");
 printf("||-----------Agregar Libro-----------||\n\n");

 if (*totalLibros >= MAX) {
 printf("Error: Capacidad maxima de libros alcanzada.\n");
 esperarCero();
 return;
 }

 codigo = leerEntero("Ingrese el codigo del libro:\n");

 repetido = 0;
 for (i = 0; i < *totalLibros; i++) {
 if (codLibros[i] == codigo) {
 repetido = 1;
 break;
 }
 }

 if (repetido) {
 printf("Error: Ese codigo ya existe en el sistema. Intente con otro.\n");
 esperarCero();
 return;
 }

 /*Para validar que titulo y autor no contengan ';' (@jesus: evito punto y coma para no danar libros.txt) */
 do {
 printf("Ingrese el titulo:\n");
 fgets(titulo, sizeof(titulo), stdin);
 titulo[strcspn(titulo, "\r\n")] = '\0';
 if (strchr(titulo, ';') != NULL) {
 printf("Error. No use el caracter ';'.\n");
 }
 } while (strchr(titulo, ';') != NULL);

 do {
 printf("Ingrese el autor:\n");
 fgets(autor, sizeof(autor), stdin);
 autor[strcspn(autor, "\r\n")] = '\0';
 if (strchr(autor, ';') != NULL) {
 printf("Error. No use el caracter ';'.\n");
 }
 } while (strchr(autor, ';') != NULL);

 do {
 ejemplares = leerEntero("Ingrese la cantidad de ejemplares totales:\n");
 if (ejemplares <= 0) {
 printf("Error. Debe ser mayor a 0.\n");
 }
 } while (ejemplares <= 0);

 codLibros[*totalLibros] = codigo;
 strcpy(titLibros[*totalLibros], titulo);
 strcpy(autLibros[*totalLibros], autor);
 totLibros[*totalLibros] = ejemplares;
 dispLibros[*totalLibros] = ejemplares;
 (*totalLibros)++;

 guardarLibros(codLibros, titLibros, autLibros, totLibros, dispLibros, *totalLibros);

 printf("\nLibro registrado con exito.\n");
 esperarCero();
}

/**
 * @brief Muestra los libros registrados (@jesus).
 * @param codLibros [in] Codigos de libros.
 * @param titLibros [in] Titulos de libros.
 * @param autLibros [in] Autores de libros.
 * @param totLibros [in] Ejemplares totales por libro.
 * @param dispLibros [in] Ejemplares disponibles por libro.
 * @param totalLibros [in] Cantidad de libros guardados.
 */
void listar_libros(const int codLibros[], const char titLibros[][100], const char autLibros[][100], const int totLibros[], const int dispLibros[], int totalLibros) {
 int i;

 system("cls");
 printf("||-----------Listado de Libros-----------||\n\n");

 if (totalLibros == 0) {
 printf("No hay libros registrados en el sistema.\n");
 } else {
 for (i = 0; i < totalLibros; i++) {
 printf("Codigo: %d | Titulo: %s | Autor: %s | Disponibles: %d/%d\n",
 codLibros[i], titLibros[i], autLibros[i],
 dispLibros[i], totLibros[i]);
 printf("--------------------------------------------------\n");
 }
 }

 esperarCero();
}

/**
 * @brief Busca libros que coincidan con el texto del titulo (@jesus).
 * @param codLibros [in] Codigos de libros.
 * @param titLibros [in] Titulos de libros.
 * @param autLibros [in] Autores de libros.
 * @param totLibros [in] Ejemplares totales por libro.
 * @param dispLibros [in] Ejemplares disponibles por libro.
 * @param totalLibros [in] Cantidad de libros guardados.
 */
void buscar_libro(const int codLibros[], const char titLibros[][100], const char autLibros[][100], const int totLibros[], const int dispLibros[], int totalLibros) {
 char busqueda[100];
 int i, encontrados = 0;

 system("cls");
 printf("||-----------Buscar Libro por Titulo-----------||\n\n");

 printf("Ingrese texto a buscar (o parte del titulo):\n");
 fgets(busqueda, sizeof(busqueda), stdin);
 busqueda[strcspn(busqueda, "\r\n")] = '\0';

 printf("\n--- RESULTADOS DE LA BUSQUEDA ---\n");
 for (i = 0; i < totalLibros; i++) {
 if (strstr(titLibros[i], busqueda) != NULL) {
 printf("Codigo: %d | Titulo: %s | Autor: %s | Disponibles: %d/%d\n",
 codLibros[i], titLibros[i], autLibros[i],
 dispLibros[i], totLibros[i]);
 encontrados++;
 }
 }

 if (encontrados == 0) {
 printf("No se encontraron libros que coincidan con \"%s\".\n", busqueda);
 } else {
 printf("\nSe encontraron %d coincidencias.\n", encontrados);
 }

 esperarCero();
}

void menuLectores(int codLectores[], char nomLectores[][100], int *totalLectores) {
 int opcion;
 do {
 system("cls");
 printf("||-------------Menu Lectores-------------||\n\n");
 printf(" 1. Registrar lector\n");
 printf(" 2. Listado de lectores\n");
 printf(" 3. Volver al Menu Principal\n");
 printf("||---------------------------------------||\n");
 opcion = leerEntero("Seleccione una opcion: ");

 switch (opcion) {
 case 1:
 registrar_lector(codLectores, nomLectores, totalLectores);
 break;
 case 2:
 enConstruccion();
 break;
 case 3:
 break;
 default:
 printf("\nOpcion no valida. Intente de nuevo.\n");
 system("pause");
 }
 } while (opcion != 3);
}

void registrar_lector(int codLectores[], char nomLectores[][100], int *totalLectores) {
 int codigo;
 char lector[100];
 char c;
 int i, valido, repetido, excedido;

 system("cls");
 printf("||-----------Registrar Lector-----------||\n\n");

 if (*totalLectores >= MAX) {
 printf("Error: Capacidad maxima de lectores alcanzada.\n");
 esperarCero();
 return;
 }

 codigo = leerEntero("Ingrese el codigo del lector:\n");

 repetido = 0;
 for (i = 0; i < *totalLectores; i++) {
 if (codLectores[i] == codigo) {
 repetido = 1;
 break;
 }
 }

 if (repetido) {
 printf("Error: Ese codigo de lector ya esta registrado en el sistema.\n");
 esperarCero();
 return;
 }

 do {
 valido = 1;
 excedido = 0;
 i = 0;

 printf("Ingrese el nombre y apellidos (en minuscula, max 99 caracteres):\n");

 while (1) {
 scanf("%c", &c);

 if (c == '\n') {
 break;
 }

 if (i < 99) {
 if ((c < 'a' || c > 'z') && c != ' ') {
 valido = 0;
 }
 lector[i] = c;
 i++;
 } else {
 excedido = 1;
 }
 }

 lector[i] = '\0';

 if (excedido) {
 printf("Error. El nombre supera el limite maximo de 99 caracteres.\n");
 } else if (valido == 0 || i == 0) {
 printf("Error. Ingrese solamente letras minusculas y espacios.\n");
 }

 } while (excedido || valido == 0 || i == 0);

 codLectores[*totalLectores] = codigo;
 strcpy(nomLectores[*totalLectores], lector);
 (*totalLectores)++;

 guardarLectores(codLectores, nomLectores, *totalLectores);

 printf("\nSe ha registrado el lector con exito.\n");
 esperarCero();
}

void menuPrestamos(int codPrestamos[], int pCodLector[], int pCodLibro[], char fecPrestamos[][20], char fecLimite[][20], char fecDevolucion[][20], int estPrestamos[], int *totalPrestamos,
 int codLibros[], char titLibros[][100], char autLibros[][100], int totLibros[], int dispLibros[], int totalLibros,
 int codLectores[], char nomLectores[][100], int totalLectores) {
 int opcion;
 do {
 system("cls");
 printf("||-------------Menu Prestamos-------------||\n\n");
 printf(" 1. Registrar Prestamo\n");
 printf(" 2. Listado de prestamos\n");
 printf(" 3. Registrar devolucion\n");
 printf(" 4. Listado de prestamos por fecha\n");
 printf(" 5. Volver al Menu Principal\n");
 printf("||----------------------------------------||\n");
 opcion = leerEntero("Seleccione una opcion: ");

 switch (opcion) {
 case 1:
 registrar_prestamo(codPrestamos, pCodLector, pCodLibro, fecPrestamos, fecLimite, fecDevolucion, estPrestamos, totalPrestamos,
 codLibros, titLibros, autLibros, totLibros, dispLibros, totalLibros, codLectores, totalLectores); 
break;
 case 2:
 listar_prestamos(codPrestamos, pCodLector, pCodLibro, fecLimite, estPrestamos, *totalPrestamos,
 codLibros, titLibros, totalLibros, codLectores, nomLectores, totalLectores);
 break;
 case 3:
 registrar_devolucion(codPrestamos, pCodLibro, estPrestamos, *totalPrestamos,
 codLibros, titLibros, autLibros, totLibros, dispLibros, totalLibros,
 pCodLector, fecPrestamos, fecLimite, fecDevolucion);
 break;
 case 4:
 prestamos_por_fecha(codPrestamos, pCodLector, pCodLibro, fecPrestamos, fecLimite, estPrestamos, *totalPrestamos,
 codLibros, titLibros, totalLibros, codLectores, nomLectores, totalLectores);
 break;
 case 5:
 break;
 default:
 printf("\nOpcion no valida. Intente de nuevo.\n");
 system("pause");
 }
 } while (opcion != 5);
}

void registrar_prestamo(int codPrestamos[], int pCodLector[], int pCodLibro[], char fecPrestamos[][20], char fecLimite[][20], char fecDevolucion[][20], int estPrestamos[], int *totalPrestamos,
 int codLibros[], char titLibros[][100], char autLibros[][100], int totLibros[], int dispLibros[], int totalLibros,
 int codLectores[], int totalLectores) {
 int codPrestamo, codLector, codLibro;
 int i, posLibro = -1, posLector = -1;
 char fechaActual[20], fechaLim[20];

 system("cls");
 printf("||----------Registrar Prestamo----------||\n\n");

 if (*totalPrestamos >= MAX) {
 printf("Error: Capacidad maxima de prestamos alcanzada.\n");
 esperarCero();
 return;
 }

 codPrestamo = (*totalPrestamos == 0) ? 1 : (codPrestamos[*totalPrestamos - 1] + 1);
 printf("Codigo de prestamo asignado automaticamente: %d\n\n", codPrestamo);

 codLector = leerEntero("Ingrese el codigo del lector:\n");

 for (i = 0; i < totalLectores; i++) {
 if (codLectores[i] == codLector) {
 posLector = i;
 break;
 }
 }

 if (posLector == -1) {
 printf("\nError: El codigo del lector no existe en el sistema.\n");
 esperarCero();
 return;
 }

 codLibro = leerEntero("Ingrese el codigo del libro:\n");

 for (i = 0; i < totalLibros; i++) {
 if (codLibros[i] == codLibro) {
 posLibro = i;
 break;
 }
 }

 if (posLibro == -1) {
 printf("\nError: El codigo del libro no existe en el sistema.\n");
 esperarCero();
 return;
 }

 if (dispLibros[posLibro] <= 0) {
 printf("\nError: No hay ejemplares disponibles de este libro.\n");
 esperarCero();
 return;
 }

 /* Fecha actual en formato AAAAMMDD y fecha limite (+10 dias) */
 time_t t = time(NULL);
 struct tm tmActual = *localtime(&t);
 sprintf(fechaActual, "%04d%02d%02d", tmActual.tm_year + 1900, tmActual.tm_mon + 1, tmActual.tm_mday);

 t += 10 * 24 * 60 * 60; //se Suman 10 dias para la fecha limite de devolucion
 struct tm tmLim = *localtime(&t);
 sprintf(fechaLim, "%04d%02d%02d", tmLim.tm_year + 1900, tmLim.tm_mon + 1, tmLim.tm_mday);

 dispLibros[posLibro]--;

 codPrestamos[*totalPrestamos] = codPrestamo;
 pCodLector[*totalPrestamos] = codLector;
 pCodLibro[*totalPrestamos] = codLibro;
 strcpy(fecPrestamos[*totalPrestamos], fechaActual);
 strcpy(fecLimite[*totalPrestamos], fechaLim);
 strcpy(fecDevolucion[*totalPrestamos], "00000000"); // Aun no devuelto
 estPrestamos[*totalPrestamos] = 0; // Pendiente
 (*totalPrestamos)++;

 guardarPrestamos(codPrestamos, pCodLector, pCodLibro, fecPrestamos, fecLimite, fecDevolucion, estPrestamos, *totalPrestamos);
 guardarLibros(codLibros, titLibros, autLibros, totLibros, dispLibros, totalLibros);

 printf("\nSe ha registrado el prestamo #%d con exito.\n", codPrestamo);
 printf("Fecha de prestamo: %s | Fecha limite de devolucion: %s\n", fechaActual, fechaLim);
 esperarCero();
}

/* =========================================================================
 PANTALLA 1: LISTADO DE PRESTAMOS
 ========================================================================= */
void listar_prestamos(const int codPrestamos[], const int pCodLector[], const int pCodLibro[], const char fecLimite[][20], const int estPrestamos[], int totalPrestamos,
 const int codLibros[], const char titLibros[][100], int totalLibros,
 const int codLectores[], const char nomLectores[][100], int totalLectores) {
 int i, j;

 system("cls");
 printf("||------------- Listado de prestamos -------------||\n");

 if (totalPrestamos == 0) {
 printf("No hay prestamos registrados en el sistema.\n");
 } else {
 for (i = 0; i < totalPrestamos; i++) {
 char nombreLector[100] = "Desconocido";
 char tituloLibro[100] = "Desconocido";

 for (j = 0; j < totalLectores; j++) {
 if (codLectores[j] == pCodLector[i]) {
 strcpy(nombreLector, nomLectores[j]);
 break;
 }
 }

 for (j = 0; j < totalLibros; j++) {
 if (codLibros[j] == pCodLibro[i]) {
 strcpy(tituloLibro, titLibros[j]);
 break;
 }
 }

 printf("Codigo del prestamos: %d\n", codPrestamos[i]);
 printf("Titulo del libro: %s\n", tituloLibro);
 printf("Nombre del lector: %s\n", nombreLector);
 printf("Fecha limite de devolucion: %s\n", fecLimite[i]);
 printf("Estado: %s\n", estPrestamos[i] == 0 ? "Pendiente" : "Devuelto");

 if (i < totalPrestamos - 1) {
 printf("\n");
 }
 }
 }

 printf("||------------------------------------------------||\n");
 esperarCero();
}

/* =========================================================================
 PANTALLA 2: REGISTRAR DEVOLUCION 
========================================================================= */
void registrar_devolucion(const int codPrestamos[], const int pCodLibro[], int estPrestamos[], int totalPrestamos,
 const int codLibros[], const char titLibros[][100], const char autLibros[][100], const int totLibros[], int dispLibros[], int totalLibros,
 const int pCodLector[], const char fecPrestamos[][20], const char fecLimite[][20], char fecDevolucion[][20]) {
 int codBuscado, i, posPrestamo = -1;
 char fechaDev[20];

 system("cls");
 printf("||------------ Registrar devolucion --------------||\n");

 if (totalPrestamos == 0) {
 printf("No hay prestamos registrados en el sistema.\n");
 printf("||------------------------------------------------||\n");
 esperarCero();
 return;
 }

 codBuscado = leerEntero("Ingrese codigo del prestamos: ");

 for (i = 0; i < totalPrestamos; i++) {
 if (codPrestamos[i] == codBuscado) {
 posPrestamo = i;
 break;
 }
 }

 if (posPrestamo == -1) {
 printf("Error: No se encontro ningun prestamo con ese codigo.\n");
 printf("||------------------------------------------------||\n");
 esperarCero();
 return;
 }

 if (estPrestamos[posPrestamo] == 1) {
 printf("Aviso: Este prestamo ya fue devuelto anteriormente (Fecha: %s).\n", fecDevolucion[posPrestamo]);
 printf("||------------------------------------------------||\n");
 esperarCero();
 return;
 }

 leerFechaAAAAMMDD("Ingrese fecha de la devolucion: ", fechaDev);

 estPrestamos[posPrestamo] = 1;
 strcpy(fecDevolucion[posPrestamo], fechaDev);

 for (i = 0; i < totalLibros; i++) {
 if (codLibros[i] == pCodLibro[posPrestamo]) {
 dispLibros[i]++;
 break;
 }
 }

 guardarPrestamos(codPrestamos, pCodLector, pCodLibro, fecPrestamos, fecLimite, fecDevolucion, estPrestamos, totalPrestamos);
 guardarLibros(codLibros, titLibros, autLibros, totLibros, dispLibros, totalLibros);

 printf("Se ha registrado la devolucion con exito.\n");

 int volver;
 do {
 volver = leerEntero("Escribe 0 para volver al menu... ");
 if (volver != 0) {
 printf("Entrada invalida.\n");
 }
 } while (volver != 0);

 printf("||------------------------------------------------||\n");
}

/* =========================================================================
 PANTALLA 3: LISTADO DE PRESTAMOS POR FECHA
 ========================================================================= */
void prestamos_por_fecha(const int codPrestamos[], const int pCodLector[], const int pCodLibro[], const char fecPrestamos[][20], const char fecLimite[][20], const int estPrestamos[], int totalPrestamos,
 const int codLibros[], const char titLibros[][100], int totalLibros,
 const int codLectores[], const char nomLectores[][100], int totalLectores) {
 char fechaBuscada[20];
 int i, j, encontrados = 0;

 system("cls");
 printf("||------------ Listado de prestamos por fecha ------------||\n\n");

 leerFechaAAAAMMDD("Ingrese la fecha: ", fechaBuscada);

 for (i = 0; i < totalPrestamos; i++) {
 if (strcmp(fecPrestamos[i], fechaBuscada) == 0) {
 char nombreLector[100] = "Desconocido";
 char tituloLibro[100] = "Desconocido";

 for (j = 0; j < totalLectores; j++) {
 if (codLectores[j] == pCodLector[i]) {
 strcpy(nombreLector, nomLectores[j]);
 break;
 }
 }

 for (j = 0; j < totalLibros; j++) {
 if (codLibros[j] == pCodLibro[i]) {
 strcpy(tituloLibro, titLibros[j]);
 break;
 }
 }

 if (encontrados > 0) {
 printf("\n");
 }

 printf("Codigo del prestamos: %d\n", codPrestamos[i]);
 printf("Titulo del libro: %s\n", tituloLibro);
 printf("Nombre del lector: %s\n", nombreLector);
 printf("Fecha limite de devolucion: %s\n", fecLimite[i]);
 printf("Estado: %s\n", estPrestamos[i] == 0 ? "Pendiente" : "Devuelto");
 encontrados++;
 }
 }

 if (encontrados == 0) {
 printf("No se encontraron prestamos registrados en esa fecha.\n");
 }

 printf("||--------------------------------------------------------||\n");
 esperarCero();
}