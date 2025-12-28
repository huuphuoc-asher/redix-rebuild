CC      := cc
CFLAGS  := -std=c11 -Wall -Wextra -Iinclude
LDFLAGS :=

SRCS := $(wildcard src/*.c)
OBJS := $(SRCS:.c=.o)
BIN  := cproj

all: $(BIN)

$(BIN): $(OBJS)
	$(CC) $(OBJS) -o $@ $(LDFLAGS)

src/%.o: src/%.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(BIN) src/*.o

.PHONY: all clean

