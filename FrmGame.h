#pragma once
#include "JuegoGestor.h"

namespace JuegoDeRafa {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;
	using namespace System::IO;

	public ref class FrmGame : public System::Windows::Forms::Form {
	public:
		FrmGame(void) {
			InitializeComponent();
			juegoGestor = nullptr;
			teclaPresionada = Ninguno;
		};

	protected:
		~FrmGame() {
			if (components) { delete components; }
			if (juegoGestor != nullptr) delete juegoGestor;
		};

	private:
		JuegoGestor* juegoGestor;

		Direccion teclaPresionada;

		Bitmap^ soldierCaminando;
		Bitmap^ soldierAtacando;

		Bitmap^ fondo;


	private: System::Windows::Forms::Timer^ Timer;
	private: System::Windows::Forms::Panel^ pnlSprite;
	private: System::ComponentModel::IContainer^ components;


#pragma region Windows Form Designer generated code
		   void InitializeComponent(void) {
			   this->components = (gcnew System::ComponentModel::Container());
			   this->Timer = (gcnew System::Windows::Forms::Timer(this->components));
			   this->pnlSprite = (gcnew System::Windows::Forms::Panel());
			   this->SuspendLayout();
			   // 
			   // Timer
			   // 
			   this->Timer->Tick += gcnew System::EventHandler(this, &FrmGame::TImer_tick);
			   // 
			   // pnlSprite
			   // 
			   this->pnlSprite->Dock = System::Windows::Forms::DockStyle::Fill;
			   this->pnlSprite->Location = System::Drawing::Point(0, 0);
			   this->pnlSprite->Name = L"pnlSprite";
			   this->pnlSprite->Size = System::Drawing::Size(1565, 578);
			   this->pnlSprite->TabIndex = 0;
			   // 
			   // FrmGame
			   // 
			   this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
			   this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			   this->ClientSize = System::Drawing::Size(1565, 578);
			   this->Controls->Add(this->pnlSprite);
			   this->Name = L"FrmGame";
			   this->Text = L"FrmGame";
			   this->WindowState = System::Windows::Forms::FormWindowState::Maximized;
			   this->Load += gcnew System::EventHandler(this, &FrmGame::FrmGame_Load);
			   this->KeyDown += gcnew System::Windows::Forms::KeyEventHandler(this, &FrmGame::FrmGame_keyDown);
			   this->KeyUp += gcnew System::Windows::Forms::KeyEventHandler(this, &FrmGame::FrmGame_keyUp);
			   this->ResumeLayout(false);

		   };

#pragma endregion
		private: Bitmap^ cargarImagen(String^ name);

		private: System::Void FrmGame_Load(System::Object^ sender, System::EventArgs^ e) {
			if (pnlSprite->Width <= 0 || pnlSprite->Height <= 0) return;
			juegoGestor = new JuegoGestor(pnlSprite->Width, pnlSprite->Height);
			
			soldierCaminando = cargarImagen("Imagenes\\PNG\\Swordsman_lvl1\\With_shadow\\Swordsman_lvl1_Walk_with_shadow.png");
			soldierAtacando = cargarImagen("Imagenes\\PNG\\Swordsman_lvl1\\With_shadow\\Swordsman_lvl1_Walk_Attack_with_shadow.png");

			fondo = cargarImagen("Imagenes\\PNG_back\\1\\terrace.png");

			juegoGestor->crearSoldier(
				/* x */ 500,
				/* y */ pnlSprite->Height / 2,
				/* speed */ 30,
				/* rows */ 4,
				/* columns */ 6,
				/* widthFrame */ soldierCaminando->Width,
				/* heihthFrame */ soldierCaminando->Height,
				/* scale */ 6
			);

			Timer->Enabled = true;
		};

		private: System::Void TImer_tick(System::Object^ sender, System::EventArgs^ e) {
			if (juegoGestor == nullptr) return;

			juegoGestor->moverSoldierAnimacion(teclaPresionada, pnlSprite->Width, pnlSprite->Height);

			Graphics^ canvas = pnlSprite->CreateGraphics();
			BufferedGraphics^ buffer = BufferedGraphicsManager::Current->Allocate(canvas, pnlSprite->ClientRectangle);
			buffer->Graphics->DrawImage(fondo, 0, 0, pnlSprite->Width, pnlSprite->Height);

			if (juegoGestor->soldierAtacandoExiste()) {
				juegoGestor->dibujarSoldierAtacando(buffer->Graphics, soldierAtacando);
				juegoGestor->actualizarAtaque();
			}
			else { juegoGestor->dibujarSoldier(buffer->Graphics, soldierCaminando); }

			juegoGestor->dibujarSoldier(buffer->Graphics, soldierCaminando);
			buffer->Render(canvas);

			delete canvas;
			delete buffer;
		};

		private: System::Void FrmGame_keyDown(System::Object^ sender, System::Windows::Forms::KeyEventArgs^ e) {
			if (e->KeyCode == Keys::Down || e->KeyCode == Keys::S)	teclaPresionada = Abajo;
			if (e->KeyCode == Keys::Up || e->KeyCode == Keys::W)	teclaPresionada = Arriba;
			if (e->KeyCode == Keys::Left || e->KeyCode == Keys::A)	teclaPresionada = Izquierda;
			if (e->KeyCode == Keys::Right || e->KeyCode == Keys::D) teclaPresionada = Derecha;
			if (e->KeyCode == Keys::Space) juegoGestor->atacarSoldierAnimacion(soldierAtacando->Width, soldierAtacando->Height);
		};

		private: System::Void FrmGame_keyUp(System::Object^ sender, System::Windows::Forms::KeyEventArgs^ e) {
			if (e->KeyCode == Keys::Down || e->KeyCode == Keys::S)	{ if (teclaPresionada == Abajo)		teclaPresionada = Ninguno; }
			if (e->KeyCode == Keys::Up || e->KeyCode == Keys::W)	{ if (teclaPresionada == Arriba)	teclaPresionada = Ninguno; }
			if (e->KeyCode == Keys::Left || e->KeyCode == Keys::A)	{ if (teclaPresionada == Izquierda) teclaPresionada = Ninguno; }
			if (e->KeyCode == Keys::Right || e->KeyCode == Keys::D) { if (teclaPresionada == Derecha)	teclaPresionada = Ninguno; }
		};
	};
};
