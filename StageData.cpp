#include "StageData.h"

// ステージ番号に対応した当たり判定を取得
const std::vector<StageCollision>& StageData::GetCollision(int stageNo)
{
	static const std::vector<StageCollision> stage0Collision =
	{
		// 天井
		{ 0, 0, 960, 58 },

		// 地面
		{ 0, 530, 960, 640 }
	};

	switch (stageNo)
	{
	case 0:
		return stage0Collision;

	default:
		static const std::vector<StageCollision> empty;
		return empty;
	}
}