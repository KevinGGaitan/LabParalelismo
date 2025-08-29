#!/usr/bin/perl
#**************************************************************
#         		Pontificia Universidad Javeriana
#     Autor: Kevin Garay
#     Fecha: Agosto 2025
#     Materia: Sistemas Operativos
#     Tema: Taller de Evaluación de Rendimiento
#     Fichero: script automatización ejecución por lotes 
#****************************************************************/

$Path = `pwd`;
chomp($Path);

# Nombre del ejecutable
$Nombre_Ejecutable = "mmClasicaOpenMP";
@Size_Matriz = (80, 160, 240, 400, 800, 1200, 2400,3200, 4000, 5600 ,6000, 7200);
@Num_Hilos = (1,4,8,16,20);
$Repeticiones = 3;

#  Crear carpeta "resultados" si no existe
mkdir "$Path/resultados" unless -d "$Path/resultados";

foreach $size (@Size_Matriz) {
    foreach $hilo (@Num_Hilos) {

        #  Ahora los .dat se guardan en resultados/
        $file = "$Path/resultados/${Nombre_Ejecutable}-${size}-Hilos-${hilo}.dat";

        for ($i = 0; $i < $Repeticiones; $i++) {
          my $cmd = "\"$Path/$Nombre_Ejecutable\" $size $hilo >> \"$file\"";
          print "DEBUG: $cmd\n";
          system($cmd);


            printf("Ejecutando: $Path/$Nombre_Ejecutable $size $hilo\n");
        }
    }
}
