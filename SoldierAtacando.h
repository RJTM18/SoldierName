#pragma once
#include "Sprite.h"

class SoldierAtacando : public Sprite {
public:
	SoldierAtacando(int x, int y, int Rows, int Columns, int WidthSpriteSheet, int HeightSpriteSheet, int Scale) :
		Sprite(x, y, Rows, Columns, WidthSpriteSheet, HeightSpriteSheet, Scale), AcasoAnimacionAtaqueAcabo(false) {};
	~SoldierAtacando() {};

	bool getAcasoAnimacionAtaqueAcabo() { return AcasoAnimacionAtaqueAcabo; }
	
	void animarAtaque(Direccion direccion) {
		if (direccion == Abajo)		indexY = 0;
		if (direccion == Izquierda) indexY = 1;
		if (direccion == Derecha)	indexY = 2;
		if (direccion == Arriba)	indexY = 3;

		if (direccion != Ninguno) {
			indexX++;
			if (indexX >= columns) {
				indexX = 0;
				AcasoAnimacionAtaqueAcabo = true;
			}
		}
	};

private:
	bool AcasoAnimacionAtaqueAcabo;
};