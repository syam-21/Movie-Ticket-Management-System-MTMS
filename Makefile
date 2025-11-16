CC = gcc
CFLAGS = -Wall -g

# Object files
OBJS = main.o admin.o staff.o user.o auth.o file_utils.o utils.o

# Executable name
EXEC = mtms_new

# Default target
all: $(EXEC)

$(EXEC): $(OBJS)
	$(CC) $(CFLAGS) -o $(EXEC) $(OBJS)

main.o: main.c admin.h staff.h user.h auth.h
	$(CC) $(CFLAGS) -c main.c

admin.o: admin.c admin.h file_utils.h structures.h
	$(CC) $(CFLAGS) -c admin.c

staff.o: staff.c staff.h file_utils.h structures.h
	$(CC) $(CFLAGS) -c staff.c

user.o: user.c user.h file_utils.h structures.h
	$(CC) $(CFLAGS) -c user.c

auth.o: auth.c auth.h file_utils.h utils.h structures.h
	$(CC) $(CFLAGS) -c auth.c

file_utils.o: file_utils.c file_utils.h structures.h
	$(CC) $(CFLAGS) -c file_utils.c

utils.o: utils.c utils.h
	$(CC) $(CFLAGS) -c utils.c

clean:
	del $(EXEC) $(OBJS) *.dat *.txt
