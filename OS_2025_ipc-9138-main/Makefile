OUTPUT=zadanie
CC=g++
EXECUTABLE=proc_d proc_p1 proc_p2 proc_serv2 proc_t zadanie

all: $(EXECUTABLE)

proc_p1: proc_p1.cpp
	$(CC) $^ -o $@
proc_p2: proc_p2.cpp
	$(CC) $^ -o $@
proc_d: proc_d.cpp
	$(CC) $^ -o $@
proc_t: proc_t.cpp
	$(CC) $^ -o $@
proc_serv2: proc_serv2.cpp
	$(CC) $^ -o $@
zadanie: zadanie.cpp
	$(CC) $^ -o $@

clean:
	rm -rf $(EXECUTABLE)
