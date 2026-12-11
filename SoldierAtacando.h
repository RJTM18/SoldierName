#pragma once
#include "Sprite.h"

class SoldierAtacando : public Sprite {
public:
	SoldierAtacando(int x, int y, int Rows, int Columns, int WidthSpriteSheet, int HeightSpriteSheet, int Scale, int SpecificRow) :
		Sprite(x, y, Rows, Columns, WidthSpriteSheet, HeightSpriteSheet, Scale), AcasoSoldierEstaAtacando(true) {
		
		this->indexY = SpecificRow;
	};

	~SoldierAtacando() {};

	bool getAcasoSoldierEstaAtacando() { return AcasoSoldierEstaAtacando; }
	
	void animarAtaque() {
		indexX++;
		if (indexX >= columns) {
			indexX = 0;
			AcasoSoldierEstaAtacando = false;	
		}
	};

private:
	bool AcasoSoldierEstaAtacando;
};