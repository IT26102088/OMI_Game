CC = gcc

CFLAGS = -Wall -Wextra -std=c11

SOURCES = main.c cards.c players.c game.c scoring.c logging.c

TARGET = omi

all:
	$(CC) $(CFLAGS) $(SOURCES) -o $(TARGET)

clean:
	rm -f $(TARGET)

