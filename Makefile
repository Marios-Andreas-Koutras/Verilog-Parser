build:
	g++ -Wall -g VerilogParser.cpp GateTypes.cpp utility.cpp -o v

run:
	./v

clean:
	rm v
	clear