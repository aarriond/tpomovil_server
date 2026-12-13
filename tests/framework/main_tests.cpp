/*
 * main_tests.cpp
 *
 *   tests.exe --list     lista los tests
 *   tests.exe <nombre>   corre uno; guarda el log en out/<nombre>.log; sale con 0 si pasa
 */

#include "test.h"
#include "placa.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>

namespace
{
struct Test
{
	const char *nombre;
	const char *archivo;
	FuncionTest f;
};
std::vector<Test> &Tests()
{
	static std::vector<Test> t;
	return t;
}
int g_fallas = 0;
std::string g_spec;
} // namespace

int RegistrarTest(const char *nombre, const char *archivo, FuncionTest f)
{
	Tests().push_back({nombre, archivo, f});
	return 0;
}

void FallaTest(const char *archivo, int linea, const std::string &msg)
{
	g_fallas++;
	const char *base = strrchr(archivo, '/');
	base = base ? base + 1 : archivo;
	char buf[1024];
	snprintf(buf, sizeof(buf), "FALLA %s:%d (t = %.3f ms): %s", base, linea, sim::Ms(), msg.c_str());
	printf("  %s\n", buf);
	sim::Log("%s", buf);
}

void AnotarSpec(const char *seccion)
{
	g_spec = seccion;
	sim::Log("SPEC: %s", seccion);
}

int main(int argc, char **argv)
{
	if (argc < 2)
	{
		printf("uso: %s --list | <nombre>\n", argv[0]);
		return 2;
	}
	if (!strcmp(argv[1], "--list"))
	{
		for (const auto &t : Tests())
			printf("%s\n", t.nombre);
		return 0;
	}
	for (const auto &t : Tests())
	{
		if (strcmp(t.nombre, argv[1]))
			continue;
		sim::Log("==== TEST %s ====", t.nombre);
		placa::Arrancar();
		t.f();
		for (const auto &e : sim::Errores())
			FallaTest(t.archivo, 0, "error del simulador: " + e);
		sim::Log("==== %s: %s ====", t.nombre, g_fallas ? "FALLA" : "PASA");
		const char *dir = getenv("TESTS_OUT");
		std::string ruta = std::string(dir ? dir : "out") + "/" + t.nombre + ".log";
		sim::GuardarLog(ruta);
		if (!g_spec.empty())
			printf("  spec: %s\n", g_spec.c_str());
		return g_fallas ? 1 : 0;
	}
	printf("no existe el test %s\n", argv[1]);
	return 2;
}
