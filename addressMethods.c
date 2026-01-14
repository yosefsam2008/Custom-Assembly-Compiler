#include "myheader.h"
/*
 * Function: funcAddress
 * ----------------------
 * Processes assembly instructions and generates machine code.
 *
 * line: Pointer to the string containing the assembly instruction.
 * binMachine: Pointer to the array of codeMachine arrays where the machine code will be stored.
 * size: Pointer to the integer representing the size of the binMachine array.
 * table: Pointer to the symbol table.
 * error: Pointer to the integer representing the error flag.
 * numOfPass: Integer representing the current pass number.
 * insCoun: Pointer to the integer representing the instruction count.
 *
 * Returns: void
 */
void funcAddress(StringP line,codeMachine **binMachine,int *size,symbolTable *table,int *error,int numOfPass,int *insCoun){
    /* Initialize variables */
StringP word = malloc(sizeof(char));
int wordloc = 0;
int i = -1;
int binloc = 4;
int curloc = *size;
int sourreg = 0;
 /* Define the methods and their corresponding binary representations */
methods method[] = {
{"mov","0000",4,3},{"cmp","0001",4,4},{"add","0010",4,3},{"sub","0011",4,3},
{"not","0100",0,3},{"clr","0101",0,3},{"lea","0110",2,3},{"inc","0111",0,3},
{"dec","1000",0,3},{"jmp","1001",0,2},{"bne","1010",0,2},{"red","1011",0,3},
{"prn","1100",0,4},{"jsr","1101",0,2},{"rts","1110",0,0},{"hlt","1111",0,0}
};
 /* Loop through the assembly instruction line */
do
wordloc = getname(wordloc,line,&word,' ');
while(word == NULL||strcmp(word,"")==0);
    /* Iterate through the methods to find a match */
for(;(++i)<16 && strcmp(method[i].func,word)!=0;);
   /* Check if the method was found */
if((i<16)==0){
(*error)=1;
printf("no method %s found\n",word);
return;

}
/* Increment instruction count and create new machine node */
(*insCoun)++;
if(crativeMachineNode(binMachine,size,numOfPass)==1){
	return;
	}
	 
curloc = (*size)-1;
 /* Store binary representation of the method */
(*binMachine)[curloc][binloc++] = method[i].bin[0];
(*binMachine)[curloc][binloc++] = method[i].bin[1];
(*binMachine)[curloc][binloc++] = method[i].bin[2];
(*binMachine)[curloc][binloc++] = method[i].bin[3];

 /* Process source operand */
if(method[i].sourOperlong>0){
do
wordloc = getname(wordloc,line,&word,',');
while(strcmp(word,"")==0);

if(removeWhiteSpace(&word)==1){
printf("illegal defanetion\n");
(*error) = 1;
}
/* Process destination operand */
if((*error) == 0){
if(registryAddress(0,curloc,size,&binloc,binMachine,word,numOfPass,error,insCoun)==1)sourreg = 1;
else if(immediateAddress(size,&binloc,binMachine,word,table,numOfPass,error,insCoun)==1);
else if(indexAdderss(curloc,size,&binloc,binMachine,word,table,numOfPass,error,insCoun)==1);
else if(directAddress(curloc,size,&binloc,binMachine,word,table,numOfPass,error,insCoun)==1);

}
}

if((*error) == 0 && method[i].destOperlong>0){
do
wordloc = getname(wordloc,line,&word,'\0');
while(strcmp(word,"")==0);

if(removeWhiteSpace(&word)==1){
printf("illegal defanetion\n");
(*error) = 1;
}
binloc = 10;
if(registryAddress(sourreg,curloc,size,&binloc,binMachine,word,numOfPass,error,insCoun)==1);
else if(immediateAddress(size,&binloc,binMachine,word,table,numOfPass,error,insCoun)==1);
else if(indexAdderss(curloc,&(*size),&binloc,binMachine,word,table,numOfPass,error,insCoun)==1);
else if(directAddress(curloc,size,&binloc,binMachine,word,table,numOfPass,error,insCoun)==1);

}

return;
}
/*
 * Function: immediateAddress
 * ---------------------------
 * Processes immediate addressing mode.
 *
 * size: Pointer to the integer representing the size of the binMachine array.
 * binloc: Pointer to the integer representing the current position in the binary machine code.
 * binMachine: Pointer to the array of codeMachine arrays where the machine code will be stored.
 * word: Pointer to the string representing the operand.
 * table: Pointer to the symbol table.
 * numofpass: Integer representing the current pass number.
 * error: Pointer to the integer representing the error flag.
 * insCoun: Pointer to the integer representing the instruction count.
 *
 * Returns: 1 if successful, otherwise 0.
 */
int immediateAddress(int *size,int *binloc,codeMachine **binMachine,StringP word,symbolTable *table,int numofpass,int *error,int *insCoun){

if(word[0] != '#') return 0;

char *endptr;

word[0] = ' ';
removeWhiteSpace(&word);
strtol(word,&endptr,10);

if(*endptr == '\0'){
(*insCoun)++;
if(crativeMachineNode(binMachine,size,numofpass)==1){
	return 0;
	}
numToBin(atoi(word),(*binMachine)[(*size)-1],2);
(*binloc) +=2;
return 1;
}



symbolTable *current = table;

while(current != NULL){

if(strcmp(current->symbol,word)==0){
(*insCoun)++;
if(crativeMachineNode(binMachine,size,numofpass)==1){
	(*error) = 1;
	return 0;
	}
if(current->type == MDEFINE){
numToBin(current->val,(*binMachine)[(*size)-1],2);
binloc +=2;
return 1;
}
}

current = current->next;

}

if(numofpass != 1){
printf("%s illegal defanetion\n",word);
(*error) = 1;
}
else{
(*insCoun)++;
if(crativeMachineNode(binMachine,size,numofpass)==1){
	(*error) = 1;
	return 0;
	}
	(*binMachine)[(*size)-1][0] = '?';
}


return 1;

}
/*
 * Function: directAddress
 * ------------------------
 * Processes direct addressing mode.
 *
 * cursize: Integer representing the current size.
 * size: Pointer to the integer representing the size of the binMachine array.
 * binloc: Pointer to the integer representing the current position in the binary machine code.
 * binMachine: Pointer to the array of codeMachine arrays where the machine code will be stored.
 * word: Pointer to the string representing the operand.
 * table: Pointer to the symbol table.
 * numofpass: Integer representing the current pass number.
 * error: Pointer to the integer representing the error flag.
 * insCoun: Pointer to the integer representing the instruction count.
 *
 * Returns: 1 if successful, otherwise 0.
 */
int directAddress(int cursize,int *size,int *binloc,codeMachine **binMachine,StringP word,symbolTable *table,int numofpass,int *error
,int * insCoun){

if(isInTheTable(word,&table,DATA)==0 && isInTheTable(word,&table,code)==0 && isInTheTable(word,&table,EXTERNAL)==0  && isInTheTable(word,&table,ENTRY)==0 && numofpass > 1){
printf("Can't find value '%s'\n",word);
(*error) = 1;
return 0;
}
    	
    	(*binloc)++;
	(*binMachine)[cursize][(*binloc)++] = '1';
    	(*insCoun)++;
    	if(crativeMachineNode(binMachine,size,numofpass)==1){
	return 0;
	}
	
	if(isInTheTable(word,&table,DATA)==0 && numofpass == 1){
	(*binMachine)[(*size)-1][0] = '?';
	return 1;
	}
	
	symbolTable *current = table;

	while(current != NULL){

	if(strcmp(current->symbol,word)==0){
	
	numToBin(current->val,(*binMachine)[(*size)-1],2);
	(*binMachine)[(*size)-1][12] = current->are[0];
	(*binMachine)[(*size)-1][13] = current->are[1];

	(*binloc) +=2;
	
	if(current->type == EXTERNAL){
	int len = ++current->uses[0];
	int *temp = realloc(current->uses, len * sizeof(int));

    	if (temp == NULL) {
        printf("Memory reallocation failed\n");
        free(current->uses); 
        return 1;
    	}

   	 current->uses = temp;
   	 current->uses[len-1] = (*size)-1;
   	 
	}
	
	
	return 1;
}

current = current->next;

}

(*error) = 1;
return 0;
}
/*
 * Function: indexAdderss
 * -----------------------
 * Processes index addressing mode.
 *
 * cursize: Integer representing the current size.
 * size: Pointer to the integer representing the size of the binMachine array.
 * binloc: Pointer to the integer representing the current position in the binary machine code.
 * binMachine: Pointer to the array of codeMachine arrays where the machine code will be stored.
 * word: Pointer to the string representing the operand.
 * table: Pointer to the symbol table.
 * numofpass: Integer representing the current pass number.
 * error: Pointer to the integer representing the error flag.
 * insCoun: Pointer to the integer representing the instruction count.
 *
 * Returns: 1 if successful, otherwise 0.
 */
int indexAdderss(int cursize,int *size,int *binloc,codeMachine **binMachine,char word[],symbolTable *table,int numofpass,int *error,int * insCoun){

char str[strlen(word)];
int i = 0;
if(word[0] == '['){
 return 0;
 }

for(;i<strlen(word);i++){
if(word[i]=='[')break;

str[i] = word[i];
}



if(i>=strlen(word)-1){

return 0;
}

str[i] = '\0';

(*binMachine)[cursize][(*binloc)] = '1';
(*binloc) +=2;


if(isInTheTable(str,&table,DATA)!=0 || isInTheTable(str,&table,ENTRY) != 0){
symbolTable *current = table;

while(current != NULL){

if(strcmp(current->symbol,str)==0){
(*insCoun)++;
if(crativeMachineNode(binMachine,size,numofpass)==1){
	return 0;
	}
	numToBin(current->val,(*binMachine)[(*size)-1],2);
	(*binMachine)[(*size)-1][12] = current->are[0];
	(*binMachine)[(*size)-1][13] = current->are[1];
	
}

current = current->next;

}
}
else {
	if(numofpass != 1){
	printf("Can't found the array %s\n",word);
	(*error)=1;
	return 0;
	}
	else{
	(*insCoun)++;
	if(crativeMachineNode(binMachine,size,numofpass)==1){
	return 0;
	}
	(*binMachine)[(*size)-1][0] = '?';
	
	}
	}

int j = 0;

for(++i;i<strlen(word) && word[i]!=']';i++){
if(word[i] == '\0'){
	(*error) = 1;
	printf("ilegal index\n");
return 0;
}
str[j++] = word[i];
}
str[j] = '\0';

if(i>strlen(word)){
(*error) = 1;
printf("ilegal index\n");
return 0;
}

char *endptr;

strtol(str,&endptr,10);

if(*endptr == '\0'){
(*insCoun)++;
	if(crativeMachineNode(binMachine,size,numofpass)==1){
		return 0;
		}
	numToBin(atoi(str),(*binMachine)[(*size)-1],2);
	
}
	else if(isInTheTable(str,&table,MDEFINE)!=0){
	
	symbolTable *current = table;

	while(current != NULL){

	if(strcmp(current->symbol,str)==0 && current->type == MDEFINE){
(*insCoun)++;
	if(crativeMachineNode(binMachine,size,numofpass)==1){
	return 0;
	}
	numToBin(current->val,(*binMachine)[(*size)-1],2);
	
	
	}

	current = current->next;

	}
	
	}
	else {
	if(numofpass != 1){
	(*error) = 1;
	printf("illegal value\n");
	return 0;
	}
	else{
	(*insCoun)++;
	if(crativeMachineNode(binMachine,size,numofpass)==1){
	return 0;
	}
	(*binMachine)[(*size)-1][0] = '?';
	
	}
	}


return 1;
}
/*
 * Function: registryAddress
 * --------------------------
 * Processes registry addressing mode.
 *
 * prevreg: Integer indicating if a registry was previously used.
 * curloc: Integer representing the current location.
 * size: Pointer to the integer representing the size of the binMachine array.
 * binloc: Pointer to the integer representing the current position in the binary machine code.
 * machine: Pointer to the array of codeMachine arrays where the machine code will be stored.
 * word: Pointer to the string representing the operand.
 * numofpass: Integer representing the current pass number.
 * error: Pointer to the integer representing the error flag.
 * insCoun: Pointer to the integer representing the instruction count.
 *
 * Returns: 1 if successful, otherwise 0.
 */
int registryAddress(int prevreg,int curloc,int *size,int *binloc,codeMachine **machine,StringP word,int numofpass,int *error,int *insCoun){
 /* Define the registry names and their binary representations */
struct regi{

	char name[3];
	char bin[4];

}reg[] = {
{"r0","000"},{"r1","001"},{"r2","010"},{"r3","011"},
{"r4","100"},{"r5","101"},{"r6","110"},{"r7","111"}
};


int i = 0;
for(;i<8 && (strcmp(word,reg[i].name) != 0);i++);

if(i>=8)
return 0;


(*machine)[curloc][(*binloc)++] = '1';
(*machine)[curloc][(*binloc)++] = '1';

if(prevreg != 1){
(*insCoun)++;
if(crativeMachineNode(machine,size,numofpass)==1){
	return 0;
	}
}
else{
(*binloc)++;
}
(*machine)[(*size)-1][(*binloc)-4] = reg[i].bin[0]; 
(*machine)[(*size)-1][(*binloc)-3] = reg[i].bin[1]; 
(*machine)[(*size)-1][(*binloc)-2] = reg[i].bin[2];


return 1;

}
