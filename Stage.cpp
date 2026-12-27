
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
    }

    // 最初のステージをランダムで選択
    int firstStage = rand() % 5;

    stageHistory.push_back(firstStage);

    historyIndex = 0;
    scrollX = 0;

    // 次のステージをあらかじめ用意
    PrepareNextStage();
}

// 次のステージを用意する
void Stage::PrepareNextStage()
{
    // 既に次のステージがある場合は何もしない
    if (historyIndex + 1 < (int)stageHistory.size())
    {
        return;
    }

    // 新しいステージをランダムで追加
    int nextStage = rand() % 5;

    stageHistory.push_back(nextStage);
}

// ステージ更新
void Stage::Update(bool moveRight, bool moveLeft)
{
    // A・D同時押し、または未入力なら何もしない
    if (moveRight == moveLeft)
    {
        return;
    }

    // Dキー：右方向へ進む
    if (moveRight)
    {
        scrollX += SCROLL_SPEED;

        // 960px進んだら次のステージへ
        if (scrollX >= 960)
        {
            scrollX -= 960;
            historyIndex++;

            // 次のステージを用意
            PrepareNextStage();
        }
    }

    // Aキー：左方向へ戻る
    else if (moveLeft)
    {
        scrollX -= SCROLL_SPEED;

        // ステージの最初まで戻った場合
        if (scrollX < 0)
        {
            if (historyIndex > 0)
            {
                historyIndex--;
                scrollX += 960;
            }
            else
            {
                // 最初のステージより前には戻れない
                scrollX = 0;
            }
        }
    }
}

// ステージ描画
void Stage::Draw()
{
    int currentStage = stageHistory[historyIndex];

    // 前のステージ
    if (historyIndex > 0)
    {
        int previousStage = stageHistory[historyIndex - 1];

        DrawGraph(
            -960 - scrollX,
            0,
            imgStage[previousStage],
            FALSE
        );
    }

    // 現在のステージ
    DrawGraph(
        -scrollX,
        0,
        imgStage[currentStage],
        FALSE
    );

    // 次のステージ
    if (historyIndex + 1 < (int)stageHistory.size())
    {
        int nextStage = stageHistory[historyIndex + 1];

        DrawGraph(
            960 - scrollX,
            0,
            imgStage[nextStage],
            FALSE
        );
    }
}

// 画像解放
void Stage::Release()
{
    for (int i = 0; i < 5; i++)
    {
        DeleteGraph(imgStage[i]);
    }
}
