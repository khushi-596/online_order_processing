all:
	g++ main.cpp graph.cpp hashMap.cpp maxHeap.cpp orderManagement.cpp -o program

run:
	./program

clean:
	rm -f program
