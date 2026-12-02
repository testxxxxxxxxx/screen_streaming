obj_src = ./src/main.c
obj_include = ./include/main.h

build:
	rm -r ./bin
	mkdir ./bin
	gcc $(obj_include) $(obj_src) -Wall -o ./bin/screen_streaming

clean:
	rm -r ./bin

run:
	./bin/screen_streaming 8007
