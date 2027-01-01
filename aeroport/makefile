prog: aeroport.o main.o
	gcc aeroport.o main.o -o prog
main.o: main.c aeroport.h
	gcc -c main.c
aeroport.o: aeroport.c aeroport.h
	gcc -c aeroport.c
clean:
	rm -f aeroport.o main.o prog aeroports.txt nouv.txt
