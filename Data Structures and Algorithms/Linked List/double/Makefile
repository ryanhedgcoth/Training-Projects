#    PROJECT    #
TARGET = doubly_linked_list_test

#    Project structure    #
SRC_DIR = src		# source files
INC_DIR = include	# header files
BUILD_DIR = build	# .o files

MAIN_SOURCE_FILES = \
	main.c \
	doubly_linked_list.c	
	#other non-imported source file here

# Use `make update` to add dependencies to local directories.
#
# Only one copy of a ldependency must be maintained, wherever it properly lives.
# When used, `make update` will copy it here. 
#
HEADER_DEPENDENCIES = \
	../../../Utilities/utils.h

SOURCE_DEPENDENCIES = \

#    Only after using `make update` for at least the first time:
#    Get the relative names of imported source files.
#    Combine them with local source files and store in SRC_DIR.
SRC_FILES = \
	$(MAIN_SOURCE_FILES) \
	$(notdir $(SOURCE_DEPENDENCIES))

OBJ = $(addprefix $(BUILD_DIR)/, $(SRC_FILES:.c=.o))

#    Compilation options    #
CC = clang 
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

# Update dependencies by copying their files to the appropriate local direcories
# Use this before trying to compile the first time
update:
	@echo "\n[*] Updating dependencies...\n"
	@$(foreach file, $(HEADER_DEPENDENCIES), echo Fetching $(file)... ; cp $(file) $(INC_DIR);)
	@$(foreach file, $(SOURCE_DEPENDENCIES), echo Fetching $(file)... ;cp $(file) $(SRC_DIR);)
	@echo

# Remove binaries and build files, as well as their directories.
# Resets the main directory into a shippable state
clean:
	@rm -rf $(BUILD_DIR) $(TARGET)

# If a primative project is already presesnt, build out the rest of the project structure
# setup:
# 	@echo -n Adding build directories...
# 	@mkdir bin build include src
# 	@mv *.c src
# 	@mv *.h include
# 	@echo Done.

.PHONY: clean run update start_text end_text #setup

