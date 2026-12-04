CC      = gcc
CFLAGS  = -Wall -Wextra -g
TARGET  = pharmacy
OBJS    = main.o pharmacy.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $(TARGET)

main.o: main.c pharmacy.h
	$(CC) $(CFLAGS) -c main.c -o main.o

pharmacy.o: pharmacy.c pharmacy.h
	$(CC) $(CFLAGS) -c pharmacy.c -o pharmacy.o

clean:
	rm -f $(OBJS) $(TARGET) *.dat

run: $(TARGET)
	./$(TARGET)