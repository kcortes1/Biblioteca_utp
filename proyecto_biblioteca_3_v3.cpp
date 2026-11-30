/**
 * @file Codigo_Biblio.c
 * @brief Sistema de prestamos de biblioteca escolar en C99.
 * @author Karen Stephanie Cortes Diaz
 * @author Danna Sofia Lopez Rondon
 * @author Jesus Leonardo Clavo
 * @date 2026-11-29
 * @details Este programa gestiona el catalogo de libros, el registro de lectores
 *          y el control de prestamos y devoluciones de una biblioteca escolar.
 *          Toda la informacion persiste en los archivos de texto separados por
 *          punto y coma: libros.txt, lectores.txt y prestamos.txt.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX 100 /**< Capacidad maxima de registros para libros, lectores y prestamos. */
#define MAX_PRESTAMOS_LECTOR 3

/* Persistencia en archivos de texto */
void cargarLibros(int codLibros[], char titLibros[][100], char autLibros[][100], int totLibros[], int dispLibros[], int *totalLibros);
void guardarLibros(const int codLibros[], const char titLibros[][100], const char autLibros[][100], const int totLibros[], const int dispLibros[], int totalLibros);

void cargarLectores(int codLectores[], char nomLectores[][100], int *totalLectores);
void guardarLectores(const int codLectores[], const char nomLectores[][100], int totalLectores);

void cargarPrestamos(int codPrestamos[], int pCodLector[], int pCodLibro[], char fecPrestamos[][20], char fecLimite[][20], char fecDevolucion[][20], int estPrestamos[], int *totalPrestamos);
void guardarPrestamos(const int codPrestamos[], const int pCodLector[], const int pCodLibro[], const char fecPrestamos[][20], const char fecLimite[][20], const char fecDevolucion[][20], const int estPrestamos[], int totalPrestamos);

/* Menus y operaciones */
void menuPrincipal(int codLibros[], char titLibros[][100], char autLibros[][100], int totLibros[], int dispLibros[], int *totalLibros,
                   int codLectores[], char nomLectores[][100], int *totalLectores,
                   int codPrestamos[], int pCodLector[], int pCodLibro[], char fecPrestamos[][20], char fecLimite[][20], char fecDevolucion[][20], int estPrestamos[], int *totalPrestamos);

void menuLibros(int codLibros[], char titLibros[][100], char autLibros[][100], int totLibros[], int dispLibros[], int *totalLibros);
void menuLectores(int codLectores[], char nomLectores[][100], int *totalLectores);
void menuPrestamos(int codPrestamos[], int pCodLector[], int pCodLibro[], char fecPrestamos[][20], char fecLimite[][20], char fecDevolucion[][20], int estPrestamos[], int *totalPrestamos,
                   const int codLibros[], const char titLibros[][100], const char autLibros[][100], const int totLibros[], int dispLibros[], int totalLibros,
                   const int codLectores[], const char nomLectores[][100], int totalLectores);

void enConstruccion(void);
void esperarCero(void);
int leerEntero(const char *mensaje);
int esSoloLetrasYEspacios(const char *texto);
void leerFechaAAAAMMDD(const char *mensaje, char destino[20]);

void agregar_libro(int codLibros[], char titLibros[][100], char autLibros[][100], int totLibros[], int dispLibros[], int *totalLibros);
void listar_libros(const int codLibros[], const char titLibros[][100], const char autLibros[][100], const int totLibros[], const int dispLibros[], int totalLibros);
void buscar_libro(const int codLibros[], const char titLibros[][100], const char autLibros[][100], const int totLibros[], const int dispLibros[], int totalLibros);

void registrar_lector(int codLectores[], char nomLectores[][100], int *totalLectores);
void listar_lectores(const int codLectores[], const char nomLectores[][100], int totalLectores);

void registrar_prestamo(int codPrestamos[], int pCodLector[], int pCodLibro[], char fecPrestamos[][20], char fecLimite[][20], char fecDevolucion[][20], int estPrestamos[], int *totalPrestamos,
                        const int codLibros[], const char titLibros[][100], const char autLibros[][100], const int totLibros[], int dispLibros[], int totalLibros,
                        const int codLectores[], int totalLectores);
void listar_prestamos(const int codPrestamos[], const int pCodLector[], const int pCodLibro[], const char fecLimite[][20], const int estPrestamos[], int totalPrestamos,
                      const int codLibros[], const char titLibros[][100], int totalLibros,
                      const int codLectores[], const char nomLectores[][100], int totalLectores);
void registrar_devolucion(const int codPrestamos[], const int pCodLibro[], int estPrestamos[], int totalPrestamos,
                          const int codLibros[], const char titLibros[][100], const char autLibros[][100], const int totLibros[], int dispLibros[], int totalLibros,
                          const int pCodLector[], const char fecPrestamos[][20], const char fecLimite[][20], char fecDevolucion[][20]);
void prestamos_por_fecha(const int codPrestamos[], const int pCodLector[], const int pCodLibro[], const char fecPrestamos[][20], const char fecLimite[][20], const int estPrestamos[], int totalPrestamos,
                         const int codLibros[], const char titLibros[][100], int totalLibros,
                         const int codLectores[], const char nomLectores[][100], int totalLectores);

/**
 * @brief Iniciar el sistema cargando los archivos, ejecutando el menu principal y guardando al salir.
 * @return Codigo de estado de finalizacion del programa.
 * @retval 0 El programa finalizo correctamente.
 */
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

    guardarLibros(codigosLibros, titulosLibros, autoresLibros, ejemplaresTotales, ejemplaresDisponibles, totalLibros);
    guardarLectores(codigosLectores, nombresLectores, totalLectores);
    guardarPrestamos(codigosPrestamos, prestamoCodLector, prestamoCodLibro, fechasPrestamos, fechasLimite, fechasDevolucion, estadosPrestamos, totalPrestamos);

    return 0;
}

/* =========================================================================
   PERSISTENCIA EN ARCHIVOS DE TEXTO (.txt)
   ========================================================================= */

/**
 * @brief Cargar los registros de libros desde el archivo libros.txt hacia los arreglos en memoria.
 * @param[out] codLibros Vector donde se almacenan los codigos de los libros leidos.
 * @param[out] titLibros Matriz donde se almacenan los titulos de los libros leidos.
 * @param[out] autLibros Matriz donde se almacenan los autores de los libros leidos.
 * @param[out] totLibros Vector donde se almacenan los ejemplares totales de cada libro.
 * @param[out] dispLibros Vector donde se almacenan los ejemplares disponibles de cada libro.
 * @param[out] totalLibros Puntero al contador de libros cargados (se inicializa en 0).
 * @note Si el archivo libros.txt no existe, la funcion retorna dejando *totalLibros en 0.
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
            if (cod > 0 && tot > 0 && disp >= 0 && disp <= tot) {
                codLibros[*totalLibros] = cod;
                strcpy(titLibros[*totalLibros], tit);
                strcpy(autLibros[*totalLibros], aut);
                totLibros[*totalLibros] = tot;
                dispLibros[*totalLibros] = disp;
                (*totalLibros)++;
            }
        }
    }
    if (ferror(f)) {
        printf("Error al leer libros.txt\n");
    }
    fclose(f);
}

/**
 * @brief Guardar todos los libros registrados en el archivo libros.txt en formato separado por punto y coma.
 * @param[in] codLibros Vector de solo lectura con los codigos de los libros.
 * @param[in] titLibros Matriz de solo lectura con los titulos de los libros.
 * @param[in] autLibros Matriz de solo lectura con los autores de los libros.
 * @param[in] totLibros Vector de solo lectura con los ejemplares totales de cada libro.
 * @param[in] dispLibros Vector de solo lectura con los ejemplares disponibles de cada libro.
 * @param[in] totalLibros Cantidad total de libros a escribir en el archivo.
 * @warning Abre libros.txt en modo "w", lo que sobrescribe por completo el contenido previo del archivo.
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

/**
 * @brief Cargar los registros de lectores desde el archivo lectores.txt hacia los arreglos en memoria.
 * @param[out] codLectores Vector donde se almacenan los codigos de los lectores leidos.
 * @param[out] nomLectores Matriz donde se almacenan los nombres de los lectores leidos.
 * @param[out] totalLectores Puntero al contador de lectores cargados (se inicializa en 0).
 * @note Si el archivo lectores.txt no existe, la funcion retorna dejando *totalLectores en 0.
 */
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

        if (sscanf(linea, "%d;%99[^\n]", &cod, nom) == 2 && cod > 0) {
            codLectores[*totalLectores] = cod;
            strcpy(nomLectores[*totalLectores], nom);
            (*totalLectores)++;
        }
    }
    if (ferror(f)) {
        printf("Error al leer lectores.txt\n");
    }
    fclose(f);
}

/**
 * @brief Guardar todos los lectores registrados en el archivo lectores.txt en formato separado por punto y coma.
 * @param[in] codLectores Vector de solo lectura con los codigos de los lectores.
 * @param[in] nomLectores Matriz de solo lectura con los nombres de los lectores.
 * @param[in] totalLectores Cantidad total de lectores a escribir en el archivo.
 * @warning Abre lectores.txt en modo "w", lo que sobrescribe por completo el contenido previo del archivo.
 */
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

/**
 * @brief Cargar el historial de prestamos desde el archivo prestamos.txt hacia los arreglos en memoria.
 * @param[out] codPrestamos Vector donde se almacenan los codigos de los prestamos leidos.
 * @param[out] pCodLector Vector donde se almacenan los codigos de lector de cada prestamo.
 * @param[out] pCodLibro Vector donde se almacenan los codigos de libro de cada prestamo.
 * @param[out] fecPrestamos Matriz donde se almacenan las fechas de prestamo (AAAAMMDD).
 * @param[out] fecLimite Matriz donde se almacenan las fechas limite de devolucion (AAAAMMDD).
 * @param[out] fecDevolucion Matriz donde se almacenan las fechas reales de devolucion (AAAAMMDD).
 * @param[out] estPrestamos Vector donde se almacenan los estados (0 = Pendiente, 1 = Devuelto).
 * @param[out] totalPrestamos Puntero al contador de prestamos cargados (se inicializa en 0).
 * @note Solo se cargan lineas cuyo estado sea valido (0 o 1). Si prestamos.txt no existe, retorna en 0.
 */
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

        if (sscanf(linea, "%d;%d;%d;%19[^;];%19[^;];%19[^;];%d", &codP, &codLec, &codLib, fecP, fecL, fecD, &est) == 7) {
            if (codP > 0 && codLec > 0 && codLib > 0 && (est == 0 || est == 1)) {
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
    if (ferror(f)) {
        printf("Error al leer prestamos.txt\n");
    }
    fclose(f);
}

/**
 * @brief Guardar todos los prestamos registrados en el archivo prestamos.txt.
 * @param[in] codPrestamos Vector de solo lectura con los codigos de los prestamos.
 * @param[in] pCodLector Vector de solo lectura con los codigos de lector de cada prestamo.
 * @param[in] pCodLibro Vector de solo lectura con los codigos de libro de cada prestamo.
 * @param[in] fecPrestamos Matriz de solo lectura con las fechas de prestamo.
 * @param[in] fecLimite Matriz de solo lectura con las fechas limite de devolucion.
 * @param[in] fecDevolucion Matriz de solo lectura con las fechas reales de devolucion.
 * @param[in] estPrestamos Vector de solo lectura con los estados (0 = Pendiente, 1 = Devuelto).
 * @param[in] totalPrestamos Cantidad total de prestamos a escribir en el archivo.
 * @warning Abre prestamos.txt en modo "w", lo que sobrescribe por completo el contenido previo del archivo.
 */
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

/**
 * @brief Solicitar y validar la lectura de un numero entero desde la entrada estandar.
 * @param[in] mensaje Cadena de texto que se muestra al usuario antes de leer.
 * @return El numero entero valido ingresado por el usuario.
 * @note Limpia el bufer de entrada despues de leer el entero para evitar conflictos con fgets.
 */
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

/**
 * @brief Verificar que una cadena no este vacia y contenga solo letras o espacios.
 * @param[in] texto Cadena de caracteres a validar.
 * @return 1 si es valida, 0 en caso contrario.
 * @retval 1 La cadena contiene al menos una letra y solo letras o espacios.
 * @retval 0 La cadena esta vacia o contiene caracteres distintos de letras y espacios.
 */
int esSoloLetrasYEspacios(const char *texto) {
    int i;
    int len = (int)strlen(texto);
    int tieneLetra = 0;

    if (len == 0) {
        return 0;
    }

    for (i = 0; i < len; i++) {
        char c = texto[i];
        int esMinuscula = (c >= 'a' && c <= 'z');
        int esMayuscula = (c >= 'A' && c <= 'Z');
        if (esMinuscula || esMayuscula) {
            tieneLetra = 1;
        } else if (c != ' ') {
            return 0;
        }
    }

    return tieneLetra;
}

/**
 * @brief Solicitar y validar una fecha numerica de exactamente 8 digitos en formato AAAAMMDD.
 * @param[in] mensaje Cadena de texto que se muestra al usuario para pedir la fecha.
 * @param[out] destino Arreglo de caracteres donde se copia la fecha validada de 8 digitos.
 */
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

/**
 * @brief Mostrar un aviso temporal para opciones pendientes de desarrollo.
 * @note Detiene la pantalla hasta que el usuario presione una tecla.
 */
void enConstruccion(void) {
    printf("\nOpcion en construccion: llega en la entrega final.\n\n");
    system("pause");
}

/**
 * @brief Pausar la ejecucion hasta que el usuario digite el valor 0.
 */
void esperarCero(void) {
    int volver;
    do {
        volver = leerEntero("\nEscribe 0 para volver al menu... ");
        if (volver != 0) {
            printf("Entrada invalida.");
        }
    } while (volver != 0);
}

/**
 * @brief Mostrar el menu principal y redirigir a los modulos de libros, lectores o prestamos.
 * @param[in,out] codLibros Vector con los codigos de los libros.
 * @param[in,out] titLibros Matriz con los titulos de los libros.
 * @param[in,out] autLibros Matriz con los autores de los libros.
 * @param[in,out] totLibros Vector con los ejemplares totales por libro.
 * @param[in,out] dispLibros Vector con los ejemplares disponibles por libro.
 * @param[in,out] totalLibros Puntero al total de libros registrados.
 * @param[in,out] codLectores Vector con los codigos de los lectores.
 * @param[in,out] nomLectores Matriz con los nombres de los lectores.
 * @param[in,out] totalLectores Puntero al total de lectores registrados.
 * @param[in,out] codPrestamos Vector con los codigos de los prestamos.
 * @param[in,out] pCodLector Vector con el codigo de lector de cada prestamo.
 * @param[in,out] pCodLibro Vector con el codigo de libro de cada prestamo.
 * @param[in,out] fecPrestamos Matriz con las fechas de prestamo.
 * @param[in,out] fecLimite Matriz con las fechas limite de devolucion.
 * @param[in,out] fecDevolucion Matriz con las fechas de devolucion real.
 * @param[in,out] estPrestamos Vector con el estado de cada prestamo (0 = Pendiente, 1 = Devuelto).
 * @param[in,out] totalPrestamos Puntero al total de prestamos registrados.
 */
void menuPrincipal(int codLibros[], char titLibros[][100], char autLibros[][100], int totLibros[], int dispLibros[], int *totalLibros,
                   int codLectores[], char nomLectores[][100], int *totalLectores,
                   int codPrestamos[], int pCodLector[], int pCodLibro[], char fecPrestamos[][20], char fecLimite[][20], char fecDevolucion[][20], int estPrestamos[], int *totalPrestamos) {
    int opcion;
    do {
        system("cls");
        printf("||-------------Menu Principal-------------||\n\n");
        printf("    1. Libros\n");
        printf("    2. Lectores\n");
        printf("    3. Prestamos\n");
        printf("    4. Salida\n");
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

/**
 * @brief Mostrar el submenu de libros y ejecutar la opcion elegida por el usuario.
 * @param[in,out] codLibros Vector con los codigos de los libros.
 * @param[in,out] titLibros Matriz con los titulos de los libros.
 * @param[in,out] autLibros Matriz con los autores de los libros.
 * @param[in,out] totLibros Vector con los ejemplares totales por libro.
 * @param[in,out] dispLibros Vector con los ejemplares disponibles por libro.
 * @param[in,out] totalLibros Puntero al total de libros registrados.
 */
void menuLibros(int codLibros[], char titLibros[][100], char autLibros[][100], int totLibros[], int dispLibros[], int *totalLibros) {
    int opcion;
    do {
        system("cls");
        printf("||-------------Menu Libros-------------||\n\n");
        printf("    1. Agregar Libro\n");
        printf("    2. Buscar libro por titulo\n");
        printf("    3. Listado de libros\n");
        printf("    4. Volver al Menu Principal\n");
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

/**
 * @brief Registrar un nuevo libro validando codigo positivo unico, titulo y autor con letras y guardar en libros.txt.
 * @param[in,out] codLibros Vector donde se agrega el codigo del nuevo libro.
 * @param[in,out] titLibros Matriz donde se agrega el titulo del nuevo libro.
 * @param[in,out] autLibros Matriz donde se agrega el autor del nuevo libro.
 * @param[in,out] totLibros Vector donde se registra la cantidad total de ejemplares.
 * @param[in,out] dispLibros Vector donde se inicializan los ejemplares disponibles.
 * @param[in,out] totalLibros Puntero al contador de libros, incrementado en 1 al finalizar.
 * @pre *totalLibros debe ser menor que MAX.
 * @note Valida que el codigo y los ejemplares sean mayores a 0, que el titulo y autor solo tengan
 *       letras y espacios, y guarda automaticamente los cambios en el archivo al registrar.
 */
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

    do {
        codigo = leerEntero("Ingrese el codigo del libro:\n");
        if (codigo <= 0) {
            printf("Error. El codigo debe ser un numero mayor a 0.\n");
        }
    } while (codigo <= 0);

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

    do {
        printf("Ingrese el titulo:\n");
        fgets(titulo, sizeof(titulo), stdin);
        titulo[strcspn(titulo, "\r\n")] = '\0';
        if (!esSoloLetrasYEspacios(titulo)) {
            printf("Error. Ingrese un titulo valido usando solamente letras y espacios.\n");
        }
    } while (!esSoloLetrasYEspacios(titulo));

    do {
        printf("Ingrese el autor:\n");
        fgets(autor, sizeof(autor), stdin);
        autor[strcspn(autor, "\r\n")] = '\0';
        if (!esSoloLetrasYEspacios(autor)) {
            printf("Error. Ingrese un autor valido usando solamente letras y espacios.\n");
        }
    } while (!esSoloLetrasYEspacios(autor));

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
 * @brief Mostrar en pantalla el catalogo completo de libros registrados.
 * @param[in] codLibros Vector de solo lectura con los codigos de los libros.
 * @param[in] titLibros Matriz de solo lectura con los titulos de los libros.
 * @param[in] autLibros Matriz de solo lectura con los autores de los libros.
 * @param[in] totLibros Vector de solo lectura con los ejemplares totales por libro.
 * @param[in] dispLibros Vector de solo lectura con los ejemplares disponibles por libro.
 * @param[in] totalLibros Cantidad total de libros guardados en el sistema.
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
 * @brief Buscar y mostrar los libros cuyo titulo contenga una subcadena ingresada por el usuario.
 * @param[in] codLibros Vector de solo lectura con los codigos de los libros.
 * @param[in] titLibros Matriz de solo lectura con los titulos de los libros.
 * @param[in] autLibros Matriz de solo lectura con los autores de los libros.
 * @param[in] totLibros Vector de solo lectura con los ejemplares totales por libro.
 * @param[in] dispLibros Vector de solo lectura con los ejemplares disponibles por libro.
 * @param[in] totalLibros Cantidad total de libros guardados en el sistema.
 * @note La busqueda distingue entre mayusculas y minusculas al utilizar strstr.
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

/**
 * @brief Mostrar el submenu de lectores y ejecutar la opcion elegida por el usuario.
 * @param[in,out] codLectores Vector con los codigos de los lectores.
 * @param[in,out] nomLectores Matriz con los nombres de los lectores.
 * @param[in,out] totalLectores Puntero al total de lectores registrados.
 */
void menuLectores(int codLectores[], char nomLectores[][100], int *totalLectores) {
    int opcion;
    do {
        system("cls");
        printf("||-------------Menu Lectores-------------||\n\n");
        printf("    1. Registrar lector\n");
        printf("    2. Listado de lectores\n");
        printf("    3. Volver al Menu Principal\n");
        printf("||---------------------------------------||\n");
        opcion = leerEntero("Seleccione una opcion: ");

        switch (opcion) {
            case 1:
                registrar_lector(codLectores, nomLectores, totalLectores);
                break;
            case 2:
                listar_lectores(codLectores, nomLectores, *totalLectores);
                break;
            case 3:
                break;
            default:
                printf("\nOpcion no valida. Intente de nuevo.\n");
                system("pause");
        }
    } while (opcion != 3);
}

/**
 * @brief Registrar un nuevo lector validando codigo positivo unico, formato de nombre y guardar en lectores.txt.
 * @param[in,out] codLectores Vector donde se agrega el codigo del nuevo lector.
 * @param[in,out] nomLectores Matriz donde se agrega el nombre completo del lector.
 * @param[in,out] totalLectores Puntero al contador de lectores, incrementado en 1 al finalizar.
 * @pre *totalLectores debe ser menor que MAX.
 * @warning El nombre solo admite letras minusculas ('a'-'z') y espacios, con un maximo de 99 caracteres.
 * @note Guarda automaticamente el archivo lectores.txt tras completar el registro.
 */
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

    do {
        codigo = leerEntero("Ingrese el codigo del lector:\n");
        if (codigo <= 0) {
            printf("Error. El codigo debe ser un numero mayor a 0.\n");
        }
    } while (codigo <= 0);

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

/**
 * @brief Mostrar en pantalla el listado completo de lectores registrados con su nombre y codigo.
 * @param[in] codLectores Vector de solo lectura con los codigos de los lectores.
 * @param[in] nomLectores Matriz de solo lectura con los nombres de los lectores.
 * @param[in] totalLectores Cantidad total de lectores registrados en el sistema.
 */
void listar_lectores(const int codLectores[], const char nomLectores[][100], int totalLectores) {
    int i;

    system("cls");
    printf("||-----------Listado de Lectores-----------||\n\n");

    if (totalLectores == 0) {
        printf("No hay lectores registrados.\n");
    } else {
        for (i = 0; i < totalLectores; i++) {
            printf("Lector #%d\n", i + 1);
            printf("Nombre del lector: %s\n", nomLectores[i]);
            printf("Codigo del lector: %d\n", codLectores[i]);
            printf("-----------------------------------------\n");
        }
    }

    esperarCero();
}

/**
 * @brief Mostrar el submenu de prestamos y redirigir a registro, consulta o devolucion.
 * @param[in,out] codPrestamos Vector con los codigos de los prestamos.
 * @param[in,out] pCodLector Vector con los codigos de lector de cada prestamo.
 * @param[in,out] pCodLibro Vector con los codigos de libro de cada prestamo.
 * @param[in,out] fecPrestamos Matriz con las fechas de prestamo.
 * @param[in,out] fecLimite Matriz con las fechas limite de devolucion.
 * @param[in,out] fecDevolucion Matriz con las fechas reales de devolucion.
 * @param[in,out] estPrestamos Vector con el estado de cada prestamo (0 = Pendiente, 1 = Devuelto).
 * @param[in,out] totalPrestamos Puntero al total de prestamos registrados.
 * @param[in] codLibros Vector de solo lectura con los codigos de los libros.
 * @param[in] titLibros Matriz de solo lectura con los titulos de los libros.
 * @param[in] autLibros Matriz de solo lectura con los autores de los libros.
 * @param[in] totLibros Vector de solo lectura con los ejemplares totales por libro.
 * @param[in,out] dispLibros Vector con los ejemplares disponibles por libro.
 * @param[in] totalLibros Cantidad total de libros registrados.
 * @param[in] codLectores Vector de solo lectura con los codigos de los lectores.
 * @param[in] nomLectores Matriz de solo lectura con los nombres de los lectores.
 * @param[in] totalLectores Cantidad total de lectores registrados.
 */
void menuPrestamos(int codPrestamos[], int pCodLector[], int pCodLibro[], char fecPrestamos[][20], char fecLimite[][20], char fecDevolucion[][20], int estPrestamos[], int *totalPrestamos,
                   const int codLibros[], const char titLibros[][100], const char autLibros[][100], const int totLibros[], int dispLibros[], int totalLibros,
                   const int codLectores[], const char nomLectores[][100], int totalLectores) {
    int opcion;
    do {
        system("cls");
        printf("||-------------Menu Prestamos-------------||\n\n");
        printf("    1. Registrar Prestamo\n");
        printf("    2. Listado de prestamos\n");
        printf("    3. Registrar devolucion\n");
        printf("    4. Listado de prestamos por fecha\n");
        printf("    5. Volver al Menu Principal\n");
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

/**
 * @brief Registrar un nuevo prestamo, descontar un ejemplar disponible y guardar en archivos.
 * @param[in,out] codPrestamos Vector donde se almacena el codigo autogenerado del prestamo.
 * @param[in,out] pCodLector Vector donde se almacena el codigo del lector solicitante.
 * @param[in,out] pCodLibro Vector donde se almacena el codigo del libro prestado.
 * @param[in,out] fecPrestamos Matriz donde se guarda la fecha actual (AAAAMMDD).
 * @param[in,out] fecLimite Matriz donde se guarda la fecha limite (+10 dias, AAAAMMDD).
 * @param[in,out] fecDevolucion Matriz donde se inicializa la fecha de devolucion en "00000000".
 * @param[in,out] estPrestamos Vector donde se registra el estado inicial (0 = Pendiente).
 * @param[in,out] totalPrestamos Puntero al contador de prestamos, incrementado en 1 al finalizar.
 * @param[in] codLibros Vector de solo lectura con los codigos de los libros.
 * @param[in] titLibros Matriz de solo lectura con los titulos de los libros.
 * @param[in] autLibros Matriz de solo lectura con los autores de los libros.
 * @param[in] totLibros Vector de solo lectura con los ejemplares totales por libro.
 * @param[in,out] dispLibros Vector de ejemplares disponibles; se decrementa en 1 para el libro prestado.
 * @param[in] totalLibros Cantidad total de libros registrados.
 * @param[in] codLectores Vector de solo lectura con los codigos de los lectores.
 * @param[in] totalLectores Cantidad total de lectores registrados.
 * @pre *totalPrestamos debe ser menor que MAX; tanto el lector como el libro deben existir
 *      y el libro debe contar con al menos 1 ejemplar disponible.
 * @note Asigna el codigo de prestamo de forma consecutiva y actualiza prestamos.txt y libros.txt.
 */
void registrar_prestamo(int codPrestamos[], int pCodLector[], int pCodLibro[], char fecPrestamos[][20], char fecLimite[][20], char fecDevolucion[][20], int estPrestamos[], int *totalPrestamos,
                        const int codLibros[], const char titLibros[][100], const char autLibros[][100], const int totLibros[], int dispLibros[], int totalLibros,
                        const int codLectores[], int totalLectores) {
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

    int prestamosActivos = 0;
    for (i = 0; i < *totalPrestamos; i++) {
        if (pCodLector[i] == codLector && estPrestamos[i] == 0) {
            prestamosActivos++;
        }
    }

    if (prestamosActivos >= MAX_PRESTAMOS_LECTOR) {
        printf("\nError: El lector ya alcanzo el limite de %d prestamos simultaneos.\n", MAX_PRESTAMOS_LECTOR);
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

    time_t t = time(NULL);
    struct tm tmActual = *localtime(&t);
    sprintf(fechaActual, "%04d%02d%02d", tmActual.tm_year + 1900, tmActual.tm_mon + 1, tmActual.tm_mday);

    t += 10 * 24 * 60 * 60;
    struct tm tmLim = *localtime(&t);
    sprintf(fechaLim, "%04d%02d%02d", tmLim.tm_year + 1900, tmLim.tm_mon + 1, tmLim.tm_mday);

    dispLibros[posLibro]--;

    codPrestamos[*totalPrestamos] = codPrestamo;
    pCodLector[*totalPrestamos] = codLector;
    pCodLibro[*totalPrestamos] = codLibro;
    strcpy(fecPrestamos[*totalPrestamos], fechaActual);
    strcpy(fecLimite[*totalPrestamos], fechaLim);
    strcpy(fecDevolucion[*totalPrestamos], "00000000");
    estPrestamos[*totalPrestamos] = 0;
    (*totalPrestamos)++;

    guardarPrestamos(codPrestamos, pCodLector, pCodLibro, fecPrestamos, fecLimite, fecDevolucion, estPrestamos, *totalPrestamos);
    guardarLibros(codLibros, titLibros, autLibros, totLibros, dispLibros, totalLibros);

    printf("\nSe ha registrado el prestamo #%d con exito.\n", codPrestamo);
    printf("Fecha de prestamo: %s | Fecha limite de devolucion: %s\n", fechaActual, fechaLim);
    esperarCero();
}

/**
 * @brief Mostrar en pantalla el listado completo de prestamos con titulo del libro y nombre del lector.
 * @param[in] codPrestamos Vector de solo lectura con los codigos de los prestamos.
 * @param[in] pCodLector Vector de solo lectura con los codigos de lector de cada prestamo.
 * @param[in] pCodLibro Vector de solo lectura con los codigos de libro de cada prestamo.
 * @param[in] fecLimite Matriz de solo lectura con las fechas limite de devolucion.
 * @param[in] estPrestamos Vector de solo lectura con los estados (0 = Pendiente, 1 = Devuelto).
 * @param[in] totalPrestamos Cantidad total de prestamos registrados.
 * @param[in] codLibros Vector de solo lectura con los codigos de los libros.
 * @param[in] titLibros Matriz de solo lectura con los titulos de los libros.
 * @param[in] totalLibros Cantidad total de libros registrados.
 * @param[in] codLectores Vector de solo lectura con los codigos de los lectores.
 * @param[in] nomLectores Matriz de solo lectura con los nombres de los lectores.
 * @param[in] totalLectores Cantidad total de lectores registrados.
 */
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

            printf("Codigo del prestamo: %d\n", codPrestamos[i]);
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

/**
 * @brief Registrar la devolucion de un prestamo pendiente, reponer inventario y guardar cambios.
 * @param[in] codPrestamos Vector de solo lectura con los codigos de los prestamos.
 * @param[in] pCodLibro Vector de solo lectura con los codigos de libro de cada prestamo.
 * @param[in,out] estPrestamos Vector de estados; cambia de 0 (Pendiente) a 1 (Devuelto).
 * @param[in] totalPrestamos Cantidad total de prestamos registrados.
 * @param[in] codLibros Vector de solo lectura con los codigos de los libros.
 * @param[in] titLibros Matriz de solo lectura con los titulos de los libros.
 * @param[in] autLibros Matriz de solo lectura con los autores de los libros.
 * @param[in] totLibros Vector de solo lectura con los ejemplares totales por libro.
 * @param[in,out] dispLibros Vector de ejemplares disponibles; se incrementa en 1 para el libro devuelto.
 * @param[in] totalLibros Cantidad total de libros registrados.
 * @param[in] pCodLector Vector de solo lectura con los codigos de lector de cada prestamo.
 * @param[in] fecPrestamos Matriz de solo lectura con las fechas de prestamo.
 * @param[in] fecLimite Matriz de solo lectura con las fechas limite de devolucion.
 * @param[in,out] fecDevolucion Matriz donde se registra la fecha real de devolucion (AAAAMMDD).
 * @note Si el prestamo ya estaba marcado como devuelto, informa al usuario y no altera el inventario.
 *       Actualiza automaticamente prestamos.txt y libros.txt tras registrar la devolucion.
 */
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

/**
 * @brief Filtrar y mostrar en pantalla todos los prestamos realizados en una fecha especifica.
 * @param[in] codPrestamos Vector de solo lectura con los codigos de los prestamos.
 * @param[in] pCodLector Vector de solo lectura con los codigos de lector de cada prestamo.
 * @param[in] pCodLibro Vector de solo lectura con los codigos de libro de cada prestamo.
 * @param[in] fecPrestamos Matriz de solo lectura con las fechas de prestamo (AAAAMMDD).
 * @param[in] fecLimite Matriz de solo lectura con las fechas limite de devolucion.
 * @param[in] estPrestamos Vector de solo lectura con los estados (0 = Pendiente, 1 = Devuelto).
 * @param[in] totalPrestamos Cantidad total de prestamos registrados.
 * @param[in] codLibros Vector de solo lectura con los codigos de los libros.
 * @param[in] titLibros Matriz de solo lectura con los titulos de los libros.
 * @param[in] totalLibros Cantidad total de libros registrados.
 * @param[in] codLectores Vector de solo lectura con los codigos de los lectores.
 * @param[in] nomLectores Matriz de solo lectura con los nombres de los lectores.
 * @param[in] totalLectores Cantidad total de lectores registrados.
 */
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

            printf("Codigo del prestamo: %d\n", codPrestamos[i]);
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