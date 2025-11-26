#ifndef LISTA_DOBLE_H
#define LISTA_DOBLE_H

#include "nododoble.h"

typedef struct 
{
	NodoD *inicio;
	NodoD *fin;
	int cant;
	int (*comparar)(void *datoA,void *dataB);
	void (*imprimir)(void *datoA);
	void (*liberar)(void *datoA);
}ListaD;

ListaD inicializarListaD(void);
void mostrarListaD(ListaD lista,int opc);
void insertarFinal(ListaD *lista,void* dato);
void insertarOrdenadoD(ListaD *lista,void* dato);
void reordenarListaD(ListaD *lista, ListaD *aux);
void eliminarEnPosicion(ListaD *lista,int pos);
#endif