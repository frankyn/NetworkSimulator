CC=g++
CFLAGS=-c -Wall 
EFLAGS=
LDFLAGS= 
SOURCES= main.cpp Graph.cpp GraphIO.cpp GraphRouter.cpp Router.cpp Packet.cpp PacketQueue.cpp
OBJECTS= $(SOURCES:.cpp=.o)
EXECUTABLE= ../build/NetworkSimulator

all: $(SOURCES) $(EXECUTABLE)

clean: 
	rm -f *.o
	rm -f ../build/*

$(EXECUTABLE): $(OBJECTS)
	mkdir -p ../build
	$(CC) $(LDFLAGS) $(OBJECTS) -o $@ $(EFLAGS)

.cpp.o:
	$(CC) $(CFLAGS) $< -o $@

