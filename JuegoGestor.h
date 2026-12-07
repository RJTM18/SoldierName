#pragma once
#include "Soldier.h"

class JuegoGestor {
public:
	JuegoGestor(int widthScreen, int heightScreen) : widthScreen(widthScreen), heightScreen(heightScreen), soldier(nullptr) {};
	~JuegoGestor() {};

	void crearSoldier(int x, int y, int Speed, int Rows, int Columns, int WidthFrame, int HeightFrame, int Scale) {
		soldier = new Soldier(x, y, Speed, Rows, Columns, WidthFrame, HeightFrame, Scale);
	};

	void dibujarSoldier(Graphics^ g, Bitmap^ ImgSoldier) {
		soldier->dibujar(g, ImgSoldier);
	};

	void moverSoldierAnimacion(Direccion direccion, int widthScreen, int heightScreen) {
		soldier->mover(direccion, widthScreen, heightScreen);
	};  

	void atacarSoldierAnimacion() {

	};

private:
	int widthScreen, heightScreen;
	Soldier* soldier;
};

