#pragma once
#include "Soldier.h"
#include "SoldierAtacando.h"

class JuegoGestor {
public:
	JuegoGestor(int widthScreen, int heightScreen) : widthScreen(widthScreen), heightScreen(heightScreen), soldier(nullptr) {};
	~JuegoGestor() {
		delete soldier;
	};

	void crearSoldier(int x, int y, int Speed, int Rows, int Columns, int WidthSpriteSheet, int HeightSpriteSheet, int Scale) {
		soldier = new Soldier(x, y, Speed, Rows, Columns, WidthSpriteSheet, HeightSpriteSheet, Scale);
	};

	//El fin de estas dos funciones es el siguiente: que, cuando el jugador presione un espacio, se cree, 
	//justo en ese mismo momento, la función `crear soldado atacando`, y este realiza su animación, todo normal. 
	// Después de realizar su animación, activaré `eliminar soldado atacando` para borrarlo de la memoria, 
	// así no estaría acumulando. Básicamente, sería el inicio y el final que activa en ese botón.
	
	SoldierAtacando* crearSoldadoAtacando(int WidthSpriteSheet, int HeightSpriteSheet) {
		SoldierAtacando* soldierAtaque = new SoldierAtacando(
			soldier->getX(),
			soldier->getY(),
			/* rows */ 4,
			/* columns */ 6,
			WidthSpriteSheet,
			HeightSpriteSheet,
			soldier->getScale()
		);

		return soldierAtaque;
	};

	void dibujarSoldier(Graphics^ g, Bitmap^ ImgSoldier) {
		soldier->dibujar(g, ImgSoldier);
	};

	void dibujarSoldierAtacando(Graphics^ g, Bitmap^ ImgSoldierAtacando) {
		
	};

	void moverSoldierAnimacion(Direccion direccion, int widthScreen, int heightScreen) {
		soldier->mover(direccion, widthScreen, heightScreen);
	};  

	void atacarSoldierAnimacion(Direccion direccion, int WidthSpriteSheet, int HeightSpriteSheet) {
		if (direccion == Ninguno) return;

		SoldierAtacando* soldierAtaque = crearSoldadoAtacando(WidthSpriteSheet, HeightSpriteSheet);
		soldierAtaque->animarAtaque(direccion);

		if (soldierAtaque->getAcasoAnimacionAtaqueAcabo()) delete soldierAtaque;
	};

private:
	int widthScreen, heightScreen;

	Soldier* soldier;
};

