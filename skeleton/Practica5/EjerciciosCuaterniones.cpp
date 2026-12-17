#include <ctype.h>
#include <cmath>
#include "EjerciciosCuaterniones.h"

EjerciciosCuaterniones::EjerciciosCuaterniones()
{
	_activa = false;
	_physics = nullptr;
	_scene = nullptr;
}

EjerciciosCuaterniones::~EjerciciosCuaterniones()
{
}

void EjerciciosCuaterniones::init(PxPhysics* physics, PxScene* scene)
{
	_physics = physics;
	_scene = scene;
}

void EjerciciosCuaterniones::cleanup()
{
	limpiar();
}

void EjerciciosCuaterniones::limpiar()
{
	for (auto m : _marcadores) delete m;
	_marcadores.clear();
}

// Coloca una flecha en la orientacion "respuesta". Verde si coincide con "esperado", rojo si no (recordad
// que un cuaternion y su opuesto representan la misma rotacion). Si esta mal, añade una flecha
// semitransparente en la orientacion correcta para poder comparar. A partir del ejercicio 2, todos parten
// del mismo punto y tambien se dibuja su orientacion inicial (identidad) en gris, para comparar antes/despues.
void EjerciciosCuaterniones::comprobarRotacion(int numero, int subindice, PxQuat respuesta, PxQuat esperado)
{
	PxQuat r = respuesta.getNormalized();
	PxQuat e = esperado.getNormalized();
	bool correcto = fabsf(r.dot(e)) > 0.999f;

	// El ejercicio 1 muestra sus tres sub-casos (1a/1b/1c) a la vez, cada uno en su propio hueco por
	// subindice. Del 2 en adelante, todos usan el mismo punto: la escena se resetea entre teclas, asi que
	// no hace falta separarlos, y usar siempre el mismo sitio hace mas facil comparar.
	Vector3 base = (numero == 1) ? Vector3(5.0f, 5.0f + subindice * 3.0f, 0.0f) : Vector3(0.0f, 10.0f, 0.0f);
	Vector4 color = correcto ? Vector4(0.0f, 1.0f, 0.0f, 1.0f) : Vector4(1.0f, 0.0f, 0.0f, 1.0f);

	if (numero != 1) {
		crearFlecha(base, PxQuat(PxIdentity), Vector4(0.6f, 0.6f, 0.6f, 1.0f));
	}

	crearFlecha(base, r, color);

	if (!correcto) {
		crearFlecha(base, e, Vector4(0.0f, 0.0f, 1.0f, 0.35f));
	}
}

void EjerciciosCuaterniones::crearFlecha(Vector3 pos, PxQuat orientacion, Vector4 color)
{
	PxTransform poseVara(pos, orientacion.getNormalized());

	PxRigidStatic* vara = _physics->createRigidStatic(poseVara);
	PxShape* formaVara = CreateShape(PxBoxGeometry(0.15f, 0.15f, 1.5f));
	vara->attachShape(*formaVara);
	_scene->addActor(*vara);
	_marcadores.push_back(new SolidoRigido(vara, new RenderItem(formaVara, vara, color), "flecha"));

	PxTransform poseAleta = poseVara.transform(PxTransform(Vector3(0.35f, 0.0f, 1.1f)));
	PxRigidStatic* aleta = _physics->createRigidStatic(poseAleta);
	PxShape* formaAleta = CreateShape(PxBoxGeometry(0.5f, 0.12f, 0.3f));
	aleta->attachShape(*formaAleta);
	_scene->addActor(*aleta);
	_marcadores.push_back(new SolidoRigido(aleta, new RenderItem(formaAleta, aleta, color), "flecha_aleta"));
}

// Igual que comprobarRotacion pero comparando una posicion (Actividad 4, ejercicio 9).
void EjerciciosCuaterniones::comprobarPosicion(int numero, int subindice, Vector3 respuesta, Vector3 esperado)
{
	bool correcto = (respuesta - esperado).magnitude() < 0.1f;
	Vector4 color = correcto ? Vector4(0.0f, 1.0f, 0.0f, 1.0f) : Vector4(1.0f, 0.0f, 0.0f, 1.0f);
	Vector3 offset(numero * 5.0f, 0.0f, subindice * 8.0f);

	PxRigidStatic* actor = _physics->createRigidStatic(PxTransform(respuesta + offset));
	PxShape* forma = CreateShape(PxSphereGeometry(0.5f));
	actor->attachShape(*forma);
	_scene->addActor(*actor);
	_marcadores.push_back(new SolidoRigido(actor, new RenderItem(forma, actor, color), "ejercicio"));

	if (!correcto) {
		PxRigidStatic* fantasma = _physics->createRigidStatic(PxTransform(esperado + offset));
		PxShape* formaFantasma = CreateShape(PxSphereGeometry(0.5f));
		fantasma->attachShape(*formaFantasma);
		_scene->addActor(*fantasma);
		_marcadores.push_back(new SolidoRigido(fantasma, new RenderItem(formaFantasma, fantasma, Vector4(0.0f, 0.0f, 1.0f, 0.35f)), "esperado"));
	}
}

void EjerciciosCuaterniones::keyPress(unsigned char key)
{
	const PxQuat ROT_30_X(PxPi / 6.0f, Vector3(1.0f, 0.0f, 0.0f));

	switch (toupper(key)) {
	case 'C':
		_activa = !_activa;
		break;

	case '1':
		if (!_activa) break;
		limpiar();
		comprobarRotacion(1, 0, ejercicio1a(), PxQuat(PxPi / 6.0f, Vector3(1.0f, 0.0f, 0.0f)));
		comprobarRotacion(1, 1, ejercicio1b(), PxQuat(PxPi / 3.0f, Vector3(0.0f, 1.0f, 0.0f)));
		comprobarRotacion(1, 2, ejercicio1c(), PxQuat(PxPi, Vector3(0.0f, 0.0f, 1.0f)));
		break;

	case '2':
		if (!_activa) break;
		limpiar();
		comprobarRotacion(2, 0, ejercicio2(), ROT_30_X);
		break;

	case '3':
		if (!_activa) break;
		limpiar();
		comprobarRotacion(3, 0, ejercicio3(), ROT_30_X);
		break;

	case '4':
		if (!_activa) break;
		limpiar();
		comprobarRotacion(4, 0, ejercicio4(), ROT_30_X);
		break;

	case '5':
		if (!_activa) break;
		limpiar();
		comprobarRotacion(5, 0, ejercicio5(), ROT_30_X);
		break;

	case '6':
		if (!_activa) break;
		limpiar();
		comprobarRotacion(6, 0, ejercicio6(), PxQuat(PxPi / 4.0f, Vector3(0.0f, 0.0f, 1.0f)));
		break;

	case '7':
	{
		if (!_activa) break;
		limpiar();
		PxQuat esperado7 = PxQuat(50.0f * PxPi / 180.0f, Vector3(1.0f, 0.0f, 0.0f)) * PxQuat(25.0f * PxPi / 180.0f, Vector3(0.0f, 1.0f, 0.0f));
		comprobarRotacion(7, 0, ejercicio7(), esperado7);
		break;
	}

	case '8':
	{
		if (!_activa) break;
		limpiar();
		PxQuat esperado8 = PxQuat(50.0f * PxPi / 180.0f, Vector3(1.0f, 0.0f, 0.0f)) * PxQuat(25.0f * PxPi / 180.0f, Vector3(0.0f, 1.0f, 0.0f));
		comprobarRotacion(8, 0, ejercicio8(), esperado8);
		break;
	}

	case '9':
	{
		if (!_activa) break;
		limpiar();
		PxQuat q(0.0f, 0.22f, 0.0f, 0.98f); // x,y,z,w segun el constructor de PxQuat
		Vector3 esperado9_1 = q.getNormalized().rotate(Vector3(10.0f, 20.0f, 30.0f));
		comprobarPosicion(9, 0, ejercicio9_1(), esperado9_1);
		comprobarPosicion(9, 1, ejercicio9_2(), Vector3(0.0f, 0.0f, 0.0f));
		break;
	}

	default:
		break;
	}
}

// ------------------------------------------------------------------
// TODO: implementad cada ejercicio. De momento devuelven la identidad (sin rotacion), por lo que se pintaran en rojo.
// ------------------------------------------------------------------

static float rad(float grados) { return grados * PxPi / 180.0f; }

// PxMat33 se construye por COLUMNAS
static PxMat33 matX(float a) {
	return PxMat33(Vector3(1, 0, 0), Vector3(0, cosf(a), sinf(a)), Vector3(0, -sinf(a), cosf(a)));
}
static PxMat33 matY(float a) {
	return PxMat33(Vector3(cosf(a), 0, -sinf(a)), Vector3(0, 1, 0), Vector3(sinf(a), 0, cosf(a)));
}
static PxMat33 matZ(float a) {
	return PxMat33(Vector3(cosf(a), sinf(a), 0), Vector3(-sinf(a), cosf(a), 0), Vector3(0, 0, 1));
}

PxQuat EjerciciosCuaterniones::ejercicio1a() { return PxQuat(matX(rad(30))); }
PxQuat EjerciciosCuaterniones::ejercicio1b() { return PxQuat(matY(rad(60))); }
PxQuat EjerciciosCuaterniones::ejercicio1c() { return PxQuat(matZ(rad(180))); }

PxQuat EjerciciosCuaterniones::ejercicio2()
{
	// Z-X-Z: (0, 30, 0)
	PxQuat qz1(0.0f, Vector3(0, 0, 1));
	PxQuat qx(rad(30), Vector3(1, 0, 0));
	PxQuat qz2(0.0f, Vector3(0, 0, 1));
	return qz1 * qx * qz2;
}

PxQuat EjerciciosCuaterniones::ejercicio3()
{
	return PxQuat(rad(30), Vector3(1, 0, 0));
}

PxQuat EjerciciosCuaterniones::ejercicio4()
{
	return PxQuat(sinf(rad(15)), 0.0f, 0.0f, cosf(rad(15)));
}

PxQuat EjerciciosCuaterniones::ejercicio5()
{
	// Z-Y-Z: (-90, 30, 90)
	PxQuat qz1(rad(-90), Vector3(0, 0, 1));
	PxQuat qy(rad(30), Vector3(0, 1, 0));
	PxQuat qz2(rad(90), Vector3(0, 0, 1));
	return qz1 * qy * qz2;
}

PxQuat EjerciciosCuaterniones::ejercicio6()
{
	// R es un giro de 45 grados en Z
	return PxQuat(0.0f, 0.0f, sinf(rad(22.5f)), cosf(rad(22.5f)));
}

PxQuat EjerciciosCuaterniones::ejercicio7()
{
	// Extrinseca: la segunda rotacion multiplica por la izquierda
	return PxQuat(matX(rad(50)) * matY(rad(25)));
}

PxQuat EjerciciosCuaterniones::ejercicio8()
{
	PxQuat qy(0.0f, sinf(rad(12.5f)), 0.0f, cosf(rad(12.5f)));
	PxQuat qx(sinf(rad(25)), 0.0f, 0.0f, cosf(rad(25)));
	return qx * qy;
}

Vector3 EjerciciosCuaterniones::ejercicio9_1()
{
	PxQuat q = PxQuat(0.0f, 0.22f, 0.0f, 0.98f).getNormalized(); // (x,y,z,w)
	return q.rotate(Vector3(10, 20, 30));
}

Vector3 EjerciciosCuaterniones::ejercicio9_2()
{
	PxQuat q = PxQuat(0.0f, 0.22f, 0.0f, 0.98f).getNormalized();
	return q.rotate(Vector3(0, 0, 0));
}