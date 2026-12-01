TARGET = pq_test 
SRC_FILES = priority_queue.c pq_test.c 

############################

CC = gcc
SRC_DIR = src
INC_DIR = include
BUILD_DIR = build
BIN_DIR = bin

OBJ = $(addprefix $(BUILD_DIR)/, $(SRC_FILES:.c=.o))
CFLAGS = -I$(INC_DIR)

$(BIN_DIR)/$(TARGET): $(OBJ)
	@echo -n Building $(TARGET)...\ 
	@mkdir -p $(BIN_DIR)
	@$(CC) $(OBJ) -o $@
	@echo Done.

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(BUILD_DIR)
	@$(CC) $(CFLAGS) -c $< -o $@

clean:
	@rm -rf $(BUILD_DIR) $(BIN_DIR)

setup:
	@echo -n Adding build directories...
	@mkdir bin build include src
	@mv *.c src
	@mv *.h include
	@echo Done.

