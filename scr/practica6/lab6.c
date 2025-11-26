#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <stdarg.h>
#include <time.h>
#include "../captura/captura.h"
#include "../Estructuras/arbol/arbol.h"


//>mingw32-make -C scr/Estructuras/nodos
//>mingw32-make -C scr\Estructuras\arbol
//>mingw32-make -C scr\captura
//>mingw32-make -C scr\practica6
//>bin\practica6.exe

int* crearEntero(int);
int compararEntero(void*,void*);
void imprimirEntero(void*);

//void myprintf(char *formato,...);

int main(void)
{
	Arbol arbolA, arbolB;
	
	arbolA.raiz = NULL;
	arbolA.cantidad = 0;
	arbolA.imprimir = &imprimirEntero;
	arbolA.comparar = &compararEntero;
	arbolA.liberar = &free;
	
	arbolB.raiz = NULL;
	arbolB.cantidad = 0;
	arbolB.imprimir = &imprimirEntero;
	arbolB.comparar = &compararEntero;
	arbolB.liberar = &free;
	
	int opcion,ciclo,dato = 0;
	ciclo=0;
	
	while(ciclo!=1)
	{
		printf("\n[1]Insertar en Arbol A");
		printf("\n[2]Insertar en Arbol B");
		printf("\n[3]Comparar Arboles");
		printf("\n[4]Eliminar dato en Arbol A");
		printf("\n[5]Eliminar dato en Arbol B");
		printf("\n[6]Profundidades");
		printf("\n[7]Equilibrar arboles");
		printf("\n[8]Mostrar Arboles");
		printf("\n[9]Terminar programa");
		printf("\nCapturar opcion:");
		scanf("%d",&opcion);
		clear_buffer();
		
		switch(opcion)
		{
			case 1:
				printf("\nArbol A:");
				inputEntero("\nCapturar datos:",&dato);
				insertarArbol(&arbolA, crearEntero(dato));
				break;
			case 2:
				printf("\nArbol B:");
				inputEntero("\nCapturar datos:",&dato);
				insertarArbol(&arbolB, crearEntero(dato));
				break;
			case 3:
				compararArbol(arbolA,arbolB);
				break;
			case 4:
				printf("\nArbol A:");
				inputEntero("\nCapturar datos a eliminar:",&dato);
				eliminarDatoArbol(&arbolA,&dato);
				break;
			case 5:
				printf("\nArbol B:");
				inputEntero("\nCapturar datos a eliminar:",&dato);
				eliminarDatoArbol(&arbolB,&dato);
				break;
			case 6:
				printf("\nAltura del arbol A:%d",altura(arbolA));
				printf("\nAltura del arbol B:%d",altura(arbolB));
				break;
			case 7:
				equilibrar(&arbolA);
				equilibrar(&arbolB);
				break;
			case 8:
				printf("\nArbol A:\n");
				imprimirArbol(arbolA);
				printf("\nArbol B:\n");
				imprimirArbol(arbolB);
				break;
			case 9:
				ciclo=1;
				break;
			default:
				break;
		}
	}
	/*
	Arbol arbol;
	arbol.raiz = NULL;
	arbol.cantidad = 0;
	arbol.imprimir = &imprimirEntero;
	arbol.comparar = &compararEntero;
	insertarArbol(&arbol, crearEntero(4));
	insertarArbol(&arbol, crearEntero(2));
	insertarArbol(&arbol, crearEntero(6));
	insertarArbol(&arbol, crearEntero(3));
	insertarArbol(&arbol, crearEntero(7));
	insertarArbol(&arbol, crearEntero(5));
	imprimirArbol(arbol);
	
	printf("\n PREORDEN: ");
	imprimirOrden(arbol,PREORDEN);
	printf("\n ORDEN: ");
	imprimirOrden(arbol,ORDEN);
	printf("\n INVERSO: ");
	imprimirOrden(arbol,INVERSO);
	printf("\n POSTORDEN: ");
	imprimirOrden(arbol,POSTORDEN);
	*/
	printf("\n\n FIN DE PROGRAMA\n");
	return 0;
}


int* crearEntero(int dato)
{
	int *nuevo = malloc(sizeof(int));
	*nuevo = dato;
	return nuevo;
}

int compararEntero(void*a,void*b)
{
	int *aa = a,*bb=b;
	if(*aa==*bb)return 0;
	else if(*aa<*bb)return -1;
	else return 1;
}

void imprimirEntero(void *a)
{
	int *aa=a;
	printf("%d",*aa);
}

