CC = gcc
CFLAGS = -Wall -std=c99

# unde gaseste codul
SRCS = src/main.c src/game_logic.c

# cum se va numi executabilul
TARGET = xsi0

all: $(TARGET)

$(TARGET): $(SRCS)
	$(CC) $(CFLAGS) $(SRCS) -o $(TARGET)

clean:
	rm -f $(TARGET)
