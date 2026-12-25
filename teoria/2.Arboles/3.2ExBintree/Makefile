.DEFAULT_GOAL := ayuda
.SUFFIXES:

CXXFLAGS ?= -std=c++11
BUILD_DIR ?= build

ejercicios := $(basename $(sort $(wildcard [0-9][0-9]_*.cpp)))
objetos := $(addprefix $(BUILD_DIR)/,$(addsuffix .o,$(ejercicios)))
numero = $(patsubst 0%,%,$(firstword $(subst _, ,$(1))))

.PHONY: ayuda all
ayuda:
	@printf '%s\n' 'make N       Compila el ejercicio N (del 1 al 15).' \
	              "make '*'     Compila todos los ejercicios (también make all)." \
	              'make run-N   Enlaza y ejecuta la prueba una vez resuelto el ejercicio.' \
	              '' 'Ejercicios:' $(ejercicios)

all: $(objetos)

$(BUILD_DIR):
	mkdir -p "$@"

$(BUILD_DIR)/%.o: %.cpp | $(BUILD_DIR)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -MMD -MP -c "$<" -o "$@"

$(BUILD_DIR)/%: $(BUILD_DIR)/%.o
	$(CXX) $(LDFLAGS) "$<" $(LDLIBS) -o "$@"

define reglas_ejercicio
.PHONY: $(1) run-$(1)
$(1): $(BUILD_DIR)/$(2).o
run-$(1): $(BUILD_DIR)/$(2)
	"$$(abspath $$<)"
endef

$(foreach ejercicio,$(ejercicios),$(eval $(call reglas_ejercicio,$(call numero,$(ejercicio)),$(ejercicio))))

# Un objetivo escrito como * en una regla normal se expandiría a los archivos.
# Con -B, la regla también puede recibir archivos existentes, como el Makefile.
.DEFAULT:
	@if [ "$@" = '*' ]; then \
	    $(MAKE) --no-print-directory all; \
	elif [ ! -e "$@" ]; then \
	    printf 'Objetivo desconocido: %s. Ejecuta make para ver las opciones.\n' "$@" >&2; \
	    exit 2; \
	fi

-include $(wildcard $(objetos:.o=.d))
