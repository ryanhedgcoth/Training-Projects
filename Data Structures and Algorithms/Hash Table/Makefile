#(test of hash table functionality) 
TARGET = hash_table_test 

#    Project structure    #
SRC_DIR = src
INC_DIR = include
BUILD_DIR = build

MAIN_SOURCE_FILES = \
	main.c \
	hash_table.c \

HEADER_DEPENDENCIES = \
	../../logging/message_log.h \
	../../Utilities/utils.h

SOURCE_DEPENDENCIES = \
	../../logging/message_log.c

#    Get the relative names of imported source files    #
#	 Combine with all source files						#
SRC_FILES = \
	$(MAIN_SOURCE_FILES) \
	$(notdir $(SOURCE_DEPENDENCIES))

OBJ = $(addprefix $(BUILD_DIR)/, $(SRC_FILES:.c=.o))

#    Compiler, flags    #
CC = gcc
CFLAGS = -I$(INC_DIR) -lm -Wall -Wextra -Wpedantic -Waggregate-return -g




#    Sequence    #
all: start_text $(TARGET) end_text

#   Link all object files to produce executable $(TARGET)    #
$(TARGET): $(OBJ)
	@echo -n "\n Linking... "
	@$(CC) $(OBJ) -o $@
	@echo "Done.\n "

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c 
	@mkdir -p $(BUILD_DIR)
	@echo -n " Compiling $<... "
	@$(CC) $(CFLAGS) -c $< -o $@
	@echo "Done."


start_text:
	@echo "\n[*] Building '$(TARGET)'...\n"

end_text:
	@echo "[*] Build complete.\n"



#    Additional commands    #

lint:
	@echo -n "\n[*] Linting source code... "
	@clang-format -style=file -i $(INC_DIR)/* $(SRC_DIR)/*
	@echo "Done\n"

#Update dependencies by copying their files to the appropriate local direcories
update:
	@echo "\n[*] Updating dependencies...\n"
	@$(foreach file, $(HEADER_DEPENDENCIES), echo Fetching $(file)... ; cp $(file) $(INC_DIR);)
	@$(foreach file, $(SOURCE_DEPENDENCIES), echo Fetching $(file)... ;cp $(file) $(SRC_DIR);)
	@echo
clean:
	@rm -rf $(BUILD_DIR) $(TARGET)

# setup:
# 	@echo -n Adding build directories...
# 	@mkdir bin build include src
# 	@mv *.c src
# 	@mv *.h include
# 	@echo Done.

.PHONY: clean run update start_text end_text #setup

