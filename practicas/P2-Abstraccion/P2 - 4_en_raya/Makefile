# Makefile del proyecto (C++)
CXX      := g++
CXXFLAGS := -std=c++11 -Wall -Wextra -g -Iinclude
SRC_DIR  := src
OBJ_DIR  := obj
BIN_DIR  := bin

# Código de los TDAs (todo menos main.cpp y tests.cpp)
TDA_OBJS := $(OBJ_DIR)/Ficha.o $(OBJ_DIR)/Tablero.o $(OBJ_DIR)/Jugador.o $(OBJ_DIR)/Juego.o

.PHONY: all run test doc clean

all: $(BIN_DIR)/conecta4 $(BIN_DIR)/tests

$(BIN_DIR)/conecta4: $(OBJ_DIR)/main.o $(TDA_OBJS) | $(BIN_DIR)
	$(CXX) $^ -o $@

$(BIN_DIR)/tests: $(OBJ_DIR)/tests.o $(TDA_OBJS) | $(BIN_DIR)
	$(CXX) $^ -o $@

# Regla general: src/X.cpp -> obj/X.o (recompila si cambia algún .h)
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp $(wildcard include/*.h) | $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(OBJ_DIR) $(BIN_DIR):
	mkdir -p $@

run: $(BIN_DIR)/conecta4
	./$(BIN_DIR)/conecta4

test: $(BIN_DIR)/tests
	./$(BIN_DIR)/tests || true

doc:
	doxygen Doxyfile

clean:
	rm -rf $(OBJ_DIR) $(BIN_DIR) doc
