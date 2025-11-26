//INCLUDES
#include <stdio.h>
#include <string.h>
#include "Lista.h"
//FUNCION MAIN

typedef struct
{
	char *nombre;
	int mat;
}Alumno;

void* crearEntero(int dato);
int compararEnteros(void *a, void *b);
void imprimirEntero(void *a);
void* crearFlotante(float dato);
int compararFlotante(void *a, void *b);
void imprimirFlotante(void *a);

void* crearAlumno( Alumno a);
int compararAlumnos(void *a,void *b);
void imprimirAlumno(void *a);

int main(void)
{
	Lista lista;
	lista.inicio = NULL;
	lista.cant = 0;
	lista.imprimir = &imprimirAlumno;
	lista.comparar = &compararAlumnos;
	
	insertarEnPosicion(&lista,  crearAlumno( (Alumno){"David",123  } ) , 0   );
	insertarEnPosicion(&lista,  crearAlumno( (Alumno){"Miguel",312 } ) , 0  );
	
	insertarEnPosicion(&lista,  crearAlumno( (Alumno){"Daniel",321  }) , 0  );	
	mostrarLista(lista);   
	
	insertarEnPosicion(&lista,   crearAlumno( (Alumno){"Nicol",1  } )  , 0  ); //<-----	
	mostrarLista(lista);       
	
	insertarEnPosicion(&lista,   crearAlumno( (Alumno){"Abraham",22 } ),  2 ); //<-----
	mostrarLista(lista);	                                               

	insertarEnPosicion(&lista,   crearAlumno( (Alumno){ "Luis",7 } )   ,  5 ); //<-----	
	mostrarLista(lista);
	eliminarEnPosicion(&lista,2);
	
	mostrarLista(lista);
	eliminarEnPosicion(&lista,0);
	
	mostrarLista(lista);
	borrarLista(&lista);
	
	
	return 0;
}


void* crearEntero(int dato)
{
	int *nuevo = malloc(sizeof(int));
	*nuevo = dato;
	return nuevo;
}

int compararEnteros(void *a, void *b)
{
	int *ea,*eb;
	ea = a;
	eb = b;
	if( *ea < *eb )
		return -1;
	else if ( *ea > *eb)
		return 1;
	else
		return 0;	
}

void imprimirEntero(void *a)
{
	int *ea;
	ea = a;
	printf("%d",*ea);
}

void* crearFlotante(float dato)
{
	float *nuevo = malloc(sizeof(float));
	*nuevo = dato;
	return nuevo;
}



int compararFlotante(void *a, void *b)
{
	float *ea,*eb;
	ea = a;
	eb = b;
	if( *ea < *eb )
		return -1;
	else if ( *ea > *eb)
		return 1;
	else
		return 0;	
}


void imprimirFlotante(void *a)
{
	float *ea;
	ea = a;
	printf("%.2f",*ea);
}




void* crearAlumno( Alumno a)
{
	Alumno *nuevo = malloc(sizeof(Alumno));
	*nuevo = a;
	return nuevo;	
}

int compararAlumnos(void *a,void *b)
{
	Alumno *aa,*ab;
	aa = a;
	ab = b;
	return strcmp( aa->nombre,ab->nombre);
}
void imprimirAlumno(void *a)
{
	Alumno *aa;
	aa = a;
	printf("%s_%d",aa->nombre,aa->mat);
	
}