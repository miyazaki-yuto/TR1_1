#include "mazeGeneration.h"
#include <Novice.h>
#include <cstdlib>
#include <queue>
#include <vector>

mazeGeneration::mazeGeneration() { Initialize(); }

void mazeGeneration::Initialize() {
	for (int y = 0; y < kMapHeight; ++y) {
		for (int x = 0; x < kMapWidth; ++x) {
			maze[y][x] = 1;
			optimalPath[y][x] = false;
		}
	}
}

void mazeGeneration::GenerateMazeChunk(int cx, int cy, int difficulty) {
	int startX = cx * kChunkSize;
	int startY = cy * kChunkSize;

	for (int y = startY; y < startY + kChunkSize; ++y) {
		for (int x = startX; x < startX + kChunkSize; ++x)
			maze[y][x] = 1;
	}

	int mazeStartX = startX + kMargin;
	int mazeStartY = startY + kMargin;

	for (int y = 0; y < kMazeSize; ++y) {
		for (int x = 0; x < kMazeSize; ++x) {
			if (y == 0 || y == kMazeSize - 1 || x == 0 || x == kMazeSize - 1) {
				maze[mazeStartY + y][mazeStartX + x] = 1;
			} else {
				maze[mazeStartY + y][mazeStartX + x] = 0;
			}
		}
	}

	for (int y = 2; y < kMazeSize - 1; y += 2) {
		for (int x = 2; x < kMazeSize - 1; x += 2) {
			maze[mazeStartY + y][mazeStartX + x] = 1;
			while (true) {
				int direction = rand() % 4;
				if (y > 2 && direction == 0)
					continue;

				int dx = 0, dy = 0;
				if (direction == 0)
					dy = -1;
				if (direction == 1)
					dx = 1;
				if (direction == 2)
					dy = 1;
				if (direction == 3)
					dx = -1;

				if (maze[mazeStartY + y + dy][mazeStartX + x + dx] == 0) {
					maze[mazeStartY + y + dy][mazeStartX + x + dx] = 1;
					break;
				}
			}
		}
	}

	int wallsToBreak = (15 - difficulty) * 100;
	for (int i = 0; i < wallsToBreak; ++i) {
		int rx = 1 + rand() % (kMazeSize - 2);
		int ry = 1 + rand() % (kMazeSize - 2);
		if (maze[mazeStartY + ry][mazeStartX + rx] == 1 && !(rx % 2 == 0 && ry % 2 == 0)) {
			maze[mazeStartY + ry][mazeStartX + rx] = -1;
		}
	}
}

void mazeGeneration::SetDoor(int cx, int cy, int dir, int state) {
	int startX = cx * kChunkSize + kMargin;
	int startY = cy * kChunkSize + kMargin;
	int mid = kMazeSize / 2;

	if (dir == 0) {
		for (int i = 0; i <= kMargin; ++i)
			maze[startY - i][startX + mid] = state;
	}
	if (dir == 1) {
		for (int i = 0; i <= kMargin; ++i)
			maze[startY + kMazeSize - 1 + i][startX + mid] = state;
	}
	if (dir == 2) {
		for (int i = 0; i <= kMargin; ++i)
			maze[startY + mid][startX - i] = state;
	}
	if (dir == 3) {
		for (int i = 0; i <= kMargin; ++i)
			maze[startY + mid][startX + kMazeSize - 1 + i] = state;
	}
}

void mazeGeneration::ShiftMap(int shiftX, int shiftY) {

	std::vector<std::vector<int>> tempMaze(kMapHeight, std::vector<int>(kMapWidth, 1));
	std::vector<std::vector<bool>> tempPath(kMapHeight, std::vector<bool>(kMapWidth, false));

	for (int y = 0; y < kMapHeight; ++y) {
		for (int x = 0; x < kMapWidth; ++x) {
			int srcY = y - shiftY * kChunkSize;
			int srcX = x - shiftX * kChunkSize;
			if (srcX >= 0 && srcX < kMapWidth && srcY >= 0 && srcY < kMapHeight) {
				tempMaze[y][x] = maze[srcY][srcX];
				tempPath[y][x] = optimalPath[srcY][srcX];
			}
		}
	}
	for (int y = 0; y < kMapHeight; ++y) {
		for (int x = 0; x < kMapWidth; ++x) {
			maze[y][x] = tempMaze[y][x];
			optimalPath[y][x] = tempPath[y][x]; 
		}
	}
}
int mazeGeneration::GetCell(int x, int y) const {
	if (x < 0 || x >= kMapWidth || y < 0 || y >= kMapHeight)
		return 1;
	return maze[y][x];
}

void mazeGeneration::Draw(int cameraX, int cameraY, int currentBlockSize, bool isDebugDrawPath) {
	for (int y = 0; y < kMapHeight; ++y) {
		for (int x = 0; x < kMapWidth; ++x) {

			int drawX = x * currentBlockSize - cameraX;
			int drawY = y * currentBlockSize - cameraY;

			// 画面外判定
			if (drawX < -currentBlockSize || drawX > 1280 || drawY < -currentBlockSize || drawY > 720)
				continue;

			if (maze[y][x] == 1) {
				// 壁
				Novice::DrawBox(drawX, drawY, currentBlockSize, currentBlockSize, 0.0f, BLACK, kFillModeSolid);
			} else if (maze[y][x] == -1) {
				// 難易度調整で破壊された壁
				if (isDebugDrawPath) {
					Novice::DrawBox(drawX, drawY, currentBlockSize, currentBlockSize, 0.0f, 0xff15d4ff, kFillModeSolid);
				}
				Novice::DrawBox(drawX, drawY, currentBlockSize, currentBlockSize, 0.0f, WHITE, kFillModeWireFrame);
			} else if (maze[y][x] >= 3) {
				// 2回以上通った道
				if (isDebugDrawPath) {
					Novice::DrawBox(drawX, drawY, currentBlockSize, currentBlockSize, 0.0f, BLUE, kFillModeWireFrame);
				}
				if (!isDebugDrawPath) {
					Novice::DrawBox(drawX, drawY, currentBlockSize, currentBlockSize, 0.0f, WHITE, kFillModeWireFrame);
				}
			} else if (maze[y][x] == 2) {
				// 1度通った道
				if (isDebugDrawPath) {
					Novice::DrawBox(drawX, drawY, currentBlockSize, currentBlockSize, 0.0f, GREEN, kFillModeWireFrame);
				}
				if (!isDebugDrawPath) {
					Novice::DrawBox(drawX, drawY, currentBlockSize, currentBlockSize, 0.0f, WHITE, kFillModeWireFrame);
				}
			} else {
				// 未到達の道
				//if (isDebugDrawPath) {
				Novice::DrawBox(drawX, drawY, currentBlockSize, currentBlockSize, 0.0f, 0xDDDDDDFF, kFillModeWireFrame);
				//}
			}

			//// フラグがONで、かつ最適経路上のマスであれば描画
			//if (isDebugDrawPath && optimalPath[y][x]) {
			// // マスの中央に少し小さめの黄色い四角を描画する
			// int offset = currentBlockSize / 4;
			// int size = currentBlockSize / 2;
			// Novice::DrawBox(drawX + offset, drawY + offset, size, size, 0.0f, 0xFFFF00FF, kFillModeSolid);
		 //}
		}
	}
}
int mazeGeneration::GetVisitCount(int x, int y) const {
	if (x < 0 || x >= kMapWidth || y < 0 || y >= kMapHeight)
		return 0;

	// 2以上なら訪問済み（2=1回、3=2回）
	if (maze[y][x] >= 2) {
		return maze[y][x] - 1;
	}
	return 0;
}

void mazeGeneration::GetDoorPosition(int cx, int cy, int dir, int& outX, int& outY) const {
	int startX = cx * kChunkSize + kMargin;
	int startY = cy * kChunkSize + kMargin;
	int mid = kMazeSize / 2;

	if (dir == 0) {
		outX = startX + mid;
		outY = startY;
	} else if (dir == 1) {
		outX = startX + mid;
		outY = startY + kMazeSize - 1;
	} else if (dir == 2) {
		outX = startX;
		outY = startY + mid;
	} else if (dir == 3) {
		outX = startX + kMazeSize - 1;
		outY = startY + mid;
	}
}

void mazeGeneration::AddVisit(int x, int y) {
	if (x >= 0 && x < kMapWidth && y >= 0 && y < kMapHeight) {
		// 普通の道 または 破壊された壁なら 初回訪問にする
		if (maze[y][x] == 0 || maze[y][x] == -1) {
			maze[y][x] = 2; // 初回訪問
		} else if (maze[y][x] >= 2) {
			maze[y][x]++; // 2回目以降
		}
	}
}

void mazeGeneration::CalculateShortestPath(int startX, int startY, int goalX, int goalY) {
	// 現在の経路をリセット
	for (int y = 0; y < kMapHeight; ++y) {
		for (int x = 0; x < kMapWidth; ++x)
			optimalPath[y][x] = false;
	}

	std::vector<std::vector<std::pair<int, int>>> parent(kMapHeight, std::vector<std::pair<int, int>>(kMapWidth, {-1, -1}));
	std::vector<std::vector<bool>> visited(kMapHeight, std::vector<bool>(kMapWidth, false));
	std::queue<std::pair<int, int>> q;

	q.push({startX, startY});
	visited[startY][startX] = true;

	int dx[] = {0, 0, -1, 1};
	int dy[] = {-1, 1, 0, 0};
	bool found = false;

	while (!q.empty()) {
		auto curr = q.front();
		q.pop();

		if (curr.first == goalX && curr.second == goalY) {
			found = true;
			break;
		}

		for (int i = 0; i < 4; ++i) {
			int nx = curr.first + dx[i];
			int ny = curr.second + dy[i];

			if (nx >= 0 && nx < kMapWidth && ny >= 0 && ny < kMapHeight) {
				if (!visited[ny][nx] && maze[ny][nx] != 1) { // 1は壁
					visited[ny][nx] = true;
					parent[ny][nx] = curr;
					q.push({nx, ny});
				}
			}
		}
	}

	// ゴールからスタートまで親を辿ってフラグを立てる
	if (found) {
		int cx = goalX;
		int cy = goalY;
		while (cx != startX || cy != startY) {
			optimalPath[cy][cx] = true;
			auto p = parent[cy][cx];
			cx = p.first;
			cy = p.second;
		}
		optimalPath[startY][startX] = true;
	}
}

bool mazeGeneration::IsOnOptimalPath(int x, int y) const {
	if (x < 0 || x >= kMapWidth || y < 0 || y >= kMapHeight)
		return false;

	// 指定されたマスが最短ルート上にあるかだけを返す
	return optimalPath[y][x];
}