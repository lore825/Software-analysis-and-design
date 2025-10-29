Driver: DriverContoCorrente.o ContoCorrente.o
	g++ -o Driver DriverContoCorrente.o ContoCorrente.o

DriverContoCorrente.o: DriverContoCorrente.cpp ContoCorrente.hpp
	g++ -Wall -c DriverContoCorrente.cpp

ContoCorrente.o: ContoCorrente.cpp ContoCorrente.hpp
	g++ -Wall -c ContoCorrente.cpp

clean: 
	rm -f Driver DriverContoCorrente.o ContoCorrente.o