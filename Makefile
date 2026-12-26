bank: main.cpp Bank.cpp Bank.h EventQueue.h Queue.h
	g++ -std=c++17 -Wall -Wextra -o bank main.cpp Bank.cpp

clean:
	rm -f bank
