#pragma once
#include "Soldier.h"
#include "SoldierAtacando.h"

class JuegoGestor {
public:
	JuegoGestor(int widthScreen, int heightScreen) : widthScreen(widthScreen), heightScreen(heightScreen), 
		soldier(nullptr), soldierAtacando(nullptr) {};
	~JuegoGestor() {
		delete soldier;
		delete soldierAtacando;
	};

	void crearSoldier(int x, int y, int Speed, int Rows, int Columns, int WidthSpriteSheet, int HeightSpriteSheet, int Scale) {
		soldier = new Soldier(x, y, Speed, Rows, Columns, WidthSpriteSheet, HeightSpriteSheet, Scale);
	};

	//El fin de estas dos funciones es el siguiente: que, cuando el jugador presione un espacio, se cree, 
	//justo en ese mismo momento, la función `crear soldado atacando`, y este realiza su animación, todo normal. 
	// Después de realizar su animación, activaré `eliminar soldado atacando` para borrarlo de la memoria, 
	// así no estaría acumulando. Básicamente, sería el inicio y el final que activa en ese botón.
	
	SoldierAtacando* crearSoldadoAtacando(int WidthSpriteSheet, int HeightSpriteSheet) {
		return new SoldierAtacando(
			soldier->getX(), 
			soldier->getY(), 
			4, 6,
			WidthSpriteSheet, 
			HeightSpriteSheet, 
			soldier->getScale(), 
			soldier->getIndexY());
	};

	void dibujarSoldier(Graphics^ g, Bitmap^ ImgSoldier) {
		soldier->dibujar(g, ImgSoldier);
	};

	void moverSoldierAnimacion(Direccion direccion, int widthScreen, int heightScreen) {
		soldier->mover(direccion, widthScreen, heightScreen);
	};  

	bool getSoldierAcasoEstaAtacando() {
		return soldierAtacando->getAcasoSoldierEstaAtacando();
	}

	void dibujarSoldierAtacando(Graphics^ g, Bitmap^ ImgSoldierAtacando) {
		soldierAtacando->dibujar(g, ImgSoldierAtacando);
	};

	void atacarSoldierAnimacion(int WidthSpriteSheet, int HeightSpriteSheet) {
		soldierAtacando = crearSoldadoAtacando(WidthSpriteSheet, HeightSpriteSheet);
	};
	
	void actualizarAtaque() {
		soldierAtacando->animarAtaque();
		if (!soldierAtacando->getAcasoSoldierEstaAtacando()) {
			delete soldierAtacando;
			soldierAtacando = nullptr;
		}
	};

	bool soldierAtacandoExiste() { return soldierAtacando != nullptr; }

private:
	int widthScreen, heightScreen;

	Soldier* soldier;
	SoldierAtacando* soldierAtacando;
};

