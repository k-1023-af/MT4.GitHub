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

	Vector2 p0 = {200.0f, 570.0f};
	Vector2 p1 = {800.0f, 70.0f};
	Vector2 p2 = {1080.0f, 570.0f};

	float t = 0.0f;
	const int kRoadSegments = 100;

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

		Vector2 center = Bezier(p0, p1, p2, t);
		Vector2 derivative = BezierDerivative(p0, p1, p2, t);
		Vector2 direction = 120.0f * NormalizeV2(derivative);
		Vector2 perpendicular = {-direction.y, direction.x};

		//---------------------------------------


	#ifdef USE_IMGUI
		
		ImGui::Begin("Bezier");
		ImGui::SliderFloat("t", &t, 0.0f, 1.0f);
		ImGui::SliderFloat("P1.X", &p1.x, 400.0f, 880.0f);
		ImGui::SliderFloat("P1.Y", &p1.y, 20.0f, 570.0f);
		
		ImGui::Text("B(t): %.3f, %.3f", center.x, center.y);
		ImGui::Text("B'(t): %.3f, %.3f", derivative.x, derivative.y);
		
		ImGui::End();

	#endif

		///
		/// ↑更新処理ここまで
		///

		///
		/// ↓描画処理ここから
		///

		for (int i = 0; i < kRoadSegments; ++i) {
			float t0 = float(i) / kRoadSegments;
			float t1 = float(i + 1) / kRoadSegments;
			Vector2 c0 = Bezier(p0, p1, p2, t0);
			Vector2 c1 = Bezier(p0, p1, p2, t1);
			Novice::DrawLine(int(c0.x), int(c0.y), int(c1.x), int(c1.y), WHITE);
		}

		Novice::DrawEllipse(int(center.x), int(center.y), 10, 10, 0.0f, GREEN, kFillModeSolid);
		Novice::DrawLine(int(center.x), int(center.y), int(center.x + direction.x), int(center.y + direction.y), RED);
		//Novice::DrawEllipse(int(center.x + direction.x), int(center.y + direction.y), 5, 5, 0.0f, BLUE, kFillModeSolid);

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
