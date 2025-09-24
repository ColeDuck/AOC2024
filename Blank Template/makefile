NAME = a16
COMP = gcc
FLAGS = -std=c99 -Wall


all: obj\aocHelper.o obj\$(NAME).o
	$(COMP) $(FLAGS) obj\aocHelper.o obj\$(NAME).o -o bin\a16.exe

obj\aocHelper.o: lib\aocHelper.c lib\aocHelper.h
	$(COMP) $(FLAGS) -c lib\aocHelper.c -o obj\aocHelper.o

obj\$(NAME).o: src\$(NAME).c lib\aocHelper.h
	$(COMP) $(FLAGS) -c src\$(NAME).c -o obj\$(NAME).o

clean:
	del /f /q obj\aocHelper.o obj\$(NAME).o bin\$(NAME).exe