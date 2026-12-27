#pragma once
#include <vector>

struct StageCollision
{
	int left;
	int top;
	int right;
	int bottom;
};

class StageData
{
public:
	static const std::vector<StageCollision>& GetCollision(int stageNo);
};