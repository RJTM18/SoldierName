#pragma once
#include "Sprite.h"

enum Direccion { Ninguno, Arriba, Abajo, Derecha, Izquierda };

class Soldier : public Sprite{
public:
	Soldier(int x, int y, int Speed, int Rows, int Columns, int WidthFrame, int HeightFrame, int Scale) :
		Sprite(Rows, Columns, WidthFrame, HeightFrame, Scale), Sprite::x(x), y(y), dx(0), dy(0), speed(Speed) {};
	~Soldier() {};

	void mover(Direccion direccion, int widthScreen, int heightScreen) {
		//inicio
		dx = dy = 0;

		if (direccion == Derecha)	dx = 1;
		if (direccion == Izquierda) dx = -1;
		if (direccion == Arriba)	dy = -1;
		if (direccion == Abajo)		dy = 1;

		x += speed * dx;
		y += speed * dy;

		//limites
		if (x < 0) x = 0;
		if (y < 0) y = 0;
		if (x > widthScreen - (widthFrame * scale)) x = widthScreen - (widthFrame * scale);
		if (y > heightScreen - (heightFrame * scale)) y = heightScreen - (heightFrame * scale);

		animar(direccion);
	};

	void animar(Direccion direccion) {
		if (direccion == Abajo)		indexY = 0;
		if (direccion == Izquierda) indexY = 1;
		if (direccion == Derecha)	indexY = 2;
		if (direccion == Arriba)	indexY = 3;

		if (direccion != Ninguno) {
			indexX++;
			if (indexX >= columns) indexX = 0;
		}
	};

private:
	int dx, dy;
	int speed;
};
