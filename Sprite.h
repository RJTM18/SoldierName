#pragma once
using namespace System::Drawing;

class Sprite{
public:
	Sprite(int Rows, int Columns, int widthSpriteSheet, int heightSpriteSheet, int Scale) :
		x(0), y(0),
		indexX(0), indexY(0),
		widthFrame(widthSpriteSheet / Columns),
		heightFrame(heightSpriteSheet / Rows),
		rows(Rows), columns(Columns),
		scale(Scale) {};
	~Sprite() {};

	int getX() { return this->x; };
	int getY() { return this->y; };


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

