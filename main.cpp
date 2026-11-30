#include <Novice.h>
#include "Function.h"
#include "ImGui.h"

const char kWindowTitle[] = "LE2C_25_ファルコン_エブラハム";

// Windowsアプリでのエントリーポイント(main関数)
int WINAPI WinMain(_In_ HINSTANCE, _In_opt_ HINSTANCE, _In_ LPSTR, _In_ int) {

	// ライブラリの初期化
	Novice::Initialize(kWindowTitle, 1280, 720);

	// キー入力結果を受け取る箱
	char keys[256] = {0};
	char preKeys[256] = {0};

	//--------------------------------------
	
	const float kBodyHalfLength = 0.15f; // m
	const float radius = 10.0f; // px
	const float scale = 240.0f;
	const int kDivisions = 200;

	Vector2 position = {0.0f, 0.0f};
	
	const Vector2 kOriginPos = {400.0f, 640.0f};

	//---------------------------------------

	// ウィンドウの×ボタンが押されるまでループ
	while (Novice::ProcessMessage() == 0) {
		// フレームの開始
		Novice::BeginFrame();

		// キー入力を受け取る
		memcpy(preKeys, keys, 256);
		Novice::GetHitKeyStateAll(keys);

		///
		/// ↓更新処理ここから
		///
		
		//---------------------------------------
		
		if (keys[DIK_A]) {
			// minus m/s
			position.x -= deltaTime;
		}
		if (keys[DIK_D]) {
			// plus m/s
			position.x += deltaTime;
		}

		position.x = std::clamp(position.x, 0.0f, 2.0f);
		position.y = f(position.x);

		float slope = fPrime(position.x);
		Vector2 forward = NormalizeV2({1.0f, slope});

		// Two wheel world position
		Vector2 back = {position.x - forward.x * kBodyHalfLength, position.y - forward.y * kBodyHalfLength};
		Vector2 front = {position.x + forward.x * kBodyHalfLength, position.y + forward.y * kBodyHalfLength};

		// Two wheel screen position
		Vector2 screenBack = ToScreen(kOriginPos, back, scale);
		Vector2 screenFront = ToScreen(kOriginPos, front, scale);

		// ground coordinates for Line
		Vector2 groundStart = ToScreen(kOriginPos, {-1.0f, 0.0f}, scale);
		Vector2 groundEnd = ToScreen(kOriginPos, {3.0f, 0.0f}, scale);

		Vector2 endPointA = ToScreen(kOriginPos, {f(2), f(0)}, scale);
		Vector2 endPointB = ToScreen(kOriginPos, {f(2), f(2)}, scale);

		//---------------------------------------


	#ifdef USE_IMGUI
		
		ImGui::Begin("Jump Ramp");
		ImGui::Text("A / D : Move");
		//ImGui::SliderFloat("Speed", &speed, 0.0f, 10.0f);
		
		ImGui::Text("X Pos: %.3f", position.x);
		ImGui::Text("f'(x): %.3f", slope);
		ImGui::Text("Forward: (%.3f, %.3f)", forward.x, forward.y);
		
		ImGui::End();

	#endif

		///
		/// ↑更新処理ここまで
		///

		///
		/// ↓描画処理ここから
		///



		// Draw the ground (y = 0) + green End Line
		Novice::DrawLine(int(groundStart.x), int(groundStart.y), int(groundEnd.x), int(groundEnd.y), WHITE);
		Novice::DrawLine(int(endPointA.x), int(endPointA.y), int(endPointB.x), int(endPointB.y), GREEN);

		// Draw the ramp (0 <= x <= 2, divided into 200 segments)
		for (int i = 0; i < kDivisions; ++i) {
			float x0 = 2.0f * (float(i) / kDivisions);
			float x1 = 2.0f * (float(i + 1) / kDivisions);

			Vector2 p0 = ToScreen(kOriginPos, {x0, f(x0)}, scale);
			Vector2 p1 = ToScreen(kOriginPos, {x1, f(x1)}, scale);

			Novice::DrawLine(int(p0.x), int(p0.y), int(p1.x), int(p1.y), WHITE);
		}

		// Body line
		Novice::DrawLine(int(screenBack.x), int(screenBack.y), int(screenFront.x), int(screenFront.y), RED);

		// Wheels
		Novice::DrawEllipse(int(screenBack.x), int(screenBack.y), int(radius), int(radius), 0.0f, BLUE, kFillModeSolid);
		Novice::DrawEllipse(int(screenFront.x), int(screenFront.y), int(radius), int(radius), 0.0f, BLUE, kFillModeSolid);


		///
		/// ↑描画処理ここまで
		///

		// フレームの終了
		Novice::EndFrame();

		// ESCキーが押されたらループを抜ける
		if (preKeys[DIK_ESCAPE] == 0 && keys[DIK_ESCAPE] != 0) {
			break;
		}
	}

	// ライブラリの終了
	Novice::Finalize();
	return 0;
}
