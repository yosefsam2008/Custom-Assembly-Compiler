#ifndef MYHEADER_H
#define MYHEADER_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>


#define MDEFINE 1
#define DATA 2
#define code 3
#define EXTERNAL 4
#define ENTRY 5
#define MAX_LINE 80
#define INITIALIZ "00000000000000"


typedef char *StringP;
typedef char codeMachine[15];

typedef struct symbolTable{

	char symbol[82];
	int type;
	int val;
	char are[2];
	int *uses;
	struct symbolTable *next;

}symbolTable;


typedef struct methods{

	StringP func;
	StringP bin;
	int sourOperlong;
	int destOperlong;

}methods;

/*if the numOfPass is not 1 so the method only increase the size*/
int crativeMachineNode(codeMachine **binMachine,int *size,int numOfPass);

void numToBin(int num,char bin[],int disfromstart);

void funcAddress(StringP line,codeMachine **binMachine,int *size,symbolTable *table,int *error,int numOfPass,int *insCoun);

int directAddress(int cursize,int *size,int *binloc,codeMachine **binMachine,StringP word,symbolTable *table,int numofpass,int *error,
int *insCoun);

int immediateAddress(int *size,int *binloc,codeMachine **binMachine,StringP word,symbolTable *table,int numofpass,int *error,int *insCoun);

int indexAdderss(int cursize,int *size,int *binloc,codeMachine **binMachine,char word[],symbolTable *table,int numofpass,int *error,int * insCoun);

int registryAddress(int prevreg,int curloc,int *size,int *binloc,codeMachine **machine,StringP word,int numofpass,int *error,int *insCoun);

/*return 1 if is found 0 if not*/
int isInTheTable(StringP str,symbolTable **head,int type);

int removeWhiteSpace(StringP *str);

int getname(int size,StringP sour,StringP *str,char delim);

int getLine(StringP str,StringP *line);

int fileToString(StringP *str,StringP *amname);

int firstPass(StringP str,symbolTable **head,codeMachine **binMachine,int *insCoun,int *counDef);

int entryfile(StringP filename,symbolTable **head);

int externfile(StringP filename,symbolTable **head);

void processFile(FILE *file, char *fileName);

#endif 
