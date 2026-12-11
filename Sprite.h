#pragma once
using namespace System::Drawing;

enum Direccion { Ninguno, Arriba, Abajo, Derecha, Izquierda };

class Sprite{
public:
	Sprite(int x, int y, int Rows, int Columns, int widthSpriteSheet, int heightSpriteSheet, int Scale) :
		x(x), y(y),
		indexX(0), indexY(0),
		widthFrame(widthSpriteSheet / Columns),
		heightFrame(heightSpriteSheet / Rows),
		rows(Rows), columns(Columns),
		scale(Scale) {};
	~Sprite() {};

	int getX() { return this->x; };
	int getY() { return this->y; };
	int getIndexY() { return this->indexY; };
	int getScale() { return this->scale; };

	void dibujar(Graphics^ g, Bitmap^ imagen) {
		Rectangle recorte(indexX * widthFrame, indexY * heightFrame, widthFrame, heightFrame);
		Rectangle destino(x, y, (widthFrame * scale), (heightFrame * scale));
		g->DrawImage(imagen, destino, recorte, GraphicsUnit::Pixel);
	};

protected:
	int x, y;
	//sprite charac.
	int indexX, indexY;
	int widthFrame, heightFrame;
	int rows, columns;
	int scale;
};

