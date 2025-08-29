#**************************************************************
#        Pontificia Universidad Javeriana
#        Autor: Kevin Garay
#        Fecha: Agosto 2025
#        Materia: Sistemas Operativos
#        Tema: Taller de Evaluación de Rendimiento
#        Fichero: Makefile para compilar y ejecutar pruebas
#**************************************************************

# Nombre del ejecutable
PROG = mmClasicaOpenMP

# Compilador y banderas
CC = gcc
CFLAGS = -fopenmp -O2

# Archivos
SRC = $(PROG).c

# Carpeta resultados
RESULTS_DIR = resultados

# Regla por defecto: compilar
all: $(PROG)

# Compilación
$(PROG): $(SRC)
	$(CC) $(CFLAGS) -o $@ $<

# Ejecutar el lanzador
run: $(PROG)
	@mkdir -p $(RESULTS_DIR)
	@echo "Ejecutando lanzador.pl..."
	@chmod +x lanzador.pl
	@./lanzador.pl

# Limpieza
clean:
	rm -f $(PROG) $(RESULTS_DIR)/*.dat
