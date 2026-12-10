# Datos de GLAD. glad.mk define GLAD_INC_DIRS y GLAD_LIB_DIRS
GLAD_DIR = third_party/glad
include $(GLAD_DIR)/glad.mk

# Datos de DLFDM, la física de la cátedra. dlfdm.mk define DLFDM_INC_DIRS y DLFDM_LIB_DIRS
DLFDM_DIR = third_party/dlfdm
include $(DLFDM_DIR)/dlfdm.mk

# stb_image, para leer las imágenes. Es un solo header, así que solo se suma a los includes
STB_DIR = third_party/stb

# Carpetas donde se buscan los headers
INC_DIRS = src $(GLAD_INC_DIRS) $(DLFDM_INC_DIRS) $(STB_DIR)

# Carpetas con código para compilar. No se revisan las subcarpetas,
# así que cada una se tiene que agregar a esta lista
LIB_DIRS = src src/common src/graficos src/mundo src/vuelo $(GLAD_LIB_DIRS) $(DLFDM_LIB_DIRS)

# Opciones de compilación y bibliotecas. Con -MMD -MP, el compilador
# anota en archivos .d qué headers usa cada archivo de código.
# -O2 le pide al compilador que optimice el código, así el programa corre más rápido.
# -g deja la información para depurar, que no cambia la velocidad
CPPFLAGS = $(addprefix -I,$(INC_DIRS)) -MMD -MP
CXXFLAGS = -std=c++17 -O2 -g -Wall -Wextra
LDLIBS   = -lglfw

# Buscar los archivos de código y armar la lista de objetos
SRC = $(foreach dir,$(LIB_DIRS),$(wildcard $(dir)/*.cpp $(dir)/*.c))
OBJ = $(patsubst %,build/%.o,$(SRC))

# Unir los objetos para crear el programa
bin/simulador: $(OBJ)
	mkdir -p bin
	g++ $(OBJ) -o $@ $(LDLIBS)

# Compilar cada archivo de C++
build/%.cpp.o: %.cpp
	mkdir -p $(dir $@)
	g++ $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@

# Compilar cada archivo de C, por ahora solo GLAD
build/%.c.o: %.c
	mkdir -p $(dir $@)
	gcc $(CPPFLAGS) -c $< -o $@

run: bin/simulador
	./bin/simulador

clean:
	rm -rf build bin

# Leer los archivos .d para volver a compilar cuando cambia un header.
# El guion evita un error si todavía no existen
-include $(OBJ:.o=.d)

.PHONY: run clean
