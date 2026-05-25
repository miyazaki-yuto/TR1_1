#pragma once

// --- 迷路の定数 ---
const int kMazeSize = 31;
const int kMargin = 3;
const int kChunkSize = kMazeSize + kMargin * 2; // 37マス
const int kMapWidth = kChunkSize * 3;           // 111マス
const int kMapHeight = kChunkSize * 3;          // 111マス
const int kBlockSize = 24;

class mazeGeneration {
public:
	mazeGeneration();

	void Initialize();
	void GenerateMazeChunk(int cx, int cy, int difficulty);
	void SetDoor(int cx, int cy, int dir, int state);

	void ShiftMap(int shiftX, int shiftY);

	int GetCell(int x, int y) const;
	int GetVisitCount(int x, int y) const;
	void GetDoorPosition(int cx, int cy, int dir, int& outX, int& outY) const;

	void AddVisit(int x, int y);
	void CalculateShortestPath(int startX, int startY, int goalX, int goalY);
	bool IsOnOptimalPath(int x, int y) const;

	void Draw(int cameraX, int cameraY, int currentBlockSize, bool isDebugDrawPath = false);

private:
	// 1:壁, 0:未訪問の道, 2:1回訪問, 3:2回訪問
	int maze[kMapHeight][kMapWidth];
	bool optimalPath[kMapHeight][kMapWidth]; // 最短経路フラグ
};