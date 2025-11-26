#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "../captura/captura.h"
#include "../Estructuras/heap/heap.h"

//>mingw32-make -C scr\Estructuras\heap
//>mingw32-make -C scr\Estructuras\arbol
//>mingw32-make -C scr\practica9
//>bin\practica9.exe

typedef struct
{
	char *nombre;
	int pagina;
}Archivo;

int compararEntero(void*,void*);
void imprimirArchivo(void*);
void CapturarArchivo(Heap *heap);
void BuscarArchivo(Heap *heap);

int main(void)
{
	int opcion,ciclo = 0;
	void *x;
	Heap heap = inicializarHeap( &imprimirArchivo,&compararEntero);
	
	while(ciclo!=1)
	{
		printf("\n[0]CAMBIAR PRIORIDAD");
		printf("\n[1]MOSTRAR COLA DE IMPRESION");
		printf("\n[2]AGREGAR ARCHIVO");
		printf("\n[3]PROCESAR/IMPRIMIR ARCHIVO");
		printf("\n[4]ELIMINAR ARCHIVO");
		printf("\n[5]ELIMINAR TODOS LOS ARCHIVOS");
		printf("\n[6]Finalizar programa");
		printf("\nCapturar opcion:");
		scanf("%d",&opcion);
		clear_buffer();
		
		switch(opcion)
		{
			case 0:
				if(heap.tipo != MIN)
					heap.tipo = MIN;
				else
					heap.tipo = MAX;
				heapify(&heap);
				break;
			case 1:
				if(heap.cantidad ==0)
					break;
				imprimirHeap(heap);	
				printf("\n\n");
				imprimirArbol(heap.arbol);
				break;
			case 2:
				CapturarArchivo(&heap);
				break;
			case 3:
				if(heap.cantidad ==0)
					break;
				x = quitarHeap(&heap);
				imprimirArchivo(x);
				free(x);
				break;
			case 4:
				if(heap.cantidad ==0)
					break;
				BuscarArchivo(&heap);
				break;
			case 5:
				while(heap.cantidad != 0)
				{
					x = quitarHeap(&heap);
					free(x);
				}
				break;
			case 6:
				ciclo = 1;
				break;
		}
	/*
	Heap heap = inicializarHeap( &imprimirEntero,&compararEntero);
	int arr[] = {3, 5, 8, 10, 17, 11, 13, 19, 22, 24, 29};
	int cant = sizeof(arr)/sizeof(int);
	int i;
	for( i = 0 ; i < cant ; i++)
	{
		insertarHeap(&heap,&arr[i]);
	}
	//CAMBIAR A HEAP MINIMO
	heap.tipo = MIN;
	heapify(&heap);
	printf("\n");
	imprimirHeap(heap);	
	printf("\n");
	imprimirArbol(heap.arbol);
	//CAMBIAR A HEAP MAXIMO
	heap.tipo = MAX;
	heapify(&heap);
	printf("\n");
	imprimirHeap(heap);
	printf("\n");
	imprimirArbol(heap.arbol);
	
	printf("\n");
	while( heap.cantidad )
	{
		void *x = quitarHeap(&heap);
		imprimirEntero(x);
	}
	
	printf("\n\n\n");
	*/
	}
	return 0;
}

void imprimirArchivo(void *a)
{
	Archivo *aa = (Archivo *)a;
    printf(" [%s - %d] ",aa->nombre, aa->pagina);
}

int compararEntero(void*a,void*b)
{
	Archivo *aa = (Archivo *)a;
    Archivo *bb = (Archivo *)b;
    if (aa->pagina == bb->pagina) return 0;
    else if (aa->pagina < bb->pagina) return -1;
    else return 1;
}

void CapturarArchivo(Heap *heap)
{
	Archivo *archivo = malloc(sizeof(Archivo));;
	inputCadenaDinamica("Nombre de documento:",&archivo->nombre,64);
	inputEntero("Numero de paginas:",&archivo->pagina);
	insertarHeap(heap,archivo);
}

void BuscarArchivo(Heap *heap)
{
	int opc;
	imprimirHeap(*heap);
	inputEntero("Escoger el archivo a eliminar:",&opc);
	EliminarDato(heap,opc);
}