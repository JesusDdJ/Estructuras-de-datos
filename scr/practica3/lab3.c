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
//>mingw32-make -C scr\practica3
//>bin\practica3.exe

void imprimirCadena(void *a);
void liberarCadena(void *a);

int main(void)
{
	// {INICIO NULO, SIN LIMITE, CANTIDAD 0, COMO IMPRIMIR, COMO LIBERAR}
	Pila pila = {NULL,-1,0,&imprimirCadena,&liberarCadena};
	
	int opcion,ciclo,palindromo,invalido;
	char *cadena;
	ciclo=0;
	palindromo=1;
	
	while(ciclo!=1)
	{
		printf("\n[1]Palindromo");
		printf("\n[2]Verificacion de parentesis");
		printf("\n[3]Finalizar programa");
		printf("\nCapturar opcion:");
		scanf("%d",&opcion);
		clear_buffer();
		
		switch(opcion)
		{
			case 1:
				inputCadenaDinamica("captura palabra:",&cadena,64);
				for(int i = 0;i<=64;i++)
				{
					if(cadena[i]=='\0' && cadena[i+1]=='\0')
					{
						break;
					}
					if(cadena[i]>='A' && cadena[i]<='Z')
					{
						cadena[i]= cadena[i]+32;
					}
					if(cadena[i]>='a' && cadena[i]<='z')
					{
						push(&pila, &cadena[i]);
					}
				}
				for(int i = 0; i<=64;i++)
				{
					if(cadena[i]=='\0' && cadena[i+1]=='\0')
					{
						break;
					}
					if(cadena[i]>='a'&& cadena[i]<='z')
					{
						char *dato = (char *)pop(&pila);
					
						if(cadena[i]==*dato)
						{
							palindromo=1;
						}
						else
						{
							palindromo=0;
							break;
						}
					}
				}
				if(palindromo!=0)
				{
					printf("\nEs palindromo");
				}
				else
				{
					printf("\nNo es palindromo");
				}
				eliminarPila(&pila);
				break;
			case 2:
				invalido=0;
				inputCadenaDinamica("captura palabra:",&cadena,64);
				for(int i = 0;i<=64;i++)
				{
					if(cadena[i]=='\0' && cadena[i+1]=='\0')
					{
						break;
					}
					if(cadena[i]=='(' || cadena[i]=='[' || cadena[i]=='{')
					{
						push(&pila,&cadena[i]);
					}
					
					if(cadena[i]==')' || cadena[i]==']' || cadena[i]=='}')
					{
						if(pila.cantidad==0)
						{
							invalido=1;
							break;
						}
						char *dato = (char *)pop(&pila);
						//printf("%c,%c",cadena[i]-2,*dato);
						if(cadena[i]==')')
						{
							if(cadena[i]-1!=*dato)
							{
								invalido=1;
								break;
							}
						}
						else
						{
							if(cadena[i]-2!=*dato)
							{
								invalido=1;
								break;
							}
						}
					}
				}
				//printf("%d",invalido);
				if(pila.cantidad!=0 || invalido!=0)
				{
					printf("\nInvalido");
				}
				else
				{
					printf("\nValido");
				}
				eliminarPila(&pila);
				break;
			case 3:
				ciclo=1;
				break;
		}
	}
	/*
	push(&pila, cadenaDinamica("David") );
	push(&pila, cadenaDinamica("Carlo") );
	push(&pila, cadenaDinamica("J") );
	push(&pila, cadenaDinamica("Nicol") );
	push(&pila, cadenaDinamica("Abraham") );
	imprimirPila(pila);
	liberarCadena( pop(&pila) );
	liberarCadena( pop(&pila) );
	imprimirPila(pila);
	eliminarPila(&pila);
	imprimirPila(pila);	
	*/
	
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