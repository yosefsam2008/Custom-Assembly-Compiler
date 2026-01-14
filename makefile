
runfile: skeletAlgOfAssem.o main.o addressMethods.o entryAndextfile.o mcr.o
	gcc -g -std=c90 -Wall -ansi mcr.o skeletAlgOfAssem.o addressMethods.o entryAndextfile.o main.o -o runfile

main.o: main.c myheader.h
	gcc -g -std=c90 -Wall -ansi -c main.c -o main.o

skeletAlgOfAssem.o: skeletAlgOfAssem.c myheader.h
	gcc -g -std=c90 -Wall -ansi -c skeletAlgOfAssem.c -o skeletAlgOfAssem.o
	
addressMethods.o: addressMethods.c myheader.h
	gcc -g -std=c90 -Wall -ansi -c addressMethods.c -o addressMethods.o
	
entryAndextfile.o: entryAndextfile.c myheader.h
	gcc -g -std=c90 -Wall -ansi -c entryAndextfile.c -o entryAndextfile.o
		
mcr.o: mcr.c myheader.h
	gcc -g -std=c90 -Wall -ansi -c mcr.c -o mcr.o

	

