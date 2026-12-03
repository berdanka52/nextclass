all: ncl

todo: main.c class.c class.h
	gcc main.c -o ncl -Wextra -O2 -flto

install: ncl
	cp ./ncl /usr/local/bin/
clean:
	rm -f ncl
