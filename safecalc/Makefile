#TODO: add test scripts

.PHONY: all clean display_start_text compiling_text display_end_text up_to_date_text

#  Binary Name
TARGET = safecalc

#  Compiler and flags
CC = gcc
# Added -MMD -MP flags for automatic dependency generation
CFLAGS = -I $(INC_DIR) 
#CFLAGS += -lm -Wall -Wextra -Wpedantic -Waggregate-return -g -MMD -MP

#  Project structure
BIN_DIR = bin
BUILD_DIR = build
INC_DIR = include
SRC_DIR = src

###############################################################################
###    Phony Targets   ###

all:
	@$(MAKE) -s --question $(BIN_DIR)/$(TARGET) && $(MAKE) -s up_to_date_text || $(MAKE) -s build_sequence

build_sequence: display_start_text compiling_text $(BIN_DIR)/$(TARGET) display_end_text


compiling_text:
#	@echo " ┌─"
	@echo "│ Compiling source files...\n│"\
		"\033[0;33m$(CC) $(CFLAGS)\033[0m\n│\n│"

#  pretty 
display_start_text:
	@echo "\n[\033[0;34m●\033[0m] ── Building \033[1m$(TARGET)\033[0m...\n"

#  pretty
display_end_text:
	@echo "[\033[0;34m●\033[0m] ── Built \033[1m$(TARGET)\033[0m.\n"

# Custom message when nothing has changed
up_to_date_text:
	@echo "\n[\033[0;32m●\033[0m] ── \033[1m$(TARGET)\033[0m is already up to date. No changes made.\n"

###############################################################################
###    User Targets    ###

#  Restore ship-able state; remove non-source files (binaries, .o, etc)
clean:
	@echo "\n Removing build artifacts... "
	@rm -rf $(TARGET) $(BIN_DIR) $(BUILD_DIR)
	@echo " Done.\n"

###    Build script helper variables    ###

#  Get all source files, discard relative path prefix (keep only file name)
SRC_FILES := $(notdir $(wildcard $(SRC_DIR)/*.c))

#  Create target object file counterparts
OBJ = $(addprefix $(BUILD_DIR)/, $(SRC_FILES:.c=.o))

# Create target dependency file counterparts (.d files)
DEPS = $(OBJ:.o=.d)

###############################################################################

###    Build script    ###

#  Link object files into binary: 'TARGET'
$(BIN_DIR)/$(TARGET): $(OBJ) 
	@mkdir -p $(BIN_DIR)
	@echo "│"
	@echo "│"
	@echo "│[\033[1;32mSUCCESS\033[0m]\n\n"
	#@echo " ┌─"
	@echo "│ Linking object files..."
	@echo "│\033[0;33m $(CC) ... -o $(TARGET)\033[0m\n│\n│"

	@for obj in $(OBJ); do \
			echo "│┄ $$obj"; \
	done
	@$(CC) $(OBJ) -o $@
	@echo "│"
	@echo "│"
	@echo "│[\033[1;32mSUCCESS\033[0m]\n\n"

#  Compile source files into object files  
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c 
	@mkdir -p $(BUILD_DIR)
	@echo "│┄ $<"
	@$(CC) $(CFLAGS) -c $< -o $@

# Include the generated dependency files if they exist.
# The '-' prefix suppresses errors if the files don't exist yet (e.g., on first build).
-include $(DEPS)

###############################################################################
