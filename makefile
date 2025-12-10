all: derle bagla calistir

derle:
	g++ -I ./include/ -o ./lib/Dugum.o -c ./src/Dugum.cpp
	g++ -I ./include/ -o ./lib/Agac.o -c ./src/Agac.cpp
	g++ -I ./include/ -o ./lib/Kuyruk.o -c ./src/Kuyruk.cpp
	g++ -I ./include/ -o ./lib/Yonetici.o -c ./src/Yonetici.cpp
	g++ -I ./include/ -o ./lib/main.o -c ./src/main.cpp

bagla:
	g++ -I ./include/ -o ./bin/main ./lib/Dugum.o ./lib/Agac.o ./lib/Kuyruk.o ./lib/Yonetici.o ./lib/main.o

calistir:
	./bin/main