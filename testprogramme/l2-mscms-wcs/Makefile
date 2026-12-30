CC = x86_64-w64-mingw32-gcc
CFLAGS = -O0 -Wall -Wextra

all: l2-wcs.exe

%.exe: %.c
	$(CC) $(CFLAGS) -s -o $@ $< -lmscms -ladvapi32 -luser32

clean:
	rm -f *.exe

.PHONY: all clean
