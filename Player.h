#pragma once
#include "DxLib.h"

class Player
{
private:
	// プレイヤー画像
	int imgMove[6];

	// プレイヤー座標
	int playerX;
	int playerY;

	// プレイヤーの向き
	bool playerRight;

	// アニメーション設定
	int animeFrame;
	int animeCount;
	const int ANIME_SPEED = 8;

public:
	Player();

	void Update();
	void Draw();
};