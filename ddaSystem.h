#pragma once

class ddaSystem {
public:
	ddaSystem();

	void UpdateTimer();		       // 経過フレームの加算
	void AddRevisit();             // 同じタイルを踏んだ回数を加算
	void EvaluateDifficulty();     // 難易度の再計算
	void AddDeviation();	       // 迷走回数の加算

	// ゲッター
	int GetDifficulty() const;     // 難易度の取得
	int GetChunkTimer() const;     // チャンク内での経過フレームの取得
	int GetChunkCount() const;	   // チャンク数を取得
	int GetRevisitCount() const;   // 同じタイルを踏んだ回数の取得
	int GetDeviationCount() const; // 迷走回数の取得

	// 各評価点の取得
	int CalculateTimeScore() const;      // 時間経過の評価点の計算
	int CalculateRevisitScore() const;   // 同じタイルを踏んだ評価の計算
	int CalculateDeviationScore() const; // 迷走の評価の計算

private:
	int chunkTimer_;        // チャンク内での経過フレーム
	int currentDifficulty_; // 現在の難易度
	int chunkCount_;		   // プレイヤーが進んだチャンク数
	int revisitCount_;	   // プレイヤーが同じタイルを踏んだ回数
	int deviationCount_;    // 迷走回数
};