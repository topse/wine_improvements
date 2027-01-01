CC = x86_64-w64-mingw32-gcc
CFLAGS = -O0 -Wall -Wextra

all: l5-iterator.exe

%.exe: %.c
	$(CC) $(CFLAGS) -s -o $@ $<

clean:
	rm -f *.exe

.PHONY: all clean
