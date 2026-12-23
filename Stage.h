#pragma once
#include "DxLib.h"
#include <vector>

class Stage
{
private:
	// ステージ画像
	int imgStage[5];

	// ステージ画像のサイズ
	int stageWidth[5];
	int stageHeight[5];

	// ステージの通過履歴
	std::vector<int> stageHistory;

	// 現在の履歴位置
	int historyIndex;

	// スクロール位置
	int scrollX;

	// スクロール速度
	const int SCROLL_SPEED = 5;

public:
	Stage();

	void Update(bool moveRight, bool moveLeft);
	void Draw();
	void Release();
};