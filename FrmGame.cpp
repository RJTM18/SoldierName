#include "pch.h"
#include "FrmGame.h"

namespace JuegoDeRafa {
	Bitmap^ FrmGame::cargarImagen(String^ ubicacionImagen) {
		String^ ruta = Path::Combine(Application::StartupPath, ubicacionImagen);
		if (!File::Exists(ruta)) ruta = ubicacionImagen;
		return gcnew Bitmap(ruta);
	};

};