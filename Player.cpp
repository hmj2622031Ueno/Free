#include "Player.h"

// コンストラクタ
Player::Player()
{
	// 白色を透明色に設定
	SetTransColor(255, 255, 255);

	// 画像読み込み
	imgMove[0] = LoadGraph("image/Move0.png");
	imgMove[1] = LoadGraph("image/Move1.png");
	imgMove[2] = LoadGraph("image/Move2.png");
	imgMove[3] = LoadGraph("image/Move3.png");
	imgMove[4] = LoadGraph("image/Move4.png");
	imgMove[5] = LoadGraph("image/Move5.png");

	// 初期設定
	playerX = 100; 
	playerY = 300;
	playerRight = true;

	animeFrame = 0;
	animeCount = 0;
}

// プレイヤー更新
void Player::Update()
{
	bool moveRight = CheckHitKey(KEY_INPUT_D);
	bool moveLeft = CheckHitKey(KEY_INPUT_A);

	// 右向き
	if (moveRight && !moveLeft)
	{
		playerRight = true;
	}
	// 左向き
	else if (moveLeft && !moveRight)
	{
		playerRight = false;
	}

	// アニメーション
	if (moveRight != moveLeft)
	{
		animeCount++;

		if (animeCount >= ANIME_SPEED)
		{
			animeCount = 0;
			animeFrame++;

			if (animeFrame >= 6)
			{
				animeFrame = 1;
			}
		}
	}
	else
	{
		animeFrame = 0;
		animeCount = 0;
	}
}

// プレイヤー描画
void Player::Draw()
{
	if (playerRight)
	{
		DrawGraph(playerX, playerY, imgMove[animeFrame], true);
	}
	else
	{
		DrawTurnGraph(playerX, playerY, imgMove[animeFrame], true);
	}
}