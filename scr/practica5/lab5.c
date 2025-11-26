#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "../captura/captura.h"
#include "../Estructuras/cola/cola.h"

#define NUMERO_CAJAS 5
#define HABILITADA 1
#define DESHABILITADA 0
#define MIN_ARTICULOS 1
#define MAX_ARTICULOS 50

//>mingw32-make -C scr/Estructuras/nodos
//>mingw32-make -C scr\Estructuras\cola
//>mingw32-make -C scr\captura
//>mingw32-make -C scr\practica5
//>bin\practica5.exe

typedef struct
{
	Cola cola;
	int estado;
}Caja;


int* generar_articulos(void);
void imprimirEntero(void*);
void revisarEstado(Caja *cajas);
void liberar(void *a);

int main(void)
{
	Caja cajas[NUMERO_CAJAS];
	int opcion,i;
	
	for(i=0; i<NUMERO_CAJAS ; i++)
	{
		cajas[i].cola = inicializarCola();
		cajas[i].cola.imprimir = &imprimirEntero;
		cajas[i].estado = HABILITADA;
	}	
	do
	{
		
		for(int i=0; i<NUMERO_CAJAS ; i++)
		{
			printf("\n Caja[%d]: ",i+1);
			imprimirCola(cajas[i].cola);
		}
		printf("\n");
		revisarEstado(cajas);
		printf("\n");
		opcion = 0;
		//DESPLEGAR LAS CAJAS
		printf("\n [1] Generar clientes");
		printf("\n [2] Escaner articulos");
		printf("\n [3] Habilitar");
		printf("\n [4] Deshabilitar");
		printf("\n [5] Terminar");
		inputEntero("\n Selecciona opcion: ",&opcion);
		switch(opcion)
		{
			case 1:
				for(i=0; i<NUMERO_CAJAS ; i++)
				{
					//SI ESTA HABILITADA Y SI NO ESTA LLENA
					//GENERAR Y FORMAR CLIENTE
					if(cajas[i].estado && !llenaC(cajas[i].cola))
						enqueue( &cajas[i].cola , generar_articulos() );
				}
				break;
			case 2:
				for(i = 0; i<NUMERO_CAJAS ; i++)
				{
					if(vaciaC(cajas[i].cola))
						continue;
					int *a = peekC(cajas[i].cola);
					(*a)--;
					
					if(*a==0)
					{
						dequeue(&cajas[i].cola);
					}
				}
				break;
			case 3:
				//revisarEstado(cajas);
				printf("\n Habilitada caja");
				inputEntero("\n Selecciona la caja: ",&i);
				i=i-1;
				if(i < 0 || i >= NUMERO_CAJAS)
				{
					printf("El caja no existe");
					break;
				}
				if(cajas[i].estado!=HABILITADA)
				{
					cajas[i].estado = HABILITADA;
				}
				else
				{
					printf("ya esta habilitada");
				}
				break;
			case 4:
				//revisarEstado(cajas);
				printf("\n Deshabilitada caja:");
				inputEntero("\n Selecciona la caja: ",&i);
				i=i-1;
				if(i < 0 || i >= NUMERO_CAJAS)
				{
					printf("El caja no existe");
					break;
				}
				if(cajas[i].estado!=DESHABILITADA)
				{
					cajas[i].estado = DESHABILITADA;
				}
				else
				{
					printf("ya esta deshabilitada");
				}
				break;
				case 5:
					break;
				default:
					break;
				
		}	
	}while(opcion!=5);
	
	printf("\n\n FIN DE PROGRAMA");
	return 0;
}

int* generar_articulos(void)
{		
	int *articulos = malloc(sizeof(int));
	*articulos = rand() % (MAX_ARTICULOS - MIN_ARTICULOS + 1) + MIN_ARTICULOS;
	return articulos; 
	
}

void imprimirEntero(void *a)
{
	int *aa=a;
	printf("%d",*aa);
}

void revisarEstado(Caja *cajas)
{
	for(int i = 0; i<NUMERO_CAJAS; i++)
	{
		printf("\n Caja[%d]: ",i+1);
		if(cajas[i].estado!=1)
		{
			printf("DESHABILITADA");
		}
		else
		{
			printf("HABILITADA");
		}
	}
}

void liberar(void *a)
{
	char *aa = a;
	free(aa);
}