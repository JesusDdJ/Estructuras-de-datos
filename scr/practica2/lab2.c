#include <stdio.h>

#include "../Estructuras/listadoble/listadoble.h"
#include "../captura/captura.h"

#define LONGITUD 5
//>mingw32-make -C scr\Estructuras\listadoble
//>mingw32-make -C scr\captura
//>mingw32-make -C scr\practica2
//>bin\practica2.exe

typedef struct
{
	unsigned int matricula;
	char nombre[64];
	int semestres;
	float promedio;
}Alumno;

void* crearAlumno(ListaD *lista);
void imprimirAlumno(void *dato);
int compararMatricula(ListaD *lista ,unsigned int matricula);
int compararxMatricula(void *a, void *b);
int compararxNombre(void *a, void *b);
int compararxSemestres(void *a, void *b);
int compararxPromedio(void *a, void *b);
void BuscarAlumno(ListaD* lista,int opc);

int main(void)
{
	int opcion,opc,ciclo;
	unsigned int buscar;
	
	ciclo=0;
	
	ListaD lista, aux;
	lista = inicializarListaD();
	mostrarListaD(lista,1);
	lista.imprimir = &imprimirAlumno;
	//int x;
	//char cadena[LONGITUD];
	
	while(ciclo!=1)
	{
		printf("\n[1]Registrar alumno");
		printf("\n[2]Desplegar alumno");
		printf("\n[3]Reordenar");
		printf("\n[4]Buscar alumno");
		printf("\n[5]Borrar alumno");
		printf("\n[6]Finalizar programa");
		printf("\nCapturar opcion:");
		scanf("%d",&opcion);
		clear_buffer();
		
		switch(opcion)
		{
			case 1:
				insertarFinal(&lista,crearAlumno(&lista));
				aux = inicializarListaD();
				aux.comparar = &compararxMatricula; 
				aux.imprimir = lista.imprimir;
				reordenarListaD(&lista,&aux);
				break;
			case 2:
				printf("\n[1] Ascendente");
				printf("\n[2] Descendente");
				printf("\ncaptura el orden a imprimir:");
				scanf("%d",&opc);
				clear_buffer();
				if(opc==1||opc==2)
				{
					mostrarListaD(lista,opc);
				}
				else
				{
					printf("\nerror");
				}
				break;
			case 3:
				aux = inicializarListaD();
				printf("\n[1]Ordenar por matricula");
				printf("\n[2]Ordenar por nombre");
				printf("\n[3]Ordenar por semetres");
				printf("\n[4]Ordenar por promedio");
				printf("\nCapturar opcion:");
				scanf("%d",&opc);

				switch(opc)
				{
					case 1: 
						aux.comparar = &compararxMatricula; 
						break;
					case 2: 
						aux.comparar = &compararxNombre; 
						break;
					case 3: 
						aux.comparar = &compararxSemestres; 
						break;
					case 4: 
						aux.comparar = &compararxPromedio; 
						break;
					default:
						printf("Opción inválida.\n");
       
				}
				aux.imprimir = lista.imprimir;
				reordenarListaD(&lista,&aux);
				break;
			case 4:
				printf("\n[1]Buscar por matricula");
				printf("\n[2]Buscar por nombre");
				printf("\n[3]Buscar por semetres");
				printf("\n[4]Buscar por promedio");
				printf("\nCapturar opcion:");
				scanf("%d",&opc);
				
				BuscarAlumno(&lista,opc);
				break;
			case 5:
				printf("ingresa matricula a eliminar:");
				scanf("%u",&buscar);
				while (getchar() != '\n' && getchar() != EOF);
				int pos=compararMatricula(&lista,buscar);
				if(pos!=-1)
				{
					eliminarEnPosicion(&lista,pos);
				}
				else
				{
					printf("\nno existe el matricula");
				}
				break;
			case 6:
				ciclo=1;
			default:
				break;
		}
	}
/*
	inputEntero("\n Captura x: ",&x);
	inputCadena("\n Captura nombre: ",cadena,LONGITUD); 
	inputEntero("\n Captura x: ",&x);
	inputCadena("\n Captura nombre: ",cadena,LONGITUD); 
	inputEntero("\n Captura x: ",&x);
	inputCadena("\n Captura nombre: ",cadena,LONGITUD); 
	
	printf("\n %d %s",x,cadena);
	printf("\n %d %s",x,cadena);
*/

	return 0;
}

void imprimirAlumno(void *dato) 
{
    Alumno *alumno = (Alumno *)dato;  
    printf("Matricula: %u, Nombre: %s, Semestres: %d, Promedio: %.2f", 
           alumno->matricula, alumno->nombre, alumno->semestres, alumno->promedio);
}
void* crearAlumno(ListaD *lista)
{
	Alumno *nuevo;
	int i;
	char aux[64];
	
	nuevo= malloc(sizeof(Alumno));
	printf("capturar matricula:");
	scanf("%u",&nuevo->matricula);
	clear_buffer();
	i=compararMatricula(lista,nuevo->matricula);
	while(i!=-1)
	{
		printf("ya se ha registrado el matricula, registra otro:");
		scanf("%u",&nuevo->matricula);
		clear_buffer();
		i=compararMatricula(lista,nuevo->matricula);
	}		
	printf("capturar nombre:");
	fgets(aux,64,stdin);
	for(i=0;i<64;i++)
	{
		if(aux[i]=='\n')
		{
			aux[i]='\0';
			break;
		}
	}
	strncpy(nuevo->nombre, aux, 63);
	printf("capturar semestre:");
	scanf("%d",&nuevo->semestres);
	clear_buffer();
	printf("capturar promedio:");
	scanf("%f",&nuevo->promedio);
	clear_buffer();
	
	return nuevo;	
}
int compararMatricula(ListaD *lista ,unsigned int matricula)
{
	NodoD *p;
	int i=0;	
	for( p = lista->inicio ;  p!=NULL ; p = p->sig  )
	{
		Alumno *alumno = (Alumno *)p->dato;
		if(alumno->matricula==matricula)
		{
			return i;
		}
		i++;
	}
	return -1;

}
int compararxMatricula(void *a, void *b) {
    Alumno *aa = (Alumno*) a;
    Alumno *bb = (Alumno*) b;
	if(aa->matricula < bb->matricula)
    {
		return -1;
	}
    else if(aa->matricula > bb->matricula)
	{
		return 1;
	}
    else 
	{
		return 0;
	}
}
int compararxNombre(void *a, void *b) {
    Alumno *aa = (Alumno*) a;
    Alumno *bb = (Alumno*) b;
    return strcmp(aa->nombre,bb->nombre);
}
int compararxSemestres(void *a, void *b) {
    Alumno *aa = (Alumno*) a;
    Alumno *bb = (Alumno*) b;
	if(aa->semestres < bb->semestres)
    {
		return -1;
	}
    else if(aa->semestres > bb->semestres)
	{
		return 1;
	}
    else 
	{
		return 0;
	}
}
int compararxPromedio(void *a, void *b) {
    Alumno *aa = (Alumno*) a;
    Alumno *bb = (Alumno*) b;
    if(aa->promedio < bb->promedio)
	{
		return -1;
	}
    else if(aa->promedio > bb->promedio)
	{
		return 1;
	}
    else 
	{
		return 0;
	}
}
void BuscarAlumno(ListaD* lista,int opc)
{
	NodoD *p;
	Alumno b;
	char aux[64];
	int cont=0;
		
	switch(opc) 
	{
		case 1: 
			printf("captura matricula:");
			scanf("%u",&b.matricula);
			while (getchar() != '\n' && getchar() != EOF);
			break;
		case 2: 
			printf("captura nombre:");
			fflush(stdin);
			fgets(aux,63,stdin);
			for(int i=0;i<64;i++)
			{
				if(aux[i]=='\n')
				{
					aux[i]='\0';
					break;
				}
			}
			strncpy(b.nombre, aux, 63);
			break;
		case 3: 
			printf("captura semestre:");
			scanf("%d",&b.semestres);
			while (getchar() != '\n' && getchar() != EOF);
			break;
		case 4: 
			printf("captura promedio:");
			scanf("%f",&b.promedio);
			while (getchar() != '\n' && getchar() != EOF);
			break;
		default:
			printf("Opción inválida.\n");
			return;
	}
	for(p = lista->inicio; p!= NULL; p = p->sig)
	{
		Alumno *a = (Alumno *)p->dato;
		
		switch(opc)
		{
			case 1:
				if(a->matricula==b.matricula)
				{
					imprimirAlumno(p->dato);
					cont=1;
				}
				break;
			case 2:
				if(strcmp(a->nombre,b.nombre)==0)
				{
					imprimirAlumno(p->dato);
					cont=1;
				}
				break;
			case 3:
				if(a->semestres==b.semestres)
				{
					imprimirAlumno(p->dato);
					cont=1;
				}
				break;
			case 4:
				if(a->promedio==b.promedio)
				{
					imprimirAlumno(p->dato);
					cont=1;
				}
				printf("\n");
		}
	}
	if(cont!=1)
	{
		printf("\nNo se encontro al alumno ");
	}
}
