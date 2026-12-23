#include "Stage.h"
#include <cstdlib>
#include <ctime>

// コンストラクタ
Stage::Stage()
{
	// ランダムの初期化
	static bool randomInitialized = false;

	if (!randomInitialized)
	{
		srand((unsigned int)time(NULL));
		randomInitialized = true;
	}

	// ステージ画像の読み込み
	for (int i = 0; i < 5; i++)
	{
		char fileName[64];
		sprintf_s(fileName, "image/Stage%d.png", i);

		imgStage[i] = LoadGraph(fileName);

		// 画像サイズ取得
		GetGraphSize(imgStage[i], &stageWidth[i], &stageHeight[i]);
	}

	// 最初のステージをランダムで選択
	int firstStage = rand() % 5;

	stageHistory.push_back(firstStage);

	historyIndex = 0;
	scrollX = 0;
}

// ステージ更新
void Stage::Update(bool moveRight, bool moveLeft)
{
	// D・A同時押しの場合はなにもしない
	if (moveRight == moveLeft)
	{
		return;
	}

	int currentStage = stageHistory[historyIndex];

	// 現在のステージのスクロール可能範囲
	int maxScroll = stageWidth[currentStage] - 960;

	if (maxScroll < 0)
	{
		maxScroll = 0;
	}

	// Dキー：右方向へ進む
	if (moveRight)
	{
		scrollX += SCROLL_SPEED;

		// ステージの最後まで進んだ場合
		if (scrollX >= maxScroll)
		{
			// 以前通ったステージがある場合
			if (historyIndex < (int)stageHistory.size() - 1)
			{
				historyIndex++;
			}
			else
			{
				// 新しいステージをランダムで追加
				int nextStage = rand() % 5;
				stageHistory.push_back(nextStage);

				historyIndex++;
			}

			scrollX = 0;
		}
	}

	// Aキー：左方向へ戻る
	else if (moveLeft)
	{
		scrollX -= SCROLL_SPEED;

		// ステージの最初まで戻った場合
		if (scrollX < 0)
		{
			// 前のステージがある場合
			if (historyIndex > 0)
			{
				historyIndex--;

				// 前のステージの最後の位置へ移動
				int previousStage = stageHistory[historyIndex];

				scrollX = stageWidth[previousStage] - 960;

				if (scrollX < 0)
				{
					scrollX = 0;
				}
			}
			else
			{
				scrollX = 0;
			}
		}
	}
}

// ステージ描画
void Stage::Draw()
{
	int currentStage = stageHistory[historyIndex];

	DrawGraph(-scrollX, 0, imgStage[currentStage], false);
}

// 画像解放
void Stage::Release()
{
	for (int i = 0; i < 5; i++)
	{
		DeleteGraph(imgStage[i]);
	}
}