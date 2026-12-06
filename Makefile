# Compilador e Flags
CC       := gcc
INC_DIR  := include
INCLUDES := -I$(INC_DIR)

CFLAGS_RELEASE := -Wall -Wextra -O2
CFLAGS_DEBUG   := -Wall -Wextra -g -O0
CFLAGS_FULL    := -Wall -Wextra -pedantic -g3 -ggdb3 -O0
CFLAGS         := $(CFLAGS_RELEASE)

# Diretórios
APP_SRC   := app/app.c
SRC_DIR   := src
OBJ_DIR   := obj
BIN_DIR   := bin
DEBUG_DIR := debug

# Fontes, Headers e Objetos
SRCS    := $(wildcard $(SRC_DIR)/*.c)
HEADERS := $(wildcard $(INC_DIR)/*.h)
OBJS    := $(patsubst $(SRC_DIR)/%.c, $(OBJ_DIR)/%.o, $(SRCS))

# Detecta Windows vs Linux (e CMD vs UCRT64/Bash)
ifeq ($(OS),Windows_NT)
    EXT    := .exe
    IS_CMD := $(strip $(findstring ",$(shell echo "ok")))
else
    EXT    :=
    IS_CMD :=
endif

TARGET            := $(BIN_DIR)/app$(EXT)
TARGET_DEBUG      := $(DEBUG_DIR)/app_debug$(EXT)
TARGET_DEBUG_FULL := $(DEBUG_DIR)/app_debug_full$(EXT)

ifeq ($(IS_CMD),")
    MKDIR   = if not exist "$(1)" mkdir "$(1)"
    RUN_CMD = $(BIN_DIR)\app$(EXT)
else
    MKDIR   = mkdir -p $(1)
    RUN_CMD = ./$(TARGET)
endif

.PHONY: all debug debug_full run clean setup

# Build Padrão (Release)
all: $(TARGET)

# Linkagem do executável final (Release)
$(TARGET): $(OBJS) $(APP_SRC) $(HEADERS) | $(BIN_DIR)
	$(CC) $(CFLAGS) $(APP_SRC) $(OBJS) $(INCLUDES) -o $@

# Compilação dos arquivos objeto .o em obj/
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c $(HEADERS) | $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< $(INCLUDES) -o $@

# Build Debug Padrão
debug: $(APP_SRC) $(SRCS) $(HEADERS)
	@$(call MKDIR,$(DEBUG_DIR))
	$(CC) $(CFLAGS_DEBUG) $(APP_SRC) $(SRCS) $(INCLUDES) -o $(TARGET_DEBUG)

# Build Debug Completo
debug_full: $(APP_SRC) $(SRCS) $(HEADERS)
	@$(call MKDIR,$(DEBUG_DIR))
	$(CC) $(CFLAGS_FULL) $(APP_SRC) $(SRCS) $(INCLUDES) -o $(TARGET_DEBUG_FULL)

# Executa o programa (compila antes se necessário)
run: all
	$(RUN_CMD)

# Criação automática das pastas
setup: $(OBJ_DIR) $(BIN_DIR)
	@$(call MKDIR,$(DEBUG_DIR))

$(OBJ_DIR) $(BIN_DIR):
	@$(call MKDIR,$@)

# Limpeza de binários e objetos
clean:
ifeq ($(IS_CMD),")
	@if exist "$(OBJ_DIR)\*.o" del /Q /F "$(OBJ_DIR)\*.o"
	@if exist "$(BIN_DIR)\*.exe" del /Q /F "$(BIN_DIR)\*.exe"
	@if exist "$(DEBUG_DIR)\*.exe" del /Q /F "$(DEBUG_DIR)\*.exe"
else
	@rm -f $(OBJ_DIR)/*.o $(BIN_DIR)/app $(BIN_DIR)/app.exe $(DEBUG_DIR)/app_debug $(DEBUG_DIR)/app_debug.exe $(DEBUG_DIR)/app_debug_full $(DEBUG_DIR)/app_debug_full.exe
endif