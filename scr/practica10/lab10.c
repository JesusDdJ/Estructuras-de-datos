#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "../captura/captura.h"
#include "../Estructuras/hash/hashtable.h"
#include "../Estructuras/arbol/arbol.h"
#include "../Estructuras/nodos/nodoarbol.h"

#include "Libro.h"

//>mingw32-make -C scr\captura
//>mingw32-make -C scr\Estructuras\arbol
//>mingw32-make -C scr\Estructuras\hash
//>mingw32-make -C scr\practica10
//>bin\practica10.exe

// PROTOTIPOS
// Funciones de búsqueda
Arbol buscar(HashTable *table, Libro libro, int tipo);
Arbol buscarRango(HashTable *tabla, int tipo);
// Funciones de hashing (folding)
int hashISBN(void *dato);
int hashTitulo(void *dato);
int hashTituloInicial(void *dato);
int hashAutor(void *dato);
int hashAutorTitulo(void *dato);
int hashFecha(void *dato);
int folding(char* cadena);
char minuscula(char caracter);
// Función de impresión
void imprimir(void* dato);
// Funciones de comparación
int compararISBN(void *datoA, void *datoB);
int compararTitulo(void *datoA, void *datoB);
int compararAutor(void *datoA, void *datoB);
int compararFecha(void *datoA, void *datoB);
int compararCadenas(char *datoA, char *datoB);
// Eliminación
void eliminarLibroISBN(
    HashTable *tablaI, 
    HashTable *tablaT, 
    HashTable *tablaIT, 
    HashTable *tablaA, 
    HashTable *tablaAT, 
    HashTable *tablaF
);
void eliminarClave(HashTable* hashtable, void *dato);
float factorCarga(HashTable *tabla);
HashTable rehacertabla(HashTable *tabla, int tam);
void remapeo(HashTable *tabla);

int main(void)
{
	//VARIABLE PARA MANEJAR INDICES
    int i;
	//PUNTERO QUE ALMACENA LA REFERENCIA DEL INICIO DE LOS DATOS
    Libro *libros,libro;
    libros = obtener_libros();
	
	HashTable tablaI = inicializarHashTable(84, &imprimir, &compararISBN);
	HashTable tablaT = inicializarHashTable(84, &imprimir, &compararTitulo);
	HashTable tablaIT = inicializarHashTable(84,&imprimir, &compararTitulo);
	HashTable tablaA = inicializarHashTable(84, &imprimir, &compararAutor);
	HashTable tablaAT = inicializarHashTable(84, &imprimir, &compararAutor);
	HashTable tablaF = inicializarHashTable(84, &imprimir, &compararFecha);
	// ASIGNAR FUNCIONES DE FOLDING (hash)
	tablaI.folding = hashISBN;
	tablaT.folding = hashTitulo;
	tablaIT.folding = hashTituloInicial;
	tablaA.folding = hashAutor;
	tablaAT.folding = hashAutorTitulo;
	tablaF.folding = hashFecha;
    
    for(i = 0 ; i < CANT_LIBROS ; i++)
    {
        printf("\n ");
        imprimirLibro(&libros[i]);
		//AGREGAR A TABLAS
		//TABLA ISBN
		insertarClave(&tablaI,&libros[i]);
		//TABLA TITULO
		insertarClave(&tablaT,&libros[i]);
		//TABLA INICIAL TITULO
		insertarClave(&tablaIT,&libros[i]);
		//TABLA AUTOR	
		insertarClave(&tablaA,&libros[i]);
		//TABLA AUTOR TITULO
		insertarClave(&tablaAT, &libros[i]);
		//TABLA FECHAS
		insertarClave(&tablaF,&libros[i]);
    }
	
	//MENU DE BUSQUEDAS
	int opcion,opc,ciclo = 0;
	Libro temp;
	
	Arbol arbol;
	
	while(ciclo != 1)
	{
		printf("\n[1]MOSTRAR POR ISBN");
		printf("\n[2]MOSTRAR POR TITULO");
		printf("\n[3]MOSTRAR POR AUTOR");
		printf("\n[4]MOSTRAR POR FECHA");
		printf("\n[5]AGREGAR LIBRO");
		printf("\n[6]ELIMINAR POR ISBN");
		printf("\n[7]SALIR");
		inputEntero("\nCapturar opcion:",&opcion);
		
		switch(opcion)
		{
			case 1:
				inputCadena("Captura ISBN:",temp.isbn,20);
				arbol = buscar(&tablaI,temp,1);	
				if(arbol.raiz != NULL)
					imprimirOrden(arbol,2);
				arbol = inicializarArbol();
				break;
			case 2:
				printf("\n[1]En base a un titulo");
				printf("\n[2]En rango");
				inputEntero("\nCapturar opcion:",&opc);
				
				switch(opc)
				{
					case 1:
						inputCadena("Captura titulo:",temp.titulo,45);
						arbol = buscar(&tablaT,temp,2);
						break;
					case 2:
						arbol = buscarRango(&tablaIT,2);
						break;
				}
				if(arbol.raiz != NULL)
					imprimirOrden(arbol,2);
				arbol = inicializarArbol();
				break;
			case 3:
				printf("\n[1]En base a un autor");
				printf("\n[2]En rango");
				inputEntero("\nCapturar opcion:",&opc);
				
				switch(opc)
				{
					case 1:
						inputCadena("Captura nombre:",temp.autor,30);
						arbol = buscar(&tablaA,temp,3);
						break;
					case 2:
						arbol = buscarRango(&tablaAT,3);
						break;
				}
				if(arbol.raiz != NULL)
					imprimirOrden(arbol,2);
				arbol = inicializarArbol();
				break;
			case 4:
				printf("\n[1]En base a una fecha");
				printf("\n[2]En rango");
				inputEntero("\nCapturar opcion:",&opc);
				
				switch(opc)
				{
					case 1:
						inputEntero("Captura fecha:",&temp.fecha);
						arbol = buscar(&tablaF,temp,4);
						break;
					case 2:
						arbol = buscarRango(&tablaF,4);
						break;
				}
				if(arbol.raiz != NULL)
					imprimirOrden(arbol,2);
				arbol = inicializarArbol();
				break;
			case 5:
				// Captura de datos del libro
				inputCadena("Captura ISBN:", libro.isbn, 20);
				inputCadena("Captura Titulo:", libro.titulo, 45);
				inputCadena("Captura Autor:", libro.autor, 30);
				inputEntero("Captura Fecha:", &libro.fecha);
				inputEntero("Captura Disponibilidad:", &libro.disponible);
				Libro *nuevoLibro = malloc(sizeof(Libro));
				*nuevoLibro = libro;  // copia todos los campos
				// Insertar en todas las tablas hash
				insertarClave(&tablaI, nuevoLibro);
				insertarClave(&tablaT, nuevoLibro);
				insertarClave(&tablaIT, nuevoLibro);  
				insertarClave(&tablaA, nuevoLibro);
				insertarClave(&tablaAT, nuevoLibro);   
				insertarClave(&tablaF, nuevoLibro);
				// Aplicar remapeo 
				remapeo(&tablaI);
				remapeo(&tablaT);
				remapeo(&tablaIT);
				remapeo(&tablaA);
				remapeo(&tablaAT);
				remapeo(&tablaF);
				break;
			case 6:
				eliminarLibroISBN(&tablaI, &tablaT, &tablaIT, &tablaA, &tablaAT, &tablaF);
				break;
			case 7:
				ciclo = 1;
				break;
			default:
				break;
		}
	}	
	
    printf("\n\n FIN DE PROGRAMA \n");
    return 0;
}

float factorCarga(HashTable *tabla) 
{
    if (!tabla|| tabla->tam == 0) return 0;
    return ((float)tabla->cant / tabla->tam) * 100.0;
}

HashTable rehacertabla(HashTable *tabla, int tam) 
{
    // Guardar la tabla vieja
    void **oldtabla = tabla->tabla;
    int oldtam = tabla->tam;

    // Crear nueva tabla
	HashTable table = inicializarHashTable(tam,tabla->imprimir,tabla->comparar);
	table.folding = tabla->folding;

    // Reinsertar los elementos
    for (int i = 0; i < oldtam; i++) 
	{
        if (oldtabla[i] != NULL) 
		{
            insertarClave(&table, oldtabla[i]);
        }
    }

    // Liberar la tabla vieja
    free(oldtabla);
	
	return table;
}

void remapeo(HashTable *tabla) 
{
    float carga = factorCarga(tabla);

    if (carga > 60.0) 
	{
        // Aumentar tamaño
        int nuevoTam = (int)(tabla->cant / 0.6) + 1;
        *tabla = rehacertabla(tabla, nuevoTam);
    } 
	else if (carga < 30.0 && tabla->tam > 1) 
	{
        // Disminuir tamaño
        int nuevoTam = (int)(tabla->cant / 0.6) + 1;
        *tabla = rehacertabla(tabla, nuevoTam);
    }
}

Arbol buscar(HashTable *table, Libro libro,int tipo)
{
	Arbol arbol = inicializarArbol();
	if(tipo == 1)
		arbol.comparar = &compararISBN;
	else if(tipo == 2)
		arbol.comparar = &compararTitulo;
	else if(tipo == 3)
		arbol.comparar = &compararAutor;
	else 
		arbol.comparar = &compararFecha;
	arbol.imprimir = &imprimir;
	arbol = buscarClaveA(table,arbol,&libro);
	return arbol;
	/*
	if(arbol.raiz != NULL) 
	{
		imprimirArbol(arbol);
	}
	else
	{
		printf("\nNo se encontraron libros\n");
	}*/
}
Arbol buscarRango(HashTable *tabla,int tipo)
{
	Arbol arbol = inicializarArbol();
    arbol.imprimir = &imprimir;
	char inf, sup, letra = 0;
	int infe, supe, fecha = 0;
	
	if(tipo != 4)
	{
		inputChar("Captura limite inferior:",&inf);
		inputChar("Captura limite superior:",&sup);
		
		inf = minuscula(inf);
		sup = minuscula(sup);
	}
	else
	{
		inputEntero("Captura limite inferior:",&infe);
		inputEntero("Captura limite superior:",&supe);
	}
	
	for (int i = 0; i < tabla->tam; i++)
    {
        if (tabla->tabla[i] != NULL)
        {
            Libro *libro = tabla->tabla[i];
			if(tipo == 2)
			{
				letra = minuscula(libro->titulo[0]); 
				arbol.comparar = &compararTitulo;
			}
			else if(tipo == 3)
			{
				letra = minuscula(libro->autor[0]); 
				arbol.comparar = &compararAutor;
			}
			else if(tipo == 4)
			{
				fecha = libro->fecha; 
				arbol.comparar = &compararFecha;
			}
			
            if (tipo == 4)
			{
				if (fecha >= infe && fecha <= supe)
					insertarArbol(&arbol, libro);
			}
			else
			{
				if (letra >= inf && letra <= sup)
					insertarArbol(&arbol, libro);
			}
        }
    }

    //if (arbol.raiz) imprimirArbol(arbol);
    //else printf("\nNo se encontraron libros en ese rango.\n");
	return arbol;
}
//Folding
int hashISBN(void *dato) 
{
    Libro *libro = dato;
    return folding(libro->isbn);
}

int hashTitulo(void *dato) 
{
    Libro *libro = dato;
    return folding(libro->titulo);
}

int hashTituloInicial(void *dato)
{
	Libro *libro = dato;
    return minuscula(libro->titulo[0]);
}

int hashAutor(void *dato) 
{
    Libro *libro = dato;
    return folding(libro->autor);
}

int hashAutorTitulo(void *dato) 
{
    Libro *libro = dato;
    return minuscula(libro->autor[0]); 
}

int hashFecha(void *dato) 
{
    Libro *libro = dato;
    return libro->fecha;
}

int folding(char* cadena)
{	
	int clave,segmento,n,i;
	clave = segmento = 0;
	n = 1;
	
	for( i = 0; cadena[i]!='\0' ; i++)
	{
		if( i!=0 && i%3==0 )
		{
			clave+= segmento*n;
			segmento = 0;
			n++;
		}
		segmento +=	minuscula(cadena[i]);
	}
	clave+= segmento*n;
	return clave;
}
//
char minuscula(char caracter)
{
	if( caracter>='A' && caracter<='Z')
		return caracter+32;
	return caracter;
}

void imprimir(void* dato)
{
	Libro *libro = dato;
	printf(" %s %s %s %d %d",libro->isbn,libro->titulo,libro->autor,libro->fecha,libro->disponible);
}
//comparar
int compararISBN(void *datoA, void *datoB)
{
    Libro *a = datoA;
    Libro *b = datoB;
    return compararCadenas(a->isbn, b->isbn);
}
int compararTitulo(void *datoA, void *datoB)
{
    Libro *a = datoA;
    Libro *b = datoB;
    return compararCadenas(a->titulo, b->titulo);
}
int compararAutor(void *datoA, void *datoB)
{
    Libro *a = datoA;
    Libro *b = datoB;
    return compararCadenas(a->autor, b->autor);
}
int compararFecha(void *datoA, void *datoB)
{
    Libro *a = datoA;
    Libro *b = datoB;
    if(a->fecha < b->fecha) return -1;
    if(a->fecha > b->fecha) return 1;
    return 0;
}
int compararCadenas(char *datoA, char *datoB)
{
    int i;
    char a, b;
    for (i = 0; datoA[i] != '\0' && datoB[i] != '\0'; i++)
    {
        a = minuscula(datoA[i]);
        b = minuscula(datoB[i]);
        if (a == b)
            continue;
        else if (a < b)
            return -1;
        else
            return 1;
    }
    if (datoA[i] == datoB[i])
        return 0;
    else if (datoA[i] == '\0')
        return -1;
    else
        return 1;
}

void eliminarLibroISBN(HashTable *tablaI, HashTable *tablaT, HashTable *tablaIT, HashTable *tablaA,HashTable *tablaAT, HashTable *tablaF) 
{
    Libro temp;
    inputCadena("Captura ISBN:",temp.isbn,20);
    // Buscar el libro en la tabla de ISBN
    Arbol resultado = inicializarArbol();
	resultado.comparar = &compararISBN;
    resultado = buscarClaveA(tablaI, resultado, &temp); // Tu función existente

    if (resultado.raiz == NULL) {
        printf("\nNo se encontró el libro con ISBN\n");
        return;
    }

    // Obtener el puntero al libro encontrado
    Libro *libroEncontrado = resultado.raiz->dato; 

    // Eliminar de todas las tablas hash 
	eliminarClave(tablaI, libroEncontrado);
    eliminarClave(tablaT, libroEncontrado);
	eliminarClave(tablaIT, libroEncontrado);
    eliminarClave(tablaA, libroEncontrado);
	eliminarClave(tablaAT, libroEncontrado);
    eliminarClave(tablaF, libroEncontrado);
	
	remapeo(tablaI);
	remapeo(tablaT);
	remapeo(tablaIT);
	remapeo(tablaA);
	remapeo(tablaAT);
	remapeo(tablaF);
}

void eliminarClave(HashTable* hashtable, void *dato) 
{
    int clave = hashtable->folding(dato);
    int indice = hash(clave, hashtable->tam);
    int k = 0;
    int newindice;

    do 
	{
        newindice = rehash(indice, k, hashtable->tam);

        if (hashtable->tabla[newindice] == NULL) 
		{
            return;
        }

        if (hashtable->comparar(hashtable->tabla[newindice], dato) == 0) 
		{
            hashtable->tabla[newindice] = NULL;  
            hashtable->cant--;                      
            return;                             
        }
        k++;
    } while (k < hashtable->tam);
}


