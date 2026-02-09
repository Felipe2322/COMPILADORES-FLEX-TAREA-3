CC=gcc
CFLAGS=`pkg-config --cflags gtk+-3.0` -Isrc -O2
LDFLAGS=`pkg-config --libs gtk+-3.0`

SRC=src/gui.c src/token_store.c src/lexer_driver.c src/lex.yy.c
OUT=lexer_gui.exe

all: flexbuild build

flexbuild:
	flex -o src/lex.yy.c src/lexer.l

build:
	$(CC) $(CFLAGS) -o $(OUT) $(SRC) $(LDFLAGS)

clean:
	rm -f src/lex.yy.c $(OUT)
