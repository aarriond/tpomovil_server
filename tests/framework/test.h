/*
 * test.h
 *
 * Mini framework de tests (sin dependencias). Cada TEST corre en su propio proceso (lo arma
 * run_tests.sh), así el estado global del firmware arranca de cero en cada uno.
 *
 *   TEST(nombre) { ... }              registra un test
 *   CHECK(cond)                       falla si cond es falsa (y sigue)
 *   CHECK_EQ(obtenido, esperado)      falla si son distintos, mostrando los dos valores
 *   SPEC("sección")                   anota qué parte de la especificación verifica el test
 */

#ifndef TEST_H_
#define TEST_H_

#include "sim.h"
#include <sstream>
#include <string>

typedef void (*FuncionTest)(void);
int RegistrarTest(const char *nombre, const char *archivo, FuncionTest f);
void FallaTest(const char *archivo, int linea, const std::string &msg);
void AnotarSpec(const char *seccion);

#define TEST(nombre)                                                         \
	static void nombre(void);                                                \
	static int nombre##_registro = RegistrarTest(#nombre, __FILE__, nombre); \
	static void nombre(void)

#define CHECK(cond)                                                     \
	do                                                                  \
	{                                                                   \
		if (!(cond))                                                    \
			FallaTest(__FILE__, __LINE__, "CHECK(" #cond ") es falso"); \
	} while (0)

#define CHECK_EQ(obtenido, esperado)                                                          \
	do                                                                                        \
	{                                                                                         \
		auto _o = (obtenido);                                                                 \
		auto _e = (esperado);                                                                 \
		if (!(_o == _e))                                                                      \
		{                                                                                     \
			std::ostringstream _s;                                                            \
			_s << #obtenido << " = " << ValorTexto(_o) << ", se esperaba " << ValorTexto(_e); \
			FallaTest(__FILE__, __LINE__, _s.str());                                          \
		}                                                                                     \
	} while (0)

#define SPEC(seccion) AnotarSpec(seccion)

template <typename T>
std::string ValorTexto(const T &v)
{
	std::ostringstream s;
	s << +v;
	return s.str();
}
inline std::string ValorTexto(const std::string &v)
{
	return "\"" + v + "\"";
}
inline std::string ValorTexto(const char *v)
{
	return std::string("\"") + v + "\"";
}
inline std::string ValorTexto(bool v)
{
	return v ? "true" : "false";
}

#endif /* TEST_H_ */
