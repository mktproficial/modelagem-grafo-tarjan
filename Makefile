CC     := gcc
CFLAGS := -Wall -Wextra -Wpedantic -Wstrict-prototypes -Wshadow -Wconversion -std=c11 -O2
SRCS   := main.c grafo.c tarjan.c
OBJS   := $(SRCS:.c=.o)

ifeq ($(OS),Windows_NT)
    TARGET := detector_fraudes.exe
else
    TARGET := detector_fraudes
endif

.PHONY: all run clean

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

main.o: main.c grafo.h tarjan.h
grafo.o: grafo.c grafo.h
tarjan.o: tarjan.c tarjan.h grafo.h

run: $(TARGET)
ifeq ($(OS),Windows_NT)
	.\$(TARGET)
else
	./$(TARGET)
endif

clean:
ifeq ($(OS),Windows_NT)
	cmd /C "del /Q /F $(TARGET) $(OBJS) 2>NUL || exit 0"
else
	rm -f $(TARGET) $(OBJS)
endif
