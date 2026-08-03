CC = gcc
CFLAGS = -I../../src/ -Wall -Wextra
TARGET = test1.exe
SOURCES = test1.c ../../src/linked_list.c

all: $(TARGET)

$(TARGET): $(SOURCES)
	$(CC) $(CFLAGS) $(SOURCES) -o $(TARGET)

clean:
	rm -f $(TARGET)
