#pragma once

#include "../msA/Engine/engine.h"
#include "replay.h"
#include "../msA/Graphics/mesh.h"


enum GoalKeeperChooseResultType
{
	Stay					= 0,
	Half_Strafe				= 1,
	One_Strafe				= 2,
	One_And_Half_Strafe		= 3,
	Two_Strafe				= 4,
	Fly						= 5,
	One_Strafe_And_Fly		= 6,
	Two_Strafe_And_Fly		= 7,
	

};


class shotCalculator 
{

public:


	shotCalculator();

	replayData* mReplayData;
	
	mesh* mBackPanelFrontMesh;
	mesh* mBackPanelBackMesh;
	
	mesh* mSolAgMesh;
	mesh* mSagAgMesh;
	mesh* mArkaAgMesh;
	mesh* mUstAgMesh;
	
	bool mLeftDirek;
	bool mRightDirek;
	bool mUstDirek;
	int mDirek;
	
	int mDefenderTargetIndices[MAXDEFENDERS];
	
	float mAirForceConstant;
	
	void calculateShotScore();
	
	void calculateBallWay();
	
	void calculateNets();
	
	void calculateCross();
	
	void calculateBackPanel();
	
	void calculateGoal();
	
	void calculateTargetPos();
	
	void calculateGoalKeeper(float deltaTime);
	
	void calculateDefenders(float deltaTime, int defIndex);

	// checkList
	bool mAdvertisementCheckFinished;
	bool mSupporterCheckFinished;
	bool mLinePassed;
	bool mTargetHitted;
	bool mGoalKeeperDone;
	bool mReturningTopNets;
	bool mPointRorLDirek;
	bool mPointTopDirek;
	
	
	
	int mTopNetCount;
	int mBackNetCount;
	int mLeftNetCount;
	int mRightNetCount;
	bool fromReverseNets;
	bool fromNets;
	bool fromTopReverseNets;
	bool fromTopNets;
	
	bool mBadTarget;
	
	bool mGoalKeeperSaved;
	bool mGoalKeeperFree;
	bool mGoalKeeperCollided;
	bool mDefenderCollided;
	GoalKeeperChooseResultType mGoalKeeperChooseResult; // kalecinin suta verdigi karar
	int mGoalKeeperActionResult; // kalecinin kacinci aksiyonda oldugunu tutan index
	float mKeeperBallDifX;
	
	int mCurrentIndex;
	int mDirekIndex;

	int mUstAgSurtunmeCount;

};
