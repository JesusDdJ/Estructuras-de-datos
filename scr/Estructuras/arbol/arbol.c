#include "arbol.h"

Arbol inicializarArbol(void) 
{
    Arbol arbol;

    arbol.raiz = NULL;        // No hay nodos todavía
    arbol.cantidad = 0;       // Cantidad de nodos es 0
    arbol.imprimir = NULL;    // Punteros a funciones se pueden asignar después
    arbol.comparar = NULL;
    arbol.liberar = NULL;

    return arbol;
}
void insertarArbolOrdenado(NodoA *raiz,void *dato,int (*comparar)(void*,void*))
{
	if(comparar(dato,raiz->dato)<=0)
	{
		//IZQUIERDA
		if(raiz->izq)
			insertarArbolOrdenado(raiz->izq,dato,comparar);
		else
			raiz->izq = crearNodoA(dato);
	}
	else
	{
		//DERECHA
		if(raiz->dch)
			insertarArbolOrdenado(raiz->dch,dato,comparar);
		else
			raiz->dch = crearNodoA(dato);
	}
}

void insertarArbol(Arbol *arbol,void *dato)
{
	if(!arbol->raiz)
		arbol->raiz = crearNodoA(dato);
	else 
		insertarArbolOrdenado(arbol->raiz,dato,arbol->comparar);
	arbol->cantidad++;
}

void imprimir_arbol(NodoA* nodo, int nivel,void (*imprimir)(void*))
{
	int i;
	if (nodo != NULL)
		{
		printf(" ");
		//imprimir(nodo);//lab8
		imprimir(nodo->dato);
		if(nodo->dch)
		{
			printf("\n");
			for (i = 0; i < nivel+1; i++)
			{
				if(i==nivel)
					printf(" |____R ");
				else
					printf(" |      ");
			}
			imprimir_arbol(nodo->dch, nivel + 1,imprimir);
		}
		if(nodo->izq)
		{
			printf("\n");
			for (i = 0; i < nivel+1; i++)
			{
				printf(" |      ");
				//printf(" |      ");
			}
			printf("\n");
			for (i = 0; i < nivel+1; i++)
			{
				if(i==nivel)
					printf(" |____L ");
				else
					printf(" |      ");
			}
			imprimir_arbol(nodo->izq, nivel + 1,imprimir);
		}
	}
}

void imprimirArbol(Arbol arbol)
{
	imprimir_arbol(arbol.raiz,0,arbol.imprimir);
}

void preorden(NodoA *raiz,void (*imprimir)(void*))
{
	if(!raiz)
		return;
	printf(" ");
	imprimir(raiz->dato);
	preorden(raiz->izq,imprimir);
	preorden(raiz->dch,imprimir);
}

void orden(NodoA *raiz,void (*imprimir)(void*))
{
	if(!raiz)
		return;
	orden(raiz->izq,imprimir);
	printf(" ");
	imprimir(raiz->dato);
	printf("\n");
	orden(raiz->dch,imprimir);	
}

void inverso(NodoA *raiz,void (*imprimir)(void*))
{
	if(!raiz)
		return;
	inverso(raiz->dch,imprimir);	
	printf(" ");
	imprimir(raiz->dato);
	inverso(raiz->izq,imprimir);
}

void postorden(NodoA *raiz,void (*imprimir)(void*))
{
	if(!raiz)
		return;
	postorden(raiz->izq,imprimir);
	postorden(raiz->dch,imprimir);
	printf(" ");
	imprimir(raiz->dato);	
}

void eliminar_NodosA(NodoA *raiz, void (*liberar)(void *))
{
	if(!raiz)
		return;
	eliminar_NodosA(raiz->izq, liberar);
	eliminar_NodosA(raiz->dch, liberar);
	//LIBERAR
	if(!liberar)
		liberar(raiz->dato);
	free(raiz);
}

void eliminarArbol(Arbol *arbol)
{
	eliminar_NodosA(arbol->raiz, arbol->liberar);
	arbol->raiz = NULL;
	arbol->cantidad = 0;
}

void imprimirOrden(Arbol arbol,int opcion)
{
	switch(opcion)
	{
		case PREORDEN: 
			preorden(arbol.raiz,arbol.imprimir);
			break;
		case ORDEN: 
			orden(arbol.raiz,arbol.imprimir);
			break;
		case INVERSO: 
			inverso(arbol.raiz,arbol.imprimir);
			break;
		case POSTORDEN: 
			postorden(arbol.raiz,arbol.imprimir);
			break;
	}
}

/*void extremoDer(Resultado *res){
	NodoA *extD = res->eliminar->izq;
	while(extD->dch != NULL)
		extD = extD->dch;
	extD->dch = res->eliminar->dch;
}*/

void eliminarDatoArbol(Arbol *arbol, void *dato)
{
	Resultado res = buscarEnArbol(*arbol, dato);
	if(!res.dato)
		return;
	arbol->cantidad--;
	if(!res.padre)
	{
		//ELIMINAR RAIZ DEL ARBOL
		if(!res.eliminar->izq)
		{
			arbol->raiz = res.eliminar->dch;
		}
		else
		{
			arbol->raiz = res.eliminar->izq;
			NodoA *extD = res.eliminar->izq;
			while(extD->dch != NULL)
				extD = extD->dch;
			extD->dch = res.eliminar->dch;
		}
	}
	else
	{
		if(!res.eliminar->izq)
		{
			if(res.rama == IZQUIERDA)
				res.padre->izq = res.eliminar->dch;
			else
				res.padre->dch = res.eliminar->dch;
		}
		else
		{
			NodoA *extD = res.eliminar->izq;
			while(extD->dch != NULL)
				extD = extD->dch;
			extD->dch = res.eliminar->dch;
			if(res.rama == IZQUIERDA)
				res.padre->izq = res.eliminar->izq;
			else
				res.padre->dch = res.eliminar->izq;
		}
	}
	arbol->liberar(res.eliminar->dato);
	free(res.eliminar);
}

Resultado busquedaEnNodos(NodoA *padre, NodoA *raiz, void *dato, int (*comparar)(void *, void *))
{
	Resultado aux;
	if(!raiz)
		return (Resultado){NULL, NULL, NULL, IZQUIERDA};
	if(comparar(raiz->dato, dato) == 0)
		return (Resultado){padre, raiz, raiz->dato,(padre && padre->izq == raiz) ? IZQUIERDA:DERECHA};
	aux = busquedaEnNodos(raiz, raiz->izq, dato, comparar);
	
	if(!aux.dato)
		aux = busquedaEnNodos(raiz, raiz->dch, dato, comparar);
	return aux;
}

Resultado buscarEnArbol(Arbol arbol, void *dato)
{
	Resultado res = busquedaEnNodos(NULL, arbol.raiz, dato, arbol.comparar);	
	return res;
}


void calcularAltura(NodoA *raiz,int *altura)
{
	int izquierdo,derecho;
	izquierdo = derecho = *altura;
	if(raiz->izq && izquierdo++ )
		calcularAltura(raiz->izq,&izquierdo);
	if(raiz->dch && derecho++ )
		calcularAltura(raiz->dch,&derecho); 
	*altura = (izquierdo>derecho) ? izquierdo:derecho;
}

int altura(Arbol arbol)
{
	if(!arbol.raiz)
		return 0;
	int altura = 1;
	calcularAltura(arbol.raiz,&altura);
	return altura;
}

void extraccionDatos(NodoA *raiz,void **datos,int *indice)
{
	if(!raiz)
		return;
	extraccionDatos(raiz->izq,datos,indice);
	datos[*indice] = raiz->dato;
	(*indice)++;
	extraccionDatos(raiz->dch,datos,indice);
	
}

void equilibrar(Arbol *arbol)
{
	void (*liberar)(void*) = arbol->liberar;
	arbol->liberar = &free;
	int indice = 0;
	int cantidad = arbol->cantidad;
	int *indices = calloc(cantidad,sizeof(int));
	void **datos = calloc(cantidad,sizeof(void*));

	extraccionDatos(arbol->raiz,datos,&indice);
	
	eliminarArbol(arbol);
	arbol->liberar = liberar;

	indice = 0;

	recorrerMitades(indices, 0, cantidad-1, &indice);

	for( int i=0; i<cantidad ; i++)
	{
		insertarArbol(arbol, datos[ indices[i] ] );
	}

	free(datos);
	free(indices);
}

void recorrerMitades(int *indices, int inicio, int fin, int *posicion)
{
	if(inicio > fin)
		return;
	int mitad = (inicio + fin) / 2;
	indices[(*posicion)++] = mitad;
	recorrerMitades(indices, inicio, mitad - 1, posicion);
	recorrerMitades(indices, mitad + 1, fin, posicion);
}

void ordenarArbol(void **a, int n, int (*comparar)(void*, void*))
{
    void *temp;
    for(int i = 0; i < n - 1; i++) {
        for(int j = i + 1; j < n; j++) {
            if(comparar(a[i], a[j]) > 0) {
                temp = a[i];
                a[i] = a[j];
                a[j] = temp;
            }
        }
    }
}

int arbolDiferencia(NodoA *raizA, NodoA *raizB)
{
	if(!raizA && !raizB)
		return 1;
	
	if(!raizA || !raizB)
		return 0;
	
	int izq = arbolDiferencia(raizA->izq, raizB->izq);
	int dch = arbolDiferencia(raizA->dch, raizB->dch);	
	
	
	if(izq && dch)
		return 1;
	else
		return 0;
}

void compararArbol(Arbol a, Arbol b)
{
	if(a.cantidad != b.cantidad)
	{
		printf("\nDiferentes datos");
		printf("\nDiferentes estructuras\n");
		return;
	}
	
	int indiceA = 0;
	void **datosA = calloc(a.cantidad,sizeof(void*));
	extraccionDatos(a.raiz,datosA,&indiceA);
	
	int indiceB = 0;
	void **datosB = calloc(b.cantidad,sizeof(void*));
	extraccionDatos(b.raiz,datosB,&indiceB);

	ordenarArbol(datosA, a.cantidad, a.comparar);
	ordenarArbol(datosB, b.cantidad, b.comparar);
	
	int bandera = 1;
	for(int i = 0; i < a.cantidad; i++)
	{
		if(a.comparar(datosA[i], datosB[i]) != 0)
		{
			free(datosA);
			free(datosB);
			printf("\nDiferentes datos");
			bandera = 0;
			break;
		}
	}
	if(bandera){
		free(datosA);
		free(datosB);
		printf("\nDatos iguales");
	}
	
	if(altura(a) != altura(b)){
		printf("\nDiferentes estructuras\n");
		return;
	}else if(!arbolDiferencia(a.raiz, b.raiz)){
		printf("\nDiferentes estructuras\n");
		return;
	}
	
	printf("\nEstructuras iguales\n");
	return;
}

void* buscarDatoArbol(NodoA *raiz, void *dato, 
                      int (*comparar)(void*, void*))
{
    if (raiz == NULL)
        return NULL;

    int cmp = comparar(dato, raiz->dato);

    if (cmp == 0)
        return raiz->dato;      // Encontrado
    else if (cmp < 0)
        return buscarDatoArbol(raiz->izq, dato, comparar);
    else
        return buscarDatoArbol(raiz->dch, dato, comparar);
}

int estaEnArbol(NodoA *nodo, void *dato) 
{
    if(nodo == NULL) return 0;
    if(nodo->dato == dato) return 1;
    return estaEnArbol(nodo->izq, dato) || estaEnArbol(nodo->dch, dato);
}