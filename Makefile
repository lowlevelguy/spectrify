CC=gcc
SRCDIR=src
CFLAGS=-I$(SRCDIR) -g -DDEBUG_MODEc -Wall -Werror -Wpedantic -fsanitize=address -static-libasan
LDFLAGS=-lfftw3 -lm

ODIR=obj
_OBJ=main.o wav.o render.o audio.o
OBJ=$(patsubst %,$(ODIR)/%,$(_OBJ))

_DEPS=wav.h render.h audio.h
DEPS=$(patsubst %,$(SRCDIR)/%,$(_DEPS))

$(ODIR)/%.o: $(SRCDIR)/%.c $(DEPS)
	$(CC) -c -o $@ $< $(CFLAGS)

spectrify: $(OBJ)
	$(CC) -o $@ $^ $(CFLAGS) $(LDFLAGS)

.PHONY: clean

clean:
	rm -f $(ODIR)/*.o $(ODIR)/*/*.o *~ core
