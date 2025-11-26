#include "listadoble.h"
#include <stdio.h>


ListaD inicializarListaD(void)
{
	return (ListaD) {NULL,NULL,0,NULL,NULL,NULL};
}
void mostrarListaD(ListaD lista,int opc)
{
	NodoD *p;	
	printf("\nLista[%d]: ",lista.cant);
	switch(opc)
	{
		case 1:
			for( p = lista.inicio ;  p!=NULL ; p = p->sig  )
			{
				printf(" ");
				lista.imprimir(p->dato);
				printf("\n");
				printf("->");
			}
			break;
		case 2:
			for( p = lista.fin ;  p!=NULL ; p = p->ant )
			{
				printf(" ");
				lista.imprimir(p->dato);
				printf("\n");
				printf("->");
			}
		break;
	}
	printf("NULL");
}
void insertarFinal(ListaD *lista,void* dato)
{
	//CREAR NODO
	NodoD *nuevo = crearNodoD(dato);
	if(lista->inicio == NULL && lista->cant == 0)
	{
		//LISTA VACIA
		//ASOCIAMOS AL INICIO
		lista->inicio = nuevo;
		lista->fin = nuevo;
	}
	else
	{
		//RECORRER Y ENCONTRAR EL ULTIMO NODO
		//INSERTAR
		NodoD *p;
		for( p = lista->inicio ;  p!=NULL ; p = p->sig  )
		{
			if(p->sig == NULL)
			{
				p->sig = nuevo;
				nuevo->ant = p;
				lista->fin = nuevo;
				break;
			}
		}
	}
	lista->cant++;
}
void insertarOrdenadoD(ListaD *lista,void* dato)
{
	NodoD *nuevo = crearNodoD(dato);
	NodoD *actual,*anterior=NULL;
	for( actual = lista->inicio ; actual!=NULL ;  actual = actual->sig)
	{
		if( lista->comparar(dato,actual->dato) == -1)
		//if( dato < actual->dato) //CONDICION DE PARO: AQUI VOY A INSERTAR
		{
			if(anterior!=NULL)
			{
				//INSERTO EN MEDIO
				anterior->sig = nuevo;
				nuevo->ant = anterior;
				nuevo->sig = actual;
				actual->ant = nuevo;
			}
			else
			{
				//INSERTAR EN EL INICIO
				nuevo->sig = actual;
				actual->ant = nuevo;
				lista->inicio = nuevo;
			}
			break;
		}
		anterior = actual;
	}		
	if(lista->inicio == NULL) //LISTA VACIA : INSERTAR UNICO DATO
	{
		lista->inicio = nuevo;
		lista->fin = nuevo;
	}
	else if (anterior !=NULL) // RECORRI TODA LA LISTA: INSERTAR AL FINAL
	{
		anterior->sig = nuevo;
		nuevo->ant = anterior;		
		//lista->fin = nuevo;
	}
	for( actual = lista->inicio ; actual!=NULL ;  actual = actual->sig)
	{
		if(actual->sig==NULL)
		{
			lista->fin=actual;
		}
	}
	lista->cant++;	
}
void reordenarListaD(ListaD *lista,ListaD *aux) 
{
    NodoD *actual = lista->inicio;
    while (actual != NULL) 
	{
        insertarOrdenadoD(aux, actual->dato);
        actual = actual->sig;
    }

    *lista = *aux; //aux es dir tambien
}
void eliminarEnPosicion(ListaD *lista,int pos)
{		
	//VALIDAR
	if( pos==0 ||(pos > 0  && pos < lista->cant ))
	{			
		NodoD *anterior ,*actual;
		anterior = NULL;
		actual = lista->inicio;
		for (int i=0; i<lista->cant  ; i++)
		{
			if( i==pos)
			{
				if(anterior == NULL)
				{
					lista->inicio = actual->sig;
					actual->ant = NULL;
				}
				else
				{
					if(actual->sig==NULL)
					{
						anterior->sig = actual->sig;
						lista->fin= anterior;
					}
					else
					{
						anterior->sig = actual->sig;
						actual->sig->ant = anterior;
					}
				}
				free(actual);
				lista->cant--;
				break;
			}
			anterior = actual;
			actual = actual->sig;
		}			
	}	
}