//INCLUDES
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "../captura/captura.h"
#include "../Estructuras/pila/pila.h"
//FUNCION MAIN

#define LONGITUD 64
//>mingw32-make -C scr/Estructuras/nodos
//>mingw32-make -C scr\Estructuras\pila
//>mingw32-make -C scr\captura
//>mingw32-make -C scr\practica7
//>bin\practica7.exe

void imprimirCadena(void *a);
void liberarCadena(void *a);
int verificarParentesis(char *);
char* InfixToPostfix(char *cadena);

int main(void)
{
	// {INICIO NULO, SIN LIMITE, CANTIDAD 0, COMO IMPRIMIR, COMO LIBERAR}
	//Pila pila = {NULL,-1,0,&imprimirCadena,&liberarCadena};
	
	int opcion,ciclo,n;
	char *cadena,*temp;
	ciclo=0;
	
	while(ciclo!=1)
	{
		printf("\n[1]Infix a Postfix");
		printf("\n[2]Finalizar programa");
		printf("\nCapturar opcion:");
		scanf("%d",&opcion);
		clear_buffer();
		
		switch(opcion)
		{
			case 1:
				inputCadenaDinamica("captura palabra:",&cadena,64);
				n = verificarParentesis(cadena);
				if(n != 1)
					break;
				else
				{
					temp = InfixToPostfix(cadena);
					free(cadena);
					cadena = temp;
					printf("%s",cadena);
				}
				break;
			case 2:
				ciclo=1;
				break;
		}
	}
	printf("\n\n FIN DE PROGRAMA");
	return 0;
}

void imprimirCadena(void *a)
{
	char *aa = a;
	printf("%s",aa);
	
}
void liberarCadena(void *a)
{
	char *aa = a;
	free(aa);
}
int verificarParentesis(char *cadena)
{
	Pila pila = {NULL,-1,0,&imprimirCadena,&liberarCadena};
	int invalido = 0;
	for(int i = 0; cadena[i] != '\0'; i++)
	{
		if(cadena[i]=='(')
		{
			push(&pila,&cadena[i]);
		}
		if(cadena[i]==')')
		{
			if(pila.cantidad==0)
			{
				invalido = 1;
				break;
			}
			char *dato = (char *)pop(&pila);

			if(*dato != '(')
			{
				invalido = 1;
				break;
			}
		}
	}
	if(pila.cantidad!=0 || invalido!=0)
	{
		printf("\nInvalido");
		eliminarPila(&pila);
		return 0;
	}
	
	return 1;
}
char* InfixToPostfix(char *cadena)
{
	Pila pila = {NULL,-1,0,&imprimirCadena,&liberarCadena};
	int i,j,old,new;
	old = 0;
	new = 0;
	j = 0;
	for(i = 0; cadena[i] != '\0'; i++)
	{
		if(cadena[i] == '(' || cadena[i] == ')')
			old++;
	}
	new = (strlen(cadena)+1) - old;
	char *newcadena = calloc(new,sizeof(char));
	char *dato;
	for(i = 0; cadena[i] != '\0'; i++)
	{
		dato = NULL;
		if(cadena[i] == '(')
			push(&pila,&cadena[i]);
		if(cadena[i] == ')')
		{
			if(pila.cantidad != 0)
				dato = (char *)peek(&pila);
			while(dato != NULL && *dato != '(')
			{
				dato = (char *)pop(&pila);
				newcadena[j++] = *dato;
				dato = (char *)peek(&pila);
			}
			if(*dato == '(')
				dato = (char *)pop(&pila);
			dato = NULL;
		}
		if(cadena[i] == '^')
		{
			if(pila.cantidad != 0)
				dato = (char *)peek(&pila);
			if(dato != NULL && *dato == '^')
			{
				dato = (char *)pop(&pila);
				newcadena[j++] = *dato;
			}
			push(&pila,&cadena[i]);
		}
		if(cadena[i] == '*' || cadena[i] == '/')
		{
			if(pila.cantidad != 0)
				dato = (char *)peek(&pila);
			while(dato != NULL && *dato != '(' && *dato != '+' && *dato != '-')
			{
				if(*dato == '^' || *dato == '*' || *dato == '/')
				{
					dato = (char *)pop(&pila);
					newcadena[j++] = *dato;
				}
				if(pila.cantidad != 0)
					dato = (char *)peek(&pila);
				else
					dato = NULL;
				
			}
			push(&pila,&cadena[i]);
		}
		if(cadena[i] == '+' || cadena[i] == '-')
		{
			if(pila.cantidad != 0)
				dato = (char *)peek(&pila);
			while(dato != NULL && *dato != '(' && pila.cantidad != 0)
			{
				if(*dato == '^' || *dato == '*' || *dato == '/' || *dato == '+' || *dato == '-')
				{
					dato = (char *)pop(&pila);
					newcadena[j++] = *dato;
				}
				if(pila.cantidad != 0)
					dato = (char *)peek(&pila); 
				else
					dato = NULL;
			}
			push(&pila,&cadena[i]);
		}
		if(cadena[i] >= 'A' && cadena[i] <= 'Z')
			newcadena[j++] = cadena[i];
		if(cadena[i] >= 'a' && cadena[i] <= 'z')
			newcadena[j++] = cadena[i];	
	}
	while(pila.cantidad != 0)
	{
		dato = (char *)pop(&pila);
		newcadena[j++] = *dato;
	}	
	return newcadena;
}