#include "ddaSystem.h"

ddaSystem::ddaSystem() {
	chunkTimer_ = 0;
	currentDifficulty_ = 15;
	chunkCount_ = 1;
	revisitCount_ = 0; 
	deviationCount_ = 0;
}

void ddaSystem::UpdateTimer() { chunkTimer_++; }

void ddaSystem::AddRevisit() { revisitCount_++; }

void ddaSystem::AddDeviation() { deviationCount_++; }

// 迷走回数に応じた持ち点の計算
int ddaSystem::CalculateDeviationScore() const {
	if (deviationCount_ <= 10)
		return 5;
	else if (deviationCount_ <= 25) 
		return 4;
	else if (deviationCount_ <= 50) 
		return 3;
	else if (deviationCount_ <= 80)
		return 2;
	else if (deviationCount_ <= 120)
		return 1;
	else
		return 0; // 迷いすぎた場合
}

// 経過フレーム数に応じた持ち点の計算
int ddaSystem::CalculateTimeScore() const {
	if (chunkTimer_ < 800)
		return 5;
	else if (chunkTimer_ < 1200)
		return 4;
	else if (chunkTimer_ < 1600)
		return 3;
	else if (chunkTimer_ < 2400)
		return 2;
	else if (chunkTimer_ < 3000)
		return 1;
	else
		return 0; // 時間がかかりすぎた場合
}

// 同じタイルを踏んだ回数に応じた持ち点の計算
int ddaSystem::CalculateRevisitScore() const {
	if (revisitCount_ == 10)
		return 5;
	else if (revisitCount_ < 25)
		return 4;
	else if (revisitCount_ < 45)
		return 3;
	else if (revisitCount_ < 70)
		return 2;
	else if (revisitCount_ < 100)
		return 1;
	else
		return 0; // タップダンスした場合
}

void ddaSystem::EvaluateDifficulty() {
	// 各5点満点、合計15点満点で評価する
	int timeScore = CalculateTimeScore();
	int revisitScore = CalculateRevisitScore();
	int devScore = CalculateDeviationScore();
	int totalScore = timeScore + revisitScore + devScore;

	// 合計点による難易度の上下
	if (totalScore >= 12) {
		// 12〜15点：早くて迷わず、最短ルートにほぼ乗っている
		currentDifficulty_++;
	} else if (totalScore <= 6) {
		// 0〜6点：時間がかかり、迷走や逸脱が多い
		currentDifficulty_--;
	}
	// 7〜11点の時は「適正難易度」とみなし変動させない

	if (currentDifficulty_ < 1)
		currentDifficulty_ = 1;
	if (currentDifficulty_ > 15)
		currentDifficulty_ = 15;

	chunkCount_++;
	chunkTimer_ = 0;
	revisitCount_ = 0;
	deviationCount_ = 0; // リセットを追加
}

int ddaSystem::GetDifficulty() const { return currentDifficulty_; }
int ddaSystem::GetChunkTimer() const { return chunkTimer_; }
int ddaSystem::GetChunkCount() const { return chunkCount_; }
int ddaSystem::GetRevisitCount() const { return revisitCount_; }
int ddaSystem::GetDeviationCount() const { return deviationCount_; }