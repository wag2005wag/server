client: util.cpp client.cpp
	g++ util.cpp client.cpp -o client -Wall
server: server.cpp util.cpp
	g++ server.cpp util.cpp -o server -Wall
clean:
	rm -f client server