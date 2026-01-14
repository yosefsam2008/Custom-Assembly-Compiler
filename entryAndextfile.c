#include "myheader.h"
/*
    Function: entryfile

    Description:
    This function generates an entry file containing symbols marked as ENTRY.

    Parameters:
    - filename: Name of the entry file to be created
    - head: Pointer to the symbol table

    Returns:
    - 0: If the entry file is successfully created
    - 1: If there is an error opening the file
*/
int entryfile(StringP filename,symbolTable **head){
	
	FILE *entryfile;
	int createfile = 0;
	symbolTable *current = *head;
	current = current->next;
	
	for(;current != NULL;current = current->next){
	
	if(current->type == ENTRY){
	
	if(createfile == 0){
	entryfile = fopen(filename, "w");
	if (entryfile == NULL) {
        printf("Error opening file\n");
        return 1; 
    	}
    	createfile = 1;
    	}
    	
    	 fprintf(entryfile,"%s %d\n",current->symbol,current->val);
    	
	}
	
	}
	
	
	
	return 0;

}

/*
    Function: externfile

    Description:
    This function generates an extern file containing symbols marked as EXTERNAL.

    Parameters:
    - filename: Name of the extern file to be created
    - head: Pointer to the symbol table

    Returns:
    - 0: If the extern file is successfully created
    - 1: If there is an error opening the file
*/
int externfile(StringP filename,symbolTable **head){
	
	FILE *entryfile;
	int createfile = 0;
	symbolTable *current = *head;
	current = current->next;
	
	for(;current != NULL;current = current->next){
	
	if(current->type == EXTERNAL){
	
	if(createfile == 0){
	entryfile = fopen(filename, "w");
	if (entryfile == NULL) {
        printf("Error opening file\n");
        return 1; 
    	}
    	createfile = 1;
    	}
    	int len = current->uses[0];
    	int i = 1;
    	for(;i<len;i++){
    	 fprintf(entryfile,"%s %d\n",current->symbol,current->uses[i]);
    	}
	}
	
	}
	
	
	
	return 0;

}









