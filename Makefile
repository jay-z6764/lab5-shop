CC = gcc
CFLAGS = -Wall -Wextra

TARGET = shop

all: $(TARGET)

$(TARGET): main.o shop.o
	$(CC) $(CFLAGS) -o $(TARGET) main.o shop.o

main.o: main.c shop.h
	$(CC) $(CFLAGS) -c main.c

shop.o: shop.c shop.h
	$(CC) $(CFLAGS) -c shop.c

clean:
	rm -f *.o $(TARGET)