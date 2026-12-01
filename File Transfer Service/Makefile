#TODO: add test scripts

#  Binary Name
TARGET = capstone

#  Compiler and flags
CC = gcc
CFLAGS = -I$(INC_DIR)
#CFLAGS += -I$(INC_DIR) -lm -Wall -Wextra -Wpedantic -Waggregate-return -g

#  Project structure
BIN_DIR = bin
BUILD_DIR = build
INC_DIR = include
SRC_DIR = src/server

###############################################################################

###    Commands    ###

#  Default sequence
all: display_start_text compiling_text $(BIN_DIR)/$(TARGET) display_end_text

#  Restore ship-able state; remove non-source files (binaries, .o, etc)
clean:
	@echo "\n[*] Removing binaries and build artifacts... "
	@rm -rf $(TARGET) $(BIN_DIR) $(BUILD_DIR)
	@echo "\n Done.\n"

compiling_text:
	@echo " * Compiling source files:"

#  Non-user; helper, pretty
display_start_text:
	@echo "\n[*] -- Building '$(TARGET)'...\n"

#  Non-user; helper, pretty
display_end_text:
	@echo "[*] -- Build complete.\n"

###############################################################################

###    Build script helper variables    ###

#  Get all source files
#SRC_FILES_REL_PATH := $(wildcard src/*.c)

#  Distill to just file names
#SRC_FILES := $(notdir $(SRC_FILES_REL_PATH))

#  Get all source files, discard relative path prefix (keep only file name)
SRC_FILES := $(notdir $(wildcard $(SRC_DIR)/*.c))

#  Create target object file counterparts
OBJ = $(addprefix $(BUILD_DIR)/, $(SRC_FILES:.c=.o))

###############################################################################

###    Build script    ###

#  Link object files into binary: 'TARGET'
#  'TARGET' requires object files:
$(BIN_DIR)/$(TARGET): $(OBJ) 
	@echo -n "\n * Linking object files... "
	@mkdir -p $(BIN_DIR)
	@$(CC) $(OBJ) -o $@
	@echo "Done.\n"

#  Compile source files into object files  
#  Object files require .c files:
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c 
	@mkdir -p $(BUILD_DIR)
	@echo "      $<"
	@$(CC) $(CFLAGS) -c $< -o $@

###############################################################################

.PHONY: clean run start_text end_text
