#include "TorbellinoSR.h"

TorbellinoSR::TorbellinoSR(Vector3 centro, float intensidad)
{
	_centro = centro;
	_intensidad = intensidad;
}

void TorbellinoSR::updateForce(SolidoRigido* solido)
{
	PxRigidDynamic* d = solido->comprobarDinamico();
	if (!d) return;
	PxVec3 r = d->getGlobalPose().p - _centro;
	if (PxVec3(r.x, 0.0f, r.z).magnitude() > 30.0f) return;   // radio de accion
	float k = _intensidad * 0.02f;                             // 50 -> 1
	PxVec3 vAire(-r.z * k - r.x, 20.0f, r.x * k - r.z);        // giro + atraccion al eje + subida
	d->addForce((vAire - d->getLinearVelocity()) * 5.0f);
}
