# Name of the resulting binary
TGT = stack_test 

CC=gcc
CFLAGS=-I.
DEPS = stack.h 
OBJ = stack.o stack_test.o 

# For each .o file needed, compile each corresponding C file into object files
%.o: %.c $(DEPS)
	$(CC) -c -o $@ $< $(CFLAGS)

# To produce the $(TGT) binary, link oibject files
$(TGT): $(OBJ)
	$(CC) -o $@ $^ $(CFLAGS)
	rm $(OBJ)

# Compile and run (ensure that the target is compiled and exists first)
run: $(TGT)
	./$(TGT)

# Remove binary
clean:
	rm $(TGT)