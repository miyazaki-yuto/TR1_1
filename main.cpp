#include <Novice.h>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include "mazeGeneration.h"
#include "ddaSystem.h"

const char kWindowTitle[] = "学籍番号";

const int kWindowWidth = 1280;
const int kWindowHeight = 720;

// Windowsアプリでのエントリーポイント(main関数)
int WINAPI WinMain(_In_ HINSTANCE, _In_opt_ HINSTANCE, _In_ LPSTR, _In_ int) {

	srand((unsigned int)time(nullptr));

	// ライブラリの初期化
	Novice::Initialize(kWindowTitle, 1280, 720);

	// キー入力結果を受け取る箱
	char keys[256] = {0};
	char preKeys[256] = {0};

	// クラスのインスタンス生成
	mazeGeneration* pMazeObj = new mazeGeneration();
	mazeGeneration& mazeObj = *pMazeObj;
	ddaSystem dda;

	// --- プレイヤー用変数 ---
	int playerX = kChunkSize * 1 + kChunkSize / 2;
	int playerY = kChunkSize * 1 + kChunkSize / 2;
	int prevPlayerX = playerX; // 直前のX座標
	int prevPlayerY = playerY; // 直前のY座標
	int pushTimer = 0;
	int exitDir = 3;
	float zoom = 1.0f;
	bool isDebugDrawPath = false;

	/// --- AFKタイマー用変数 ---
	int idleTimer = 0;
	const int kAfkThreshold = 300;

	// 最短距離の計算
	int currentGoalX, currentGoalY;
	mazeObj.GetDoorPosition(1, 1, exitDir, currentGoalX, currentGoalY);
	mazeObj.CalculateShortestPath(playerX, playerY, currentGoalX, currentGoalY);

	// 初期迷路の生成
	mazeObj.GenerateMazeChunk(1, 1, dda.GetDifficulty());
	mazeObj.GenerateMazeChunk(2, 1, dda.GetDifficulty());
	mazeObj.SetDoor(1, 1, 3, 0);
	mazeObj.SetDoor(2, 1, 2, 0);

	mazeObj.AddVisit(playerX, playerY);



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
		
		// 移動キーが押されているかチェック
		bool hasInput = false;
		if (keys[DIK_UP] || keys[DIK_W] || keys[DIK_DOWN] || keys[DIK_S] || keys[DIK_LEFT] || keys[DIK_A] || keys[DIK_RIGHT] || keys[DIK_D]) {
			hasInput = true;
		}

		// 入力があればアイドルタイマーをリセット、なければ加算
		if (hasInput) {
			idleTimer = 0;
		} else {
			idleTimer++;
		}

		bool isAfk = (idleTimer > kAfkThreshold);

		// AFK状態でなければDDAタイマーを進める
		if (!isAfk) {
			dda.UpdateTimer();
		}

		int nextX = playerX;
		int nextY = playerY;
		pushTimer++;

		// プレイヤーの移動処理
		if (pushTimer > 5) {
			if (keys[DIK_UP] || keys[DIK_W]) {
				nextY--;
				pushTimer = 0;
			}
			if (keys[DIK_DOWN] || keys[DIK_S]) {
				nextY++;
				pushTimer = 0;
			}
			if (keys[DIK_LEFT] || keys[DIK_A]) {
				nextX--;
				pushTimer = 0;
			}
			if (keys[DIK_RIGHT] || keys[DIK_D]) {
				nextX++;
				pushTimer = 0;
			}
		}

		if (preKeys[DIK_SPACE] == 0 && keys[DIK_SPACE] != 0) {
			isDebugDrawPath = !isDebugDrawPath;
		}
	
		if (mazeObj.GetCell(nextX, nextY) != 1) {
			// 実際に移動が発生した場合
			if (playerX != nextX || playerY != nextY) {

				// 移動先が、現在の位置から算出した最短ルート上に「ない」＝間違った方向へ進んだ
				if (!mazeObj.IsOnOptimalPath(nextX, nextY)) {
					dda.AddDeviation();
				}

				// 移動先の訪問回数をチェック
				int visits = mazeObj.GetVisitCount(nextX, nextY);
				if (visits >= 1 && (nextX != prevPlayerX || nextY != prevPlayerY)) {
					dda.AddRevisit();
				}

				// 訪問記録を更新
				mazeObj.AddVisit(nextX, nextY);

				// 現在の座標を「直前の座標」として保存
				prevPlayerX = playerX;
				prevPlayerY = playerY;

				// プレイヤーの座標を更新
				playerX = nextX;
				playerY = nextY;

				// 一歩動いたので、新しい現在地からゴールへの最短ルートを即座に再計算
				mazeObj.CalculateShortestPath(playerX, playerY, currentGoalX, currentGoalY);
			}
		}

		// --- シフト判定 ---
		int shiftX = 0;
		int shiftY = 0;
		bool chunkChanged = false;

		if (playerX >= kChunkSize * 2 + kMargin + 1) {
			shiftX = -1;
			chunkChanged = true;
		} else if (playerX <= kChunkSize - kMargin - 2) {
			shiftX = 1;
			chunkChanged = true;
		} else if (playerY >= kChunkSize * 2 + kMargin + 1) {
			shiftY = -1;
			chunkChanged = true;
		} else if (playerY <= kChunkSize - kMargin - 2) {
			shiftY = 1;
			chunkChanged = true;
		}

		// 新しいチャンクに入った時の処理
		if (chunkChanged) {
			mazeObj.ShiftMap(shiftX, shiftY);
			playerX += shiftX * kChunkSize;
			playerY += shiftY * kChunkSize;

			prevPlayerX = playerX;
			prevPlayerY = playerY;

			int enteredFromDir = -1;
			if (shiftX == -1)
				enteredFromDir = 2;
			else if (shiftX == 1)
				enteredFromDir = 3;
			else if (shiftY == -1)
				enteredFromDir = 0;
			else if (shiftY == 1)
				enteredFromDir = 1;

			mazeObj.SetDoor(1, 1, enteredFromDir, 1);

			int newExitDir;
			do {
				newExitDir = rand() % 4;
			} while (newExitDir == enteredFromDir);
			exitDir = newExitDir;

			int nextCx = 1, nextCy = 1;
			if (exitDir == 0)
				nextCy = 0;
			else if (exitDir == 1)
				nextCy = 2;
			else if (exitDir == 2)
				nextCx = 0;
			else if (exitDir == 3)
				nextCx = 2;

			mazeObj.GenerateMazeChunk(nextCx, nextCy, dda.GetDifficulty());
			mazeObj.SetDoor(1, 1, exitDir, 0);

			int nextEntranceDir = -1;
			if (exitDir == 0)
				nextEntranceDir = 1;
			else if (exitDir == 1)
				nextEntranceDir = 0;
			else if (exitDir == 2)
				nextEntranceDir = 3;
			else if (exitDir == 3)
				nextEntranceDir = 2;
			mazeObj.SetDoor(nextCx, nextCy, nextEntranceDir, 0);


			// 新しい出口の座標を取得して、現在位置からの最短ルートを再計算する
			mazeObj.GetDoorPosition(1, 1, exitDir, currentGoalX, currentGoalY);
			mazeObj.CalculateShortestPath(playerX, playerY, currentGoalX, currentGoalY);

			// 難易度の更新
			dda.EvaluateDifficulty();
		}

			// マウスホイールによるズーム処理
		int wheel = Novice::GetWheel();
		if (wheel > 0) {
			zoom += 0.1f; // 上にスクロールでズームイン
		} else if (wheel < 0) {
			zoom -= 0.1f; // 下にスクロールでズームアウト
		}

		// ズームしすぎないように制限をかける
		if (zoom < 0.2f)
			zoom = 0.2f;
		if (zoom > 5.0f)
			zoom = 5.0f;

		// 現在のブロックサイズを計算
		int currentBlockSize = static_cast<int>(kBlockSize * zoom);


		///
		/// ↑更新処理ここまで
		///

		///
		/// ↓描画処理ここから
		///
		int cameraX = playerX * currentBlockSize - kWindowWidth / 2;
		int cameraY = playerY * currentBlockSize - kWindowHeight / 2;

		// 迷路の描画
		mazeObj.Draw(cameraX, cameraY, currentBlockSize, isDebugDrawPath);

		// プレイヤーの描画
		Novice::DrawBox(playerX * currentBlockSize - cameraX, playerY * currentBlockSize - cameraY, currentBlockSize, currentBlockSize, 0.0f, RED, kFillModeSolid); // ★変更

		// UIの描画
		int tScore = dda.CalculateTimeScore();
		int rScore = dda.CalculateRevisitScore();
		int dScore = dda.CalculateDeviationScore();

		if (isAfk) {
			// 画面全体を半透明の黒で塗りつぶす
			Novice::DrawBox(0, 0, kWindowWidth, kWindowHeight, 0.0f, BLACK, kFillModeSolid);
			Novice::ScreenPrintf(kWindowWidth / 2 - 150, kWindowHeight / 2, "--- AFK MODE ---");
			Novice::ScreenPrintf(kWindowWidth / 2 - 150, kWindowHeight / 2 + 20, "Press any move key to resume.");
		}

		Novice::ScreenPrintf(10, 10, "Debug Path [SPACE] : %s", isDebugDrawPath ? "ON" : "OFF");

		Novice::ScreenPrintf(10, kWindowHeight - 140, "Deviation Count: %d", dda.GetDeviationCount());
		Novice::ScreenPrintf(10, kWindowHeight - 120, "Revisit Count: %d", dda.GetRevisitCount());
		Novice::ScreenPrintf(10, kWindowHeight - 100, "Score: Time(%d)+Route(%d)+Dev(%d) = Total(%d/15)", tScore, rScore, dScore, tScore + rScore + dScore);
		Novice::ScreenPrintf(10, kWindowHeight - 60, "Chunk: %d", dda.GetChunkCount());
		Novice::ScreenPrintf(10, kWindowHeight - 40, "Difficulty: %d / 10", dda.GetDifficulty());
		Novice::ScreenPrintf(10, kWindowHeight - 20, "Time: %d frames", dda.GetChunkTimer());
		//Novice::ScreenPrintf(10, kWindowHeight - 20, "Time: %d frames",idleTimer );
		/// ↑描画処理ここまで
		///

		// フレームの終了
		Novice::EndFrame();

		// ESCキーが押されたらループを抜ける
		if (preKeys[DIK_ESCAPE] == 0 && keys[DIK_ESCAPE] != 0) {
			break;
		}
	}

	delete pMazeObj;

	// ライブラリの終了
	Novice::Finalize();
	return 0;
}
