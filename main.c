#include "myheader.h"
/*
    Function: readFromFile

    Description:
    This function reads and prints the contents of a file line by line.

    Parameters:
    - filename: Name of the file to be read

    Returns:
    The function has no return value.
*/
void readFromFile(const char* filename) {
    FILE *file = fopen(filename, "r"); 
    if (file != NULL) {
        char buffer[100];
        printf("Contents of %s:\n", filename);
        while (fgets(buffer, sizeof(buffer), file) != NULL) { 
            printf("%s", buffer); 
        }
        fclose(file); 
    } else {
        printf("Error opening file: %s\n", filename);
    }
}

/*
    Function: addtext

    Description:
    This function appends a string to another string.

    Parameters:
    - str: Pointer to the string to which another string will be appended
    - stradd: String to append

    Returns:
    The function has no return value.
*/
void addtext(StringP *str,StringP stradd){
	
	int i;
	if((*str) == NULL) i = 0;
	else i = strlen((*str));
	
	int ai = 0;
	for(;ai < strlen(stradd);ai++,i++){
	
	(*str) = (StringP)realloc((*str), (i + 1) * sizeof(char));
	if((*str) == NULL){
	printf("Memory reallocation failed\n");
        free((*str));
        return;
	}
	(*str)[i] = stradd[ai];
	
	}
	(*str)[i] = '\0';

}
/*
    Function: lineToSymbol

    Description:
    This function converts a binary string to a symbol representation.

    Parameters:
    - s: Binary string to be converted
    - out: Output buffer to store the symbol representation

    Returns:
    The function has no return value.
*/
void lineToSymbol(char s[15],char out[8]){
int i = 0;
int j = 0;
for(;i<strlen(s)-1;i+=2,j++){

if(s[i] == '0' && s[i+1] == '0')out[j] = '*';
else if(s[i] == '0' && s[i+1] == '1')out[j] = '#';
else if(s[i] == '1' && s[i+1] == '0')out[j] = '%';
else if(s[i] == '1' && s[i+1] == '1')out[j] = '!';
else return;
}
out[j] = '\0';
} 

/*
    Function: printBinCodes

    Description:
    This function prints the binary codes to a file.

    Parameters:
    - machines: Array of binary machine codes
    - numMachines: Number of machine codes
    - name: Name of the output file
    - c: Value for c field in the output file
    - d: Value for d field in the output file

    Returns:
    The function has no return value.
*/

void printBinCodes(codeMachine* machines, int numMachines,StringP name,int c,int d) {

	FILE * filePointer = fopen(name, "w");
	int i;
	char out[8];
	
    if (filePointer == NULL) {
        printf("Error opening file.\n");
        return;
    }
    fprintf(filePointer,"\t %d %d\n", c, d);
   
    for (i = 100; i < numMachines; i++) {
    	lineToSymbol(machines[i],out);
        fprintf(filePointer," %d: %.14s\n", i, out);
    }
}
/*
    Function: main

    Description:
    This is the main function of the program. It processes input files and generates output files.

    Parameters:
    - argc: Number of command-line arguments
    - argv: Array of command-line arguments

    Returns:
    The function returns 0 upon successful execution.
*/
int main(int argc, char *argv[]) {
	
	
	if(argc < 2){ 
	printf("you didn't input file names\n");
	return 1;
	}
	
	
	int i = 1;
	for(;i<argc;i++){
	
	StringP s = NULL;
	StringP am = NULL;
	StringP ob = NULL;
	StringP ent = NULL;
	StringP ext = NULL;
	StringP name = NULL;
	
	
	addtext(&name,argv[i]);
	
	addtext(&am,name);
	addtext(&am,".as");
	
	FILE *file = fopen(am, "r");
    if (file == NULL) {
        perror("Error opening file\n");
        return 1;
    }

    processFile(file,am);
	
	if(fileToString(&s,&am) == 1) return 1;
	
	symbolTable *temp = (symbolTable*)malloc(sizeof(symbolTable));
	temp->next = NULL;
	codeMachine *binMachine = (codeMachine*)malloc(100);
	int c = 0;
	int d = 0;
	int len = firstPass(s,&temp,&binMachine,&c,&d);
	if(len == -1){
	return 1;	
	}
	
	addtext(&ob,name);
	addtext(&ob,".ob");
	
	printBinCodes(binMachine,len,ob,c,d);
	
	addtext(&ent,name);
	addtext(&ent,".ent");
	
	if(entryfile(ent,&temp)) return 1;
	
	
	addtext(&ext,name);
	addtext(&ext,".ext");
	
	if(externfile(ext,&temp)) return 1;
	
	}
    	

    return 0;
}

