CC = x86_64-w64-mingw32-gcc
CFLAGS = -O0 -Wall -Wextra

all: l4-export.exe l4-import.exe

%.exe: %.c
	$(CC) $(CFLAGS) -o $@ $<

clean:
	rm -f *.exe

.PHONY: all clean
