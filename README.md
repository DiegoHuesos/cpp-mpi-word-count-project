# Bolsa de palabras en C++ con MPI

Proyecto de Cómputo Paralelo y en la Nube del ITAM, realizado por Diego Hernández Delgado e Isaías Jesús García Moreno. Compara el conteo secuencial y el conteo con seis procesos MPI sobre seis libros de Dickens y Shakespeare.

## Cómo funciona

Los archivos de [Books](Books/) contienen tokens separados por comas. La primera línea de [vocabulario.csv](vocabulario.csv) indica cuántas palabras siguen. Ambos programas usan el mismo código de conteo y generan una matriz CSV con una fila por palabra y una columna por libro, en el orden de los argumentos.

- [Versión secuencial](Serial_Words_Bag.cpp). Un proceso cuenta los seis libros uno tras otro y escribe `serial_output.csv`.
- [Versión MPI](Parallel_Words_Bag.cpp). Cada proceso usa su rango para elegir un libro, lee el vocabulario compartido y calcula su vector de conteos. `MPI_Gather` reúne los seis vectores en el rango 0, que escribe `parallel_output.csv`.
- [Código compartido](Words_Bag.h). Lee el vocabulario, cuenta los tokens y escribe el CSV.

## Compilar en Windows

Se necesita MinGW-w64 de 64 bits con `g++`, Microsoft MPI Runtime con `mpiexec` y Microsoft MPI SDK. Los comandos esperan que estén configuradas las variables `MSMPI_INC` y `MSMPI_LIB64` del SDK. Desde la raíz del repositorio, en PowerShell, ejecuta los siguientes comandos.

~~~powershell
New-Item -ItemType Directory -Force build | Out-Null

g++ -std=c++17 -O2 -Wall -Wextra Serial_Words_Bag.cpp -o build/Serial_Words_Bag.exe
if ($LASTEXITCODE -ne 0) { throw 'Falló la compilación secuencial' }

g++ -std=c++17 -O2 -Wall -Wextra "-I$env:MSMPI_INC" Parallel_Words_Bag.cpp "$env:MSMPI_LIB64/msmpi.lib" -o build/Parallel_Words_Bag.exe
if ($LASTEXITCODE -ne 0) { throw 'Falló la compilación MPI' }
~~~

## Ejecutar y comparar los resultados

Los scripts ejecutan los binarios recién compilados con los mismos seis libros, en el mismo orden. Si los ejecutas desde la raíz, se sobrescriben los CSV de salida del repositorio.

~~~powershell
.\run_serial.bat
if ($LASTEXITCODE -ne 0) { throw 'Falló la ejecución secuencial' }

.\run_parallel.bat
if ($LASTEXITCODE -ne 0) { throw 'Falló la ejecución MPI' }

$serial = (Get-FileHash serial_output.csv).Hash
$parallel = (Get-FileHash parallel_output.csv).Hash
if ($serial -ne $parallel) { throw 'Los resultados difieren' }
"CSV idénticos: $serial"
~~~

La ejecución verificada con los archivos incluidos generó CSV idénticos para las 15,164 palabras del vocabulario. También se comprobaron los 90,984 conteos con un cálculo independiente en Python.

## Medir el rendimiento

Ambos programas imprimen el tiempo en milisegundos desde la lectura del vocabulario hasta la escritura del CSV. La medida MPI incluye la comunicación entre procesos y empieza después de inicializar MPI y sincronizar los procesos. Para comparar el rendimiento, ejecuta cada versión diez veces con las mismas entradas en el mismo equipo. Divide el tiempo promedio secuencial entre el tiempo promedio MPI para calcular el *speedup*. El [notebook del proyecto](computo_paralelo_bolsa_de_palabras.ipynb) conserva el contexto del experimento original.
