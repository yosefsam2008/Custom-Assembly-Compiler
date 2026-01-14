
#include "myheader.h"
/*
    Function: firstPass

    Description:
    This function performs the first pass of the assembly code. It reads the input assembly code line by line, 
    processes each line, and generates the corresponding machine code. It also builds the symbol table and handles 
    various directives such as .define, .data, .string, .extern, and .entry.

    Parameters:
    - str: Pointer to the input assembly code string
    - head: Pointer to the symbol table
    - binMachine: Pointer to the array storing machine code
    - insCoun: Pointer to the instruction counter
    - counDef: Pointer to the data counter

    Returns:
    The function returns the length of the machine code or -1 if an error occurs.
*/
 
int firstPass(StringP str,symbolTable **head,codeMachine **binMachine,int *insCoun,int *counDef){
	
	int numOfPass = 1;
	int binloclong = 0;
    /* Loop through the two passes */
	for(;numOfPass <= 2;numOfPass++){
	
	
    	int lineNum = 0;
    	int wordNum = 0;
    	char isSymbolDefine[80] = "";
    	StringP line = NULL;
    	StringP word = NULL;
    	symbolTable *current = (*head);
	
	StringP endptr = NULL;
	int size = 100;
	int thereIsDefine = 0;
	int error = 0;
	symbolTable *temp = (symbolTable*)malloc(sizeof(symbolTable));
    	 /* Loop through each line of the input assembly code */
    	while(1){
    	
    	if(thereIsDefine == 1){
    	temp = (symbolTable*)malloc(sizeof(symbolTable));
    	strcpy(temp->symbol,"10");
    	temp->next = NULL;
    	thereIsDefine = 0;
    	}
    	 /* Read the line from the input assembly code */
    	lineNum = getname(lineNum,str,&line,'\n');
    	if(lineNum == -1){
    	if(numOfPass == 1){
    	binloclong = size;
    	}
    	break;
    	
    	}
    	if(strcmp(line,"")==0 || line[0] == ';') continue;
    	strcpy(isSymbolDefine,"");
    	/* Process each word in the line */
    	while(1){
  
    	wordNum = getname(wordNum,line,&word,' ');   	
    	if(strcmp(word,"")==0) continue;
    	/* Handle the .define directive */
    	if(strcmp(word,".define")==0){

    	if(numOfPass != 1)break;
    	
    	
    	wordNum = getname(wordNum,line,&word,'=');
    	
    	if(removeWhiteSpace(&word)==1){
    	printf("unclear name of defination\n");
    	error = 1;
    	break;
    	}
    	
    	if(isInTheTable(word,head,MDEFINE)!=0){
    	printf("value is aleardy in the table\n");
    	error = 1;
    	break;
    	
    	}
    	
    	strcpy(temp->symbol,word);
    	temp->type = MDEFINE;
    	
    	word = NULL;
    	wordNum++;
    	wordNum = getname(wordNum,line,&word,'\0');
    	
    	
    	if(removeWhiteSpace(&word)==1){
    	printf("unclear definition '%s'\n",line);
    	error = 1;
    	break;
    	}
    	
    	int val = 0;
    	StringP check;
    	val = strtod(word, &check);
	if(check == word||*check != '\0'){
	printf("definition is not a real number\n");
	error = 1;
	break;
	}
	else
	temp->val = val;
    	
    	
    	thereIsDefine = 1;
    	break;
    	}
    	 /* Handle label definition */
    	if(line[wordNum-2] == ':'){
    	
    	if(numOfPass == 1){
    	if(strcmp(isSymbolDefine,"")!=0){
    	printf("you can't initialize two label in the same line\n");
    	error = 1;
 	break;
    	}
    	word[strlen(word)-1] = '\0';
    	strcpy(isSymbolDefine,word);
    	if(isInTheTable(isSymbolDefine,head,DATA)!=0 || isInTheTable(isSymbolDefine,head,code)!=0){
    	printf("label %s is aleardy in the table\n",isSymbolDefine);
    	error = 1;
    	break;
    	}
    	
    	
    	if(isInTheTable(isSymbolDefine,head,ENTRY)!=0){
    	
    	symbolTable *currentNode = *head;

	while(currentNode != NULL){

	if(strcmp(currentNode->symbol,isSymbolDefine)==0){
	
	thereIsDefine = 1;
	currentNode->type = ENTRY;
	currentNode->val = size;
	
	}

	currentNode = currentNode->next;

	}
	
    	
    	}
    	if(thereIsDefine == 0){
    	thereIsDefine = 1;
    	temp->val = size;
    	temp->type = code;  	
    	
    	strcpy(temp->symbol,isSymbolDefine);
    	strcpy(temp->are,"10");
    	}
    	
    	}
    	
    	char newline[82];
    	int n = 0;
    	int newn = 0;
    	for(;line[++n] != ':';);
    	for(;line[++n] == ' ';);
    	for(;n<strlen(line);n++){
    	newline[newn++] = line[n];
    	}
    	newline[newn] = '\0';
    	strcpy(line,newline);
    	wordNum = 0;
    	continue; 	
    	}
    	/* Handle .data and .string directives */
    	if(strcmp(word,".data")==0 || strcmp(word,".string")==0){

	if(strcmp(isSymbolDefine,"")!=0){
    	temp->type = DATA;
    	
    	}

    	
    	if(strcmp(word,".data")==0){
    	
    	
    	while(1){
    	
    	wordNum = getname(wordNum,line,&word,',');
    	if(removeWhiteSpace(&word)==1){
    	printf("unclear define\n");
    	error = 1;
    	break;
    	}
	strtol(word,&endptr,10);
	(*counDef)++;
	if(crativeMachineNode(binMachine,&size,numOfPass)==1){
	error = 1;
	break;
	}
	
	if(*endptr == '\0'){

	numToBin(atoi(word),(*binMachine)[size-1],0);
	
	}
	
	else if(isInTheTable(word,head,MDEFINE)==1){
	
	symbolTable *currentNode = *head;

	while(currentNode != NULL){

	if(strcmp(currentNode->symbol,word)==0){
	
	numToBin(currentNode->val,(*binMachine)[size-1],0);
	
	}

	currentNode = currentNode->next;

	}
	
	}
	else{
	if(numOfPass==1){
	(*binMachine)[size-1][0] = '?';
	}
	else{
	printf("can't find the value '%s'\n",word);
	error = 1;
	}
	}
	
	
    	if(wordNum == -1){
    		break;
    	}
    	
    	}
    	
    	
    	}
    	
    	
    	else if(strcmp(word,".string")==0){
    	
    	for(++wordNum;isspace(line[wordNum]);wordNum++);
    	
    	if(line[wordNum-1] != '"'){
    	 printf("you forgot write '\"' in the start of the string\n");
    	 error = 1;
    	 break;
    	}
    	
    	for(;line[wordNum] == '\0' || line[wordNum] != '"';wordNum++){
    	
    	if(line[wordNum] == '\0'){
    	printf("you forgot write '\"' in the end of the string\n");
    	error = 1;
    	break;
    	}
    	(*counDef)++;
    	if(crativeMachineNode(binMachine,&size,numOfPass)==1){
	error = 1;
	break;
	}
	numToBin(line[wordNum],(*binMachine)[size-1],0);
    	
    	}
    	(*counDef)++;
    	if(crativeMachineNode(binMachine,&size,numOfPass)==1){
	error = 1;	/*null*/
	break;
	}
    	
    	}
    	break;
    	}
    	/* Handle .extern and .entry directives */
    	if(strcmp(word,".extern") ==0|| strcmp(word,".entry")==0){
    	
    	
    	
    	
    	
    	if(strcmp(word,".extern")==0){
    	temp->type = EXTERNAL;
    	strcpy(temp->are,"01");
    	temp->uses = malloc(sizeof(int));
    	temp->uses[0]=1;
    	}
    	
    	else{
    	 /* Handle label initialization */
    	wordNum = getname(wordNum,line,&word,'\0');
    	if(removeWhiteSpace(&word)==1){
    	printf("unclear label '%s'\n",word);
    	error = 1;
    	break;
    	}
    	
    	
    	if(isInTheTable(word,head,DATA)==1 || isInTheTable(word,head,code)==1){
    	
    	symbolTable *currentNode = *head;

	while(currentNode != NULL){

	if(strcmp(currentNode->symbol,word)==0){
	
	strcpy(currentNode->are,"10");
	currentNode->type = ENTRY;
	break;
	
	}

	currentNode = currentNode->next;

    	
    	}
    	
    	
    	}
    	else{
    	strcpy(temp->are,"10");	
    	temp->type = ENTRY;
    	}
    	
    	break;
    	}
    	
    	wordNum = getname(wordNum,line,&word,'\0');
    	if(removeWhiteSpace(&word)==1){
    	printf("unclear label '%s'\n",word);
    	error = 1;
    	break;
    	}
    	
    	if(isInTheTable(word,head,ENTRY)==1){
    	printf("you can't initialize '%s' twice\n",word);
    	error = 1;
    	break;
    	}
    	
    	thereIsDefine = 1;
    	temp->val = 0;
    	strcpy(temp->symbol,word);
    	
    	
    	
    	break;
    	
    	}
    	
    	 /* Process the address function */
    	funcAddress(line,binMachine,&size,*head,&error,numOfPass,insCoun);
    	break;
    	}
    	if(numOfPass == 1){
    	if(current->next != NULL){
    	while(current->next != NULL)
    		current = current->next;
    	}
    	if(thereIsDefine == 1){
	current->next = temp;
	current = current->next;
	
	}
	}
	
    	wordNum = 0;
    	
    	}
    	
    	
    	if(error != 0){  	
    	return -1;
    	}
    	
    	
    }
    
    (*counDef) /= 2;
    (*insCoun) /= 2;
    return binloclong;
}





/*
    Function: crativeMachineNode

    Description:
    This function creates a new node in the machine code array.

    Parameters:
    - binMachine: Pointer to the array storing machine code
    - size: Pointer to the size of the array
    - numOfPass: Current pass number

    Returns:
    The function returns 0 on success and 1 on failure.
*/

int crativeMachineNode(codeMachine **binMachine,int *size,int numOfPass){
  ++(*size);
  if(numOfPass != 1) return 0;
  
	codeMachine *temp = realloc(*binMachine, (*size)* sizeof(codeMachine));
	if((*binMachine)==NULL){

	printf("Memory allocation failed\n");
	return 1;

	}
	*binMachine = temp;
	
strcpy((*binMachine)[(*size)-1],INITIALIZ);
return 0;
}
/*
    Function: isInTheTable

    Description:
    This function checks if a symbol exists in the symbol table.

    Parameters:
    - str: Pointer to the symbol name
    - head: Pointer to the symbol table
    - type: Type of the symbol to check (0 for all types)

    Returns:
    The function returns 1 if the symbol exists in the table for the specified type, otherwise 0.
*/
int isInTheTable(char *str,symbolTable **head,int type){
/*
if type is 0 so it check for all the types 

*/
symbolTable *current = *head;
current = current->next;
while(current != NULL){

	if(strcmp((current->symbol),str) == 0){
	if(type != 0){
		if(current->type == type)
			return 1;
	}
	else 
	return 1;	
		
	}
	current = current->next;


}
return 0;



}

/*
    Function: numToBin

    Description:
    This function converts a decimal number to its binary representation and stores it in a character array.

    Parameters:
    - num: Decimal number to be converted
    - bin: Character array to store the binary representation
    - disfromstart: Distance from the start of the character array to begin storing the binary representation

    Returns:
    The function has no return value.
*/
void numToBin(int num,char bin[],int disfromstart){
if(disfromstart < 0) return;
int i = strlen(bin)-disfromstart-1;

for(;i >=0;i--,num >>= 1){
bin[i] = (char)((num&1)+'0');

}


}
/*
    Function: removeWhiteSpace

    Description:
    This function removes white spaces from a string.

    Parameters:
    - str: Pointer to the string from which white spaces are to be removed

    Returns:
    The function returns 1 if white spaces were present in the middle of the text, otherwise 0.
*/
int removeWhiteSpace(StringP *str){
/*
1 - space in the middle of the text
0 - only in the start and the end
*/
struct spaceIn{

unsigned int inText:2;
unsigned int returnInText:1;

}spaceIn;

spaceIn.inText = 2;
spaceIn.returnInText = 0;

StringP newStr = (char *)malloc(sizeof(char)*(strlen(*str)));
int i = 0;
int newI = 0;


if(newStr == NULL){

	printf("Memory allocation failed\n");
	return -1;

	}
	
if((*str) == NULL) {
printf("there is no text\n");
return -1;
}

for(;(*str)[i] != '\0';i++){

if((*str)[i] == ' ' || (*str)[i] == '\t'){
if(spaceIn.inText == 1){
spaceIn.inText = 0;
}
else if(spaceIn.inText == 0 && ((*str)[i-1] != ' ' && (*str)[i-1] != '\t')){
spaceIn.returnInText = 1;
}
continue;
}


else{
spaceIn.inText = 1;
newStr[newI++] = (*str)[i];
}
}


newStr[newI] = '\0';
(*str) = newStr;

return spaceIn.returnInText;


}


/*
    Function: fileToString

    Description:
    This function reads content from a file and stores it in a string.

    Parameters:
    - str: Pointer to the string where the content of the file is stored
    - amname: Pointer to the name of the file

    Returns:
    The function returns 0 on success and 1 if the file does not exist.
*/

int fileToString(StringP *str,StringP *amname){


FILE *file = NULL;

file = fopen((*amname), "r");


if(file == NULL){
printf("there is no file like '%s'!\n",(*amname));
return 1;
}



	int size = 0;
	char c;
	 while(1){
	
	(*str) = (StringP)realloc((*str), (size + 1) * sizeof(char));
	if((*str)==NULL){
	 printf("Memory allocation failed\n");
        	return 1;
	}
	
	if(fscanf(file, "%c", &c)!=1){
	
	(*str)[size] = '\0';
	return 0;
	}
	
	(*str)[size++] = c;
	
	}
	
return 0;
}


/*
    Function: getname

    Description:
    This function reads a word from a string.

    Parameters:
    - size: Size of the string
    - sour: Pointer to the string
    - str: Pointer to the word
    - delim: Delimiter character

    Returns:
    The function returns the position of the next word or -1 if the end of the string is reached.
*/

int getname(int size,StringP sour,StringP *str,char delim){
	char c;
	int strsize = 0;
	
	 while(1){
	 if(sour == NULL){
	scanf("%c",&c);
	}
	else{
	
	c = sour[size++];
	
	}
	
	(*str) = realloc((*str), (strsize + 1) * sizeof(char));
	if((*str)==NULL){

	printf("Memory allocation failed\n");
	return 0;
	}
	if(c=='\0'){
	(*str)[strsize] = '\0';
	return -1;	
	}
	
	if(c==delim || (delim == ' ' && c == '\t')){
	
	
	(*str)[strsize] = '\0';
	return size;
	}
	
	(*str)[strsize++] = c;
	
	}
	
	
	
}







