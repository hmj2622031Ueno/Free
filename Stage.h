
#pragma once
#include "DxLib.h"
#include <vector>

class Stage
{
private:
    // ステージ画像
    int imgStage[5];

    // ステージの通過履歴
    std::vector<int> stageHistory;

    // 現在の履歴位置
    int historyIndex;

    // 現在のステージ内のスクロール位置
    int scrollX;

    // スクロール速度
    const int SCROLL_SPEED = 5;

    // 次のステージを用意する
    void PrepareNextStage();

public:
    Stage();

    void Update(bool moveRight, bool moveLeft);
    void Draw();
    void Release();
};
