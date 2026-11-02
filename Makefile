# Compilador e Flags
CC       := gcc
INCLUDES := -I ./include

CFLAGS_RELEASE := -Wall -Wextra -O2
CFLAGS_DEBUG   := -Wall -Wextra -g -O0
CFLAGS_FULL    := -Wall -Wextra -Wpedantic -g3 -ggdb3 -O0

# Diretórios
APP_SRC   := ./app/app.c
SRC_DIR   := ./src
OBJ_DIR   := ./obj
BIN_DIR   := ./bin
DEBUG_DIR := ./debug

# Fontes e Objetos do TAD
SRCS := $(wildcard $(SRC_DIR)/*.c)
OBJS := $(patsubst $(SRC_DIR)/%.c, $(OBJ_DIR)/%.o, $(SRCS))

.PHONY: all debug debug_full clean setup

# Build Padrão (Release)
all: CFLAGS := $(CFLAGS_RELEASE)
all: setup $(BIN_DIR)/app.exe

# Build Debug Padrão
debug: CFLAGS := $(CFLAGS_DEBUG)
debug: clean setup $(OBJS)
	$(CC) $(CFLAGS) $(APP_SRC) $(OBJS) $(INCLUDES) -o $(DEBUG_DIR)/app_debug.exe

# Build Debug Completo
debug_full: CFLAGS := $(CFLAGS_FULL)
debug_full: clean setup $(OBJS)
	$(CC) $(CFLAGS) $(APP_SRC) $(OBJS) $(INCLUDES) -o $(DEBUG_DIR)/app_debug_full.exe

# Compilação dos arquivos objeto .o em ./obj
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	$(CC) $(CFLAGS) -c $< $(INCLUDES) -o $@

# Linkagem do executável final
$(BIN_DIR)/app.exe: $(OBJS)
	$(CC) $(CFLAGS) $(APP_SRC) $(OBJS) $(INCLUDES) -o $@

run:
	$(BIN_DIR)/app.exe
# Cria as pastas necessárias (compatível com UCRT64 / Bash)
setup:
	@mkdir -p $(OBJ_DIR) $(BIN_DIR) $(DEBUG_DIR)

# Limpeza de binários e objetos
clean:
	@rm -rf $(OBJ_DIR)/*.o $(BIN_DIR)/*.exe $(DEBUG_DIR)/*.exe