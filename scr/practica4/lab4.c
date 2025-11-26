#include <stdio.h>
#include <stdlib.h>
#include "../captura/captura.h"
#include "../Estructuras/pila/pila.h"

#define ARRIBA 1
#define ABAJO 2
#define DERECHA 4
#define IZQUIERDA 8

#define REN 27
#define COL 26

typedef struct
{
	int x,y;
}Coordenada;

//>mingw32-make -C scr/Estructuras/nodos
//>mingw32-make -C scr\Estructuras\pila
//>mingw32-make -C scr\captura
//>mingw32-make -C scr\practica4
//>bin\practica4.exe

unsigned char ** crear_laberinto(void);
void imprimirLab(unsigned char **lab);


Coordenada* crearCoordenada(int x,int y);
int compararCoordenada(void *a,void *b);
void imprimirCoordenada(void *dato);

unsigned char alternativas(unsigned char **lab,Coordenada *coordenada);
void imprimirPosibles(unsigned char);

void avanzar(unsigned char **lab,unsigned char caminos,Coordenada** coordenada, Pila *pila);

int main(void)
{   
    unsigned char **lab; 
    lab = crear_laberinto();
	lab[9][1] = 'B';
	imprimirLab(lab);
	Coordenada *coordenada = crearCoordenada(1,1);
	Pila pila = {NULL,-1,0,&imprimirCoordenada,NULL};

	while(lab[coordenada->x][coordenada->y]!='B')
	{
		//imprimirPosibles(alternativas(lab, coordenada));
		unsigned char caminos = alternativas(lab, coordenada);
		avanzar(lab, caminos, &coordenada, &pila);

		// Solo haces push si no estás retrocediendo (caminos ≠ 0)
		if (caminos != 0)
			push(&pila, crearCoordenada(coordenada->x, coordenada->y));
		if(lab[coordenada->x][coordenada->y]!='B')
			lab[coordenada->x][coordenada->y]= '.';
	}
	imprimirLab(lab);
    printf("\n\n");
    return 0;
}



unsigned char ** crear_laberinto(void)
{
    int i,j;
    char *tmp = 
"xxxxxxxxxxxxxxxxxxxxxxxxxx\
xAx*****x****************x\
x*xxx*x*x*xxxxxxxxx*xxxx*x\
x*****x*x******x**x****x*x\
xxxxxxx*xxxxxx*xx*xxxx*xxx\
x*****x*x****x*x****xx***x\
x*xxx*x*xxxx*x*x*xxxxx*x*x\
x***x*x****x*****xxxxxxx*x\
xxx*x*xxxx*xxxxxxx****x**x\
x*x*x***xx****xx***xx*x*xx\
x*x*x*x*xxxxx**x*xxxx*x**x\
x*x*x*x***x*xx*x****x*xx*x\
x*x*x*xxx****x*x*xx*x****x\
x*x*x*xxxxxxxx*x**x*xxxx*x\
x***x********x*xx*x*x****x\
x*xxxxxxxxxx*x**xxx*x*xxxx\
x***x******x**x*****x**x*x\
xxx*x*xxxxxxx*xxxxxxxx*x*x\
x*x*x*******x****xx****x*x\
x*x*x*xxxxx*xxxx*xx*xxxx*x\
x*x*x****xx***x**xx*x****x\
x*x*xxxxxxx*x**x*xx*x*x*xx\
x*x*********xx*x*xx*xxx*xx\
x*xxxxxxxxxxx**x*********x\
x***x***x***x*xxxxxxxxxx*x\
x*x***x***x**************x\
xxxxxxxxxxxxxxxxxxxxxxxxxx\0";

 
    
    unsigned char **lab;
    lab = (unsigned char**) malloc(sizeof(unsigned char *)*REN);
    
    for(i=0;i<REN;i++)
    {
        lab[i] = (unsigned char*) malloc(sizeof(unsigned char)*COL);
    }
    
    for(i=0;i<REN;i++)
    {
        //printf("\n\r");
        for(j=0;j<COL;j++)
        {
            //printf("%c",tmp[(i*COL)+j]);
            lab[i][j] = tmp[(i*COL)+j];
        }   
    }
    return lab;
}


void imprimirLab(unsigned char **lab)
{
	int i,j;
	for(i=0;i<REN;i++)
    {
        printf("\n\r");
        for(j=0;j<COL;j++)
        {
            if(lab[i][j]=='*')printf("  ");
			else printf("%c ",lab[i][j]);
        }   
    }
}

Coordenada* crearCoordenada(int x,int y)
{
	Coordenada *nueva = malloc(sizeof(Coordenada));
	nueva->x=x;
	nueva->y=y;
	return nueva;
}


void imprimirCoordenada(void *dato)
{
	Coordenada *a = dato;
	printf("[%-2d,%-2d]", a->x,a->y);
}

int compararCoordenada(void *a,void *b)
{
	Coordenada *aa=a,*bb=b;
	if(aa->x==bb->x && aa->y==bb->y)
		return 1;
	return 0;
}


unsigned char alternativas(unsigned char **lab,Coordenada *coordenada)
{		
	unsigned char caracter;
	unsigned char banderas;
	banderas = 0;	
	//EVALUAR ALTERNATIVA Y REGISTRAR POSIBILIDAD DE MOVIMIENTO
	//EN UN REGISTRO DE BITS/BANDERAS	
	caracter = lab[coordenada->x-1][coordenada->y];
	if(caracter!='x' && caracter!='.' && caracter!='o' && caracter!='A')
		banderas |= ARRIBA;
	
	caracter = lab[coordenada->x+1][coordenada->y];
	if(caracter!='x' && caracter!='.' && caracter!='o' && caracter!='A')
		banderas |= ABAJO;
	
	caracter = lab[coordenada->x][coordenada->y+1];
	if(caracter!='x' && caracter!='.' && caracter!='o' && caracter!='A')
		banderas |= DERECHA;
	
	caracter = lab[coordenada->x][coordenada->y-1];
	if(caracter!='x' && caracter!='.' && caracter!='o' && caracter!='A')
		banderas |= IZQUIERDA;
	return banderas;	
}


void imprimirPosibles(unsigned char caminos)
{
	if(caminos&ARRIBA)
		printf("\n[1] ARRIBA");
	if(caminos&ABAJO)
		printf("\n[2] ABAJO");
	if(caminos&IZQUIERDA)
		printf("\n[8] IZQUIERDA");
	if(caminos&DERECHA)
		printf("\n[4] DERECHA");
}

void avanzar(unsigned char **lab,unsigned char caminos,Coordenada** coordenada, Pila *pila)
{
	if(caminos==1||caminos==2||caminos==4||caminos==8||caminos==0)
	{
		switch(caminos)
		{
			case 0:
				lab[(*coordenada)->x][(*coordenada)->y] = 'o';
				free(pop(pila));
				(*coordenada) = peek(pila);
				//printf("%d,%d",(*coordenada)->x,(*coordenada)->y);
				break;
			case 1:
				(*coordenada)->x--;
				break;
			case 2:
				(*coordenada)->x++;
				break;
			case 4:
				(*coordenada)->y++;
				break;
			case 8:
				(*coordenada)->y--;
				break;
			
		}
	}
	else
	{
		int opc=1;
		/*do
		{
			imprimirLab(lab);
			printf("\nPosible camino:");
			imprimirPosibles(caminos);
			printf("\ncapturar caminos:");
			scanf("\n%d",&opc);
			clear_buffer();
			
			opc=opc&caminos;
		}
		while(opc==0);*/
		opc=opc&caminos;
		if(opc!=1)
		{
			opc=2;
			opc=opc&caminos;
			if(opc!=2)
			{
				opc=4;
				opc=opc&caminos;
				if(opc!=4)
					opc=8;
			}
		}
			
		
		switch(opc)
		{
			case 1:
				(*coordenada)->x--;
				break;
			case 2:
				(*coordenada)->x++;
				break;
			case 4:
				(*coordenada)->y++;
				break;
			case 8:
				(*coordenada)->y--;
				break;
			default:
				printf("no existe el camino");
				break;
		}	
	}
		
}