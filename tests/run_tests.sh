#!/usr/bin/env bash
# Compila el firmware para la PC junto con el simulador y corre cada test en su propio proceso.
#   ./run_tests.sh            compila y corre todos
#   ./run_tests.sh patron     corre solo los tests cuyo nombre contiene "patron"
# Logs por test en tests/out/<nombre>.log; resumen en tests/out/resumen.txt
# Variables opcionales (para correr varias copias en paralelo):
#   BUILD=dir   carpeta de compilación (por defecto build)
#   OUT=dir     carpeta de logs (por defecto out)
#   SUITES="suites/a.cpp suites/b.cpp"   suites a compilar (por defecto todas)
set -u
cd "$(dirname "$0")"
export PATH=/c/msys64/ucrt64/bin:$PATH

SRC=../TPOmovil/src
BUILD=${BUILD:-build}
OUT=${OUT:-out}
export TESTS_OUT="$OUT"
mkdir -p "$BUILD" "$OUT"

CXX=g++
# -funsigned-char: en ARM char es unsigned, igual que en la placa
FLAGS="-std=gnu++17 -O1 -g -funsigned-char -fno-exceptions -Wall -Wno-unused -include sim/sim_prelude.h -Isim -Iframework"
for d in $(find "$SRC" -type d); do FLAGS="$FLAGS -I$d"; done

# Fuentes del firmware que no se compilan para la PC
# Potenciometro: no se usa y declara Potenciometro::s_pote sin definirlo (no enlaza)
EXCLUIR='Potenciometro\.cpp|main\.cpp|cr_startup|cr_cpp_config|crp\.c|mtb\.c|oscilador\.cpp|\.s$'
FUENTES="$(find "$SRC" -name '*.cpp' | grep -Ev "$EXCLUIR") sim/sim.cpp $(ls framework/*.cpp) ${SUITES:-$(ls suites/*.cpp 2>/dev/null)}"

OBJS=""
ERROR=0
for f in $FUENTES; do
	o="$BUILD/$(echo "$f" | sed 's|^\.\./||; s|[/.]|_|g').o"
	OBJS="$OBJS $o"
	if [ ! -f "$o" ] || [ "$f" -nt "$o" ] || [ -n "$(find "$SRC" sim framework -name '*.h' -newer "$o" 2>/dev/null | head -1)" ]; then
		$CXX $FLAGS -c "$f" -o "$o" || ERROR=1
	fi
done
[ $ERROR -eq 0 ] || { echo "Error de compilación"; exit 2; }
$CXX -o "$BUILD/tests.exe" $OBJS || { echo "Error de enlace"; exit 2; }

PASA=0; FALLA=0; LISTA_FALLAS=""
: > "$OUT/resumen.txt"
for t in $("$BUILD/tests.exe" --list | tr -d '\r'); do
	if [ $# -ge 1 ] && [[ "$t" != *"$1"* ]]; then continue; fi
	salida=$("$BUILD/tests.exe" "$t" 2>&1)
	if [ $? -eq 0 ]; then
		PASA=$((PASA + 1)); echo "PASA  $t" | tee -a "$OUT/resumen.txt"
	else
		FALLA=$((FALLA + 1)); LISTA_FALLAS="$LISTA_FALLAS $t"
		echo "FALLA $t" | tee -a "$OUT/resumen.txt"
		echo "$salida" | tee -a "$OUT/resumen.txt"
	fi
done
echo "---- $PASA pasan, $FALLA fallan ----" | tee -a "$OUT/resumen.txt"
[ $FALLA -eq 0 ]
