# Compilador e Flags
CC       := gcc
INC_DIR  := include
INCLUDES := -I $(INC_DIR)

CFLAGS_RELEASE := -Wall -Wextra -O2
CFLAGS_DEBUG   := -Wall -Wextra -g -O0
CFLAGS_FULL    := -Wall -Wextra -pedantic -g3 -ggdb3 -O0
CFLAGS         := $(CFLAGS_RELEASE)

# Detecta SO e se o Make está rodando via CMD do Windows ou shell POSIX (UCRT64/Linux)
ifeq ($(OS),Windows_NT)
    EXT := .exe
    USING_CMD := $(findstring ",$(shell echo "ok"))
else
    EXT :=
    USING_CMD :=rrrrrrr
endif

# Diretórios (sem "./" para funcionar também no CMD)
APP_SRC   := app/app.c
SRC_DIR   := src
OBJ_DIR   := obj
BIN_DIR   := bin
DEBUG_DIR := debug

# Fontes, Headers e Objetos
SRCS    := $(wildcard $(SRC_DIR)/*.c)
HEADERS := $(wildcard $(INC_DIR)/*.h)
OBJS    := $(patsubst $(SRC_DIR)/%.c, $(OBJ_DIR)/%.o, $(SRCS))

TARGET            := $(BIN_DIR)/app$(EXT)
TARGET_DEBUG      := $(DEBUG_DIR)/app_debug$(EXT)
TARGET_DEBUG_FULL := $(DEBUG_DIR)/app_debug_full$(EXT)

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
ifdef USING_CMD
	@if not exist "$(DEBUG_DIR)" mkdir "$(DEBUG_DIR)"
else
	@mkdir -p $(DEBUG_DIR)
endif
	$(CC) $(CFLAGS_DEBUG) $(APP_SRC) $(SRCS) $(INCLUDES) -o $(TARGET_DEBUG)

# Build Debug Completo
debug_full: $(APP_SRC) $(SRCS) $(HEADERS)
ifdef USING_CMD
	@if not exist "$(DEBUG_DIR)" mkdir "$(DEBUG_DIR)"
else
	@mkdir -p $(DEBUG_DIR)
endif
	$(CC) $(CFLAGS_FULL) $(APP_SRC) $(SRCS) $(INCLUDES) -o $(TARGET_DEBUG_FULL)

# Executa o programa (compila antes se necessário)
run: all
ifdef USING_CMD
	$(BIN_DIR)\app$(EXT)
else
	./$(TARGET)
endif

# Criação automática das pastas
setup: $(OBJ_DIR) $(BIN_DIR)
ifdef USING_CMD
	@if not exist "$(DEBUG_DIR)" mkdir "$(DEBUG_DIR)"
else
	@mkdir -p $(DEBUG_DIR)
endif

$(OBJ_DIR) $(BIN_DIR):
ifdef USING_CMD
	@if not exist "$@" mkdir "$@"
else
	@mkdir -p $@
endif

# Limpeza de binários e objetos
clean:
ifdef USING_CMD
	@if exist "$(OBJ_DIR)\*.o" del /Q /F "$(OBJ_DIR)\*.o"
	@if exist "$(BIN_DIR)\*.exe" del /Q /F "$(BIN_DIR)\*.exe"
	@if exist "$(DEBUG_DIR)\*.exe" del /Q /F "$(DEBUG_DIR)\*.exe"
else
	@rm -f $(OBJ_DIR)/*.o $(BIN_DIR)/app $(BIN_DIR)/app.exe $(DEBUG_DIR)/app_debug $(DEBUG_DIR)/app_debug.exe $(DEBUG_DIR)/app_debug_full $(DEBUG_DIR)/app_debug_full.exe
endif