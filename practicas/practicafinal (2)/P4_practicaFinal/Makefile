CXXFLAGS ?= -std=c++11 -Wall -Wextra -pedantic

OBJ_DIR := build
PROGRAMAS := main menuInteractivo
OBJETOS_COMUNES := $(OBJ_DIR)/Asignatura.o \
                   $(OBJ_DIR)/CursoAcademico.o \
                   $(OBJ_DIR)/Estudiante.o \
                   $(OBJ_DIR)/SistemaMatriculas.o
OBJ_MAIN := $(OBJ_DIR)/main.o
OBJETOS_MENU := $(OBJ_DIR)/menu/arranque.o $(OBJ_DIR)/MenuInteractivo.o
OBJETOS := $(OBJETOS_COMUNES) $(OBJ_MAIN) $(OBJETOS_MENU)
DEPENDENCIAS := $(OBJETOS:.o=.d)

.PHONY: all clean
.DELETE_ON_ERROR:

all: $(PROGRAMAS)

main: $(OBJ_MAIN) $(OBJETOS_COMUNES)
menuInteractivo: $(OBJETOS_MENU) $(OBJETOS_COMUNES)

$(PROGRAMAS):
	$(CXX) $(LDFLAGS) -o $@ $^ $(LDLIBS)

$(OBJ_DIR)/%.o: src/%.cpp Makefile
	@mkdir -p $(@D)
	$(CXX) $(CPPFLAGS) -Iinclude $(CXXFLAGS) -MMD -MP -c $< -o $@

clean:
	$(RM) $(PROGRAMAS) $(OBJETOS) $(DEPENDENCIAS)
	@rmdir $(OBJ_DIR)/menu $(OBJ_DIR) 2>/dev/null || true

-include $(DEPENDENCIAS)
