#include "soccerField.h"
#include "../msA/Graphics/modelLoader.h"
#include "footballCraftApp.h"
#include "shotCalculator.h"
#include "../msA/Graphics/animationSet.h"
#include "../msA/Physics/collisionTester.h"


int sezgi = 100; // kaleciye ve defansa biz topa vurmadan 1 saniye once tahmin yetenegi vermek icin

float agdepth = 1.95f;

int gReplayLenght = 650;

shotCalculator::shotCalculator()
{
	mReplayData = new replayData();

	mAirForceConstant = 0.72f * 1.255f * 0.5f * 0.29f;
	mAirForceConstant = 0.131022f;
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);


	
	float panelminx = -41.0f;
	float panelmaxx = 41.0f;
	float panelminy = -0.2f;
	float panelmaxy = 1.05f;
	float panelminz = 58.8f;
	float panelmaxz = 61.35f;
	float panelmiddlez = (panelminz + panelmaxz) / 2;
	{

		mBackPanelFrontMesh = new mesh();
		GLfloat* vertices = new GLfloat[8 * 6];

		vertices[0] = panelmaxx;
		vertices[1] = panelminy;
		vertices[2] = panelminz;

		vertices[8] = panelminx;
		vertices[9] = panelminy;
		vertices[10] = panelminz;

		vertices[16] = panelmaxx;
		vertices[17] = panelmaxy;
		vertices[18] = panelmiddlez;

		vertices[24] = panelmaxx;
		vertices[25] = panelmaxy;
		vertices[26] = panelmiddlez;

		vertices[32] = panelminx;
		vertices[33] = panelminy;
		vertices[34] = panelminz;

		vertices[40] = panelminx;
		vertices[41] = panelmaxy;
		vertices[42] = panelmiddlez;

		mBackPanelFrontMesh->mVertices = vertices;

		mBackPanelFrontMesh->setNumberOfVertices(6);
	}

	{

		mBackPanelBackMesh = new mesh();
		GLfloat* vertices = new GLfloat[8 * 6];

		vertices[0] = panelmaxx;
		vertices[1] = panelminy;
		vertices[2] = panelmaxz;

		vertices[8] = panelminx;
		vertices[9] = panelminy;
		vertices[10] = panelmaxz;

		vertices[16] = panelmaxx;
		vertices[17] = panelmaxy;
		vertices[18] = panelmiddlez;

		vertices[24] = panelmaxx;
		vertices[25] = panelmaxy;
		vertices[26] = panelmiddlez;

		vertices[32] = panelminx;
		vertices[33] = panelminy;
		vertices[34] = panelmaxz;

		vertices[40] = panelminx;
		vertices[41] = panelmaxy;
		vertices[42] = panelmiddlez;

		mBackPanelBackMesh->mVertices = vertices;

		mBackPanelBackMesh->setNumberOfVertices(6);
	}

	{

		mSolAgMesh = new mesh();
		GLfloat* vertices = new GLfloat[8 * 6];

		vertices[0] = -app->mSoccerField->mSoccerGoalWidth / 2.0f - app->mSoccerField->mGoalDirekRadius - app->mBall->mRadius;
		vertices[1] = 0.0f;
		vertices[2] = (app->mSoccerField->mSoccerFieldLenght / 2.0f) + app->mSoccerField->mGoalDirekRadius * 2.0f;

		vertices[8] = -app->mSoccerField->mSoccerGoalWidth / 2.0f - app->mSoccerField->mGoalDirekRadius - app->mBall->mRadius;
		vertices[9] = 0.0f;
		vertices[10] = (app->mSoccerField->mSoccerFieldLenght / 2.0f) + agdepth;

		vertices[16] = -app->mSoccerField->mSoccerGoalWidth / 2.0f - app->mSoccerField->mGoalDirekRadius - app->mBall->mRadius;
		vertices[17] = app->mSoccerField->mSoccerGoalHeight + app->mSoccerField->mGoalDirekRadius + app->mBall->mRadius;
		vertices[18] = (app->mSoccerField->mSoccerFieldLenght / 2.0f) + app->mSoccerField->mGoalDirekRadius * 2.0f;

		vertices[24] = -app->mSoccerField->mSoccerGoalWidth / 2.0f - app->mSoccerField->mGoalDirekRadius - app->mBall->mRadius;
		vertices[25] = app->mSoccerField->mSoccerGoalHeight + app->mSoccerField->mGoalDirekRadius + app->mBall->mRadius;
		vertices[26] = (app->mSoccerField->mSoccerFieldLenght / 2.0f) + app->mSoccerField->mGoalDirekRadius * 2.0f;

		vertices[32] = -app->mSoccerField->mSoccerGoalWidth / 2.0f - app->mSoccerField->mGoalDirekRadius - app->mBall->mRadius;
		vertices[33] = 0.0f;
		vertices[34] = (app->mSoccerField->mSoccerFieldLenght / 2.0f) + agdepth;

		vertices[40] = -app->mSoccerField->mSoccerGoalWidth / 2.0f - app->mSoccerField->mGoalDirekRadius - app->mBall->mRadius;
		vertices[41] = app->mSoccerField->mSoccerGoalHeight + app->mSoccerField->mGoalDirekRadius + app->mBall->mRadius;
		vertices[42] = (app->mSoccerField->mSoccerFieldLenght / 2.0f) + agdepth;




		mSolAgMesh->mVertices = vertices;

		mSolAgMesh->setNumberOfVertices(6);
	}

	{

		mSagAgMesh = new mesh();
		GLfloat* vertices = new GLfloat[8 * 6];

		vertices[0] = app->mSoccerField->mSoccerGoalWidth / 2.0f + app->mSoccerField->mGoalDirekRadius + app->mBall->mRadius;
		vertices[1] = 0.0f;
		vertices[2] = (app->mSoccerField->mSoccerFieldLenght / 2.0f)  + app->mSoccerField->mGoalDirekRadius * 2.0f;

		vertices[8] = app->mSoccerField->mSoccerGoalWidth / 2.0f + app->mSoccerField->mGoalDirekRadius + app->mBall->mRadius;
		vertices[9] = 0.0f;
		vertices[10] = (app->mSoccerField->mSoccerFieldLenght / 2.0f) + agdepth;

		vertices[16] = app->mSoccerField->mSoccerGoalWidth / 2.0f + app->mSoccerField->mGoalDirekRadius + app->mBall->mRadius;
		vertices[17] = app->mSoccerField->mSoccerGoalHeight + app->mSoccerField->mGoalDirekRadius + app->mBall->mRadius;
		vertices[18] = (app->mSoccerField->mSoccerFieldLenght / 2.0f) + app->mSoccerField->mGoalDirekRadius * 2.0f;

		vertices[24] = app->mSoccerField->mSoccerGoalWidth / 2.0f + app->mSoccerField->mGoalDirekRadius + app->mBall->mRadius;
		vertices[25] = app->mSoccerField->mSoccerGoalHeight + app->mSoccerField->mGoalDirekRadius + app->mBall->mRadius;
		vertices[26] = (app->mSoccerField->mSoccerFieldLenght / 2.0f)  + app->mSoccerField->mGoalDirekRadius * 2.0f;

		vertices[32] = app->mSoccerField->mSoccerGoalWidth / 2.0f + app->mSoccerField->mGoalDirekRadius + app->mBall->mRadius;
		vertices[33] = 0.0f;
		vertices[34] = (app->mSoccerField->mSoccerFieldLenght / 2.0f) + agdepth;

		vertices[40] = app->mSoccerField->mSoccerGoalWidth / 2.0f + app->mSoccerField->mGoalDirekRadius + app->mBall->mRadius;
		vertices[41] = app->mSoccerField->mSoccerGoalHeight + app->mSoccerField->mGoalDirekRadius + app->mBall->mRadius;
		vertices[42] = (app->mSoccerField->mSoccerFieldLenght / 2.0f) + agdepth;

		mSagAgMesh->mVertices = vertices;

		mSagAgMesh->setNumberOfVertices(6);
	}


	{

		mArkaAgMesh = new mesh();
		GLfloat* vertices = new GLfloat[8 * 6];

		vertices[0] = app->mSoccerField->mSoccerGoalWidth / 2.0f + app->mSoccerField->mGoalDirekRadius + app->mBall->mRadius;
		vertices[1] = 0.0f;
		vertices[2] = (app->mSoccerField->mSoccerFieldLenght / 2.0f) + agdepth;

		vertices[8] = -app->mSoccerField->mSoccerGoalWidth / 2.0f - app->mSoccerField->mGoalDirekRadius - app->mBall->mRadius;
		vertices[9] = 0.0f;
		vertices[10] = (app->mSoccerField->mSoccerFieldLenght / 2.0f) + agdepth;

		vertices[16] = app->mSoccerField->mSoccerGoalWidth / 2.0f + app->mSoccerField->mGoalDirekRadius + app->mBall->mRadius;
		vertices[17] = app->mSoccerField->mSoccerGoalHeight + app->mSoccerField->mGoalDirekRadius + app->mBall->mRadius;
		vertices[18] = (app->mSoccerField->mSoccerFieldLenght / 2.0f) + agdepth;

		vertices[24] = app->mSoccerField->mSoccerGoalWidth / 2.0f + app->mSoccerField->mGoalDirekRadius + app->mBall->mRadius;
		vertices[25] = app->mSoccerField->mSoccerGoalHeight + app->mSoccerField->mGoalDirekRadius + app->mBall->mRadius;
		vertices[26] = (app->mSoccerField->mSoccerFieldLenght / 2.0f) + agdepth;

		vertices[32] = -app->mSoccerField->mSoccerGoalWidth / 2.0f - app->mSoccerField->mGoalDirekRadius - app->mBall->mRadius;
		vertices[33] = 0.0f;
		vertices[34] = (app->mSoccerField->mSoccerFieldLenght / 2.0f) + agdepth;

		vertices[40] = -app->mSoccerField->mSoccerGoalWidth / 2.0f - app->mSoccerField->mGoalDirekRadius - app->mBall->mRadius;
		vertices[41] = app->mSoccerField->mSoccerGoalHeight + app->mSoccerField->mGoalDirekRadius + app->mBall->mRadius;
		vertices[42] = (app->mSoccerField->mSoccerFieldLenght / 2.0f) + agdepth;

		mArkaAgMesh->mVertices = vertices;

		mArkaAgMesh->setNumberOfVertices(6);
	}


	{

		mUstAgMesh = new mesh();
		GLfloat* vertices = new GLfloat[8 * 6];

		vertices[0] = app->mSoccerField->mSoccerGoalWidth / 2.0f + app->mSoccerField->mGoalDirekRadius + app->mBall->mRadius;
		vertices[1] = app->mSoccerField->mSoccerGoalHeight + app->mSoccerField->mGoalDirekRadius + app->mBall->mRadius;
		vertices[2] = (app->mSoccerField->mSoccerFieldLenght / 2.0f)  + app->mSoccerField->mGoalDirekRadius * 2.0f;

		vertices[8] = app->mSoccerField->mSoccerGoalWidth / 2.0f + app->mSoccerField->mGoalDirekRadius + app->mBall->mRadius;
		vertices[9] = app->mSoccerField->mSoccerGoalHeight + app->mSoccerField->mGoalDirekRadius + app->mBall->mRadius;
		vertices[10] = (app->mSoccerField->mSoccerFieldLenght / 2.0f) + agdepth;

		vertices[16] = -app->mSoccerField->mSoccerGoalWidth / 2.0f - app->mSoccerField->mGoalDirekRadius - app->mBall->mRadius;
		vertices[17] = app->mSoccerField->mSoccerGoalHeight + app->mSoccerField->mGoalDirekRadius + app->mBall->mRadius;
		vertices[18] = (app->mSoccerField->mSoccerFieldLenght / 2.0f)  + app->mSoccerField->mGoalDirekRadius * 2.0f;

		vertices[24] = -app->mSoccerField->mSoccerGoalWidth / 2.0f - app->mSoccerField->mGoalDirekRadius - app->mBall->mRadius;
		vertices[25] = app->mSoccerField->mSoccerGoalHeight + app->mSoccerField->mGoalDirekRadius + app->mBall->mRadius;
		vertices[26] = (app->mSoccerField->mSoccerFieldLenght / 2.0f) + app->mSoccerField->mGoalDirekRadius * 2.0f;

		vertices[32] = app->mSoccerField->mSoccerGoalWidth / 2.0f + app->mSoccerField->mGoalDirekRadius + app->mBall->mRadius;
		vertices[33] = app->mSoccerField->mSoccerGoalHeight + app->mSoccerField->mGoalDirekRadius + app->mBall->mRadius;
		vertices[34] = (app->mSoccerField->mSoccerFieldLenght / 2.0f) + agdepth;

		vertices[40] = -app->mSoccerField->mSoccerGoalWidth / 2.0f - app->mSoccerField->mGoalDirekRadius - app->mBall->mRadius;
		vertices[41] = app->mSoccerField->mSoccerGoalHeight + app->mSoccerField->mGoalDirekRadius + app->mBall->mRadius;
		vertices[42] = (app->mSoccerField->mSoccerFieldLenght / 2.0f) + agdepth;

		mUstAgMesh->mVertices = vertices;

		mUstAgMesh->setNumberOfVertices(6);
	}








}

void shotCalculator::calculateGoalKeeper(float deltaTime)
{

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);

	float lastIndex = mReplayData->mGoalKeeperAnimationIdList.size() - 1;
	int lastAnimationId =  mReplayData->mGoalKeeperAnimationIdList[lastIndex];
	float lastAnimationTime =  mReplayData->mGoalKeeperAnimationTimeList[lastIndex];
	vec3 lastPos =  mReplayData->mGoalKeeperPosList[lastIndex];

	animationSet* anSetPre = app->mPlayerGraphics->mGoalKeeperPhyModel->getAnimation(lastAnimationId);

	float emptyTime = lastAnimationTime + deltaTime * 30.0f * app->mPlayerGraphics->mGoalKeeperPhyModel->mAnimationSpeed * app->mGoalKeeper->mSpeed;
	if (anSetPre != NULL)
	{
		if (emptyTime >= anSetPre->getNumberOfFrames() - 1)
		{
			emptyTime = anSetPre->getNumberOfFrames() - 1.001f;			
			if(emptyTime < 0.0f || lastAnimationId == GoalKeeperIdle1)
			{
				emptyTime = 0.0f;
			}
		}
	}


	float ray = (float)(mReplayData->mTargetIndex + sezgi)* 0.01f - (float)lastIndex * 0.01f;

	if(ray < 0.0f)
		ray = 0.0f;

	float yeroff = 0.0f;
	if (mReplayData->mTargetPos.y <= 0.55 * app->mGoalKeeper->mSize) // yerden kurtaris sansini artir
	{
		yeroff = 0.25 / app->mGoalKeeper->mSpeed;
		if (app->mMaxDecisionWaitTime - yeroff < 0.0f)
		{
			yeroff = app->mMaxDecisionWaitTime;
		}
	}

	bool waitOK = false;
	if ((float)lastIndex * 0.01f > app->mMaxDecisionWaitTime - yeroff)
		waitOK = true;

	float sizeFactor = (1.0f + (app->mGoalKeeper->mSize - 1.0f) / 2.0f);	

	float currentDifX = mathUtil::abs(app->mShotCalculator->mReplayData->mTargetPos.x - lastPos.x);
	if(currentDifX > 2.5f * sizeFactor)
		currentDifX = 2.5f * sizeFactor;

	float basescale = 1.06f;

	// make a desicion
	if ((mGoalKeeperFree || lastAnimationId == GoalKeeperIdle1) 
		&& waitOK && mReplayData->mTargetIndex != gReplayLenght && !mGoalKeeperDone)
	{
		// goal keeper does nothing go to the ball
		if (lastAnimationId == GoalKeeperIdle1)
		{

			// kayma kararinin uygulamasi
			if ((mGoalKeeperChooseResult == Half_Strafe && mGoalKeeperActionResult == 0)|| 
				(mGoalKeeperChooseResult == One_Strafe && mGoalKeeperActionResult == 0)||				
				(mGoalKeeperChooseResult == One_And_Half_Strafe && mGoalKeeperActionResult < 2) || 
				(mGoalKeeperChooseResult == Two_Strafe && mGoalKeeperActionResult < 2) || 
				(mGoalKeeperChooseResult == One_Strafe_And_Fly && mGoalKeeperActionResult == 0) ||
				(mGoalKeeperChooseResult == Two_Strafe_And_Fly && mGoalKeeperActionResult < 2) ) 
			{
				//sola kay
				if (app->mShotCalculator->mReplayData->mTargetPos.x - lastPos.x > 0.01)
				{
					if (mGoalKeeperChooseResult == Half_Strafe || (mGoalKeeperChooseResult == One_And_Half_Strafe && mGoalKeeperActionResult == 1))
						mReplayData->mGoalKeeperAnimationIdList.push_back(GoalKeeperMoveLeftHalf);
					else
						mReplayData->mGoalKeeperAnimationIdList.push_back(GoalKeeperMoveLeft);
					mReplayData->mGoalKeeperAnimationTimeList.push_back(0.0f);
					mReplayData->mGoalKeeperPosList.push_back(lastPos);
					mGoalKeeperFree = false;
					mGoalKeeperActionResult ++;
				}
				else if (app->mShotCalculator->mReplayData->mTargetPos.x - lastPos.x < -0.01) // saga kay
				{
					if (mGoalKeeperChooseResult == Half_Strafe || (mGoalKeeperChooseResult == One_And_Half_Strafe && mGoalKeeperActionResult == 1))
						mReplayData->mGoalKeeperAnimationIdList.push_back(GoalKeeperMoveRightHalf);
					else
						mReplayData->mGoalKeeperAnimationIdList.push_back(GoalKeeperMoveRight);
					mReplayData->mGoalKeeperAnimationTimeList.push_back(0.0f);
					mReplayData->mGoalKeeperPosList.push_back(lastPos);
					mGoalKeeperFree = false;
					mGoalKeeperActionResult ++;
				}
			}//ucma kararinin uygulamasi
			else if( ((mGoalKeeperChooseResult == One_Strafe_And_Fly && mGoalKeeperActionResult == 1) || 
				mGoalKeeperChooseResult == Fly ||
				(mGoalKeeperChooseResult == Two_Strafe_And_Fly && mGoalKeeperActionResult == 2)  ) 			
				&&	((app->mShotCalculator->mReplayData->mTargetPos.y <= 0.55 * app->mGoalKeeper->mSize && ray * app->mGoalKeeper->mSpeed <= (30.0f / 30.0f) * (1.1 * (currentDifX * 0.5 + 1.0f)) / (2.0f * sizeFactor)) || // belki bu 0.75-0.7 katsayilari az daha yukselebilir
				(app->mShotCalculator->mReplayData->mTargetPos.y > 0.55 * app->mGoalKeeper->mSize && app->mShotCalculator->mReplayData->mTargetPos.y <= 1.2 * app->mGoalKeeper->mSize && ray * app->mGoalKeeper->mSpeed <= (33.0f / 30.0f) * (1.45 * (currentDifX * 0.9 + 0.33f)) / (3.3f * sizeFactor)) ||
				(app->mShotCalculator->mReplayData->mTargetPos.y > 1.2 * app->mGoalKeeper->mSize && ray * app->mGoalKeeper->mSpeed <= (28.0f / 30.0f) * (1.45 * (currentDifX * 0.9 + 0.315f)) / (3.15f * sizeFactor))) 
				)
			{
				if (!mDefenderCollided && !mBadTarget)
				{
					if (app->mShotCalculator->mReplayData->mTargetPos.y > 1.2 * app->mGoalKeeper->mSize)
					{
						if (app->mShotCalculator->mReplayData->mTargetPos.x - lastPos.x > 0.0)
						{
							mReplayData->mGoalKeeperAnimationIdList.push_back(GoalKeeperSaveLeftUp);
							mReplayData->mGoalKeeperAnimationTimeList.push_back(0.0f);
							mReplayData->mGoalKeeperPosList.push_back(lastPos);
							mGoalKeeperFree = false;
							mGoalKeeperActionResult ++;
						}
						else if (app->mShotCalculator->mReplayData->mTargetPos.x - lastPos.x < 0.0)
						{
							mReplayData->mGoalKeeperAnimationIdList.push_back(GoalKeeperSaveRightUp);
							mReplayData->mGoalKeeperAnimationTimeList.push_back(0.0f);
							mReplayData->mGoalKeeperPosList.push_back(lastPos);
							mGoalKeeperFree = false;
							mGoalKeeperActionResult ++;
						}
					}
					else if (app->mShotCalculator->mReplayData->mTargetPos.y <= 0.55 * app->mGoalKeeper->mSize)
					{
						if (app->mShotCalculator->mReplayData->mTargetPos.x - lastPos.x > 0.0)
						{
							mReplayData->mGoalKeeperAnimationIdList.push_back(GoalKeeperSaveLeftDown);	
							mReplayData->mGoalKeeperAnimationTimeList.push_back(0.0f);
							mReplayData->mGoalKeeperPosList.push_back(lastPos);
							mGoalKeeperFree = false;
							mGoalKeeperActionResult ++;
						}
						else if (app->mShotCalculator->mReplayData->mTargetPos.x - lastPos.x < 0.0)
						{
							mReplayData->mGoalKeeperAnimationIdList.push_back(GoalKeeperSaveRightDown);
							mReplayData->mGoalKeeperAnimationTimeList.push_back(0.0f);
							mReplayData->mGoalKeeperPosList.push_back(lastPos);
							mGoalKeeperFree = false;
							mGoalKeeperActionResult ++;
						}
					}
					else  
					{
						if (app->mShotCalculator->mReplayData->mTargetPos.x - lastPos.x > 0.0)
						{
							mReplayData->mGoalKeeperAnimationIdList.push_back(GoalKeeperSaveLeftMiddle);	
							mReplayData->mGoalKeeperAnimationTimeList.push_back(0.0f);
							mReplayData->mGoalKeeperPosList.push_back(lastPos);
							mGoalKeeperFree = false;
							mGoalKeeperActionResult ++;
						}
						else if (app->mShotCalculator->mReplayData->mTargetPos.x - lastPos.x < 0.0)
						{
							mReplayData->mGoalKeeperAnimationIdList.push_back(GoalKeeperSaveRightMiddle);
							mReplayData->mGoalKeeperAnimationTimeList.push_back(0.0f);
							mReplayData->mGoalKeeperPosList.push_back(lastPos);
							mGoalKeeperFree = false;
							mGoalKeeperActionResult ++;
						}
					}
				}
				else
				{
					mReplayData->mGoalKeeperAnimationIdList.push_back(lastAnimationId);
					//mReplayData->mGoalKeeperAnimationTimeList.push_back(lastAnimationTime);
					mReplayData->mGoalKeeperAnimationTimeList.push_back(emptyTime);					
					mReplayData->mGoalKeeperPosList.push_back(lastPos);
				}
			}

			else if ((mGoalKeeperChooseResult == Half_Strafe && mGoalKeeperActionResult == 1)||
				(mGoalKeeperChooseResult == One_Strafe && mGoalKeeperActionResult == 1)|| 
				(mGoalKeeperChooseResult == One_And_Half_Strafe && mGoalKeeperActionResult == 2) ||
				(mGoalKeeperChooseResult == Two_Strafe && mGoalKeeperActionResult == 2) ||
				(mGoalKeeperChooseResult == Stay && mGoalKeeperActionResult == 0)) 
			{
				if (!mDefenderCollided && !mBadTarget)
				{
					if (ray * app->mGoalKeeper->mSpeed < 0.7f && app->mShotCalculator->mReplayData->mTargetPos.y > 1.8 * sizeFactor)
					{
						mReplayData->mGoalKeeperAnimationIdList.push_back(GoalKeeperSaveUp);
						mReplayData->mGoalKeeperAnimationTimeList.push_back(0.0f);
						mReplayData->mGoalKeeperPosList.push_back(lastPos);
						mGoalKeeperFree = false;
						mGoalKeeperActionResult ++;
					}
					else if (ray * app->mGoalKeeper->mSpeed < 0.8f && app->mShotCalculator->mReplayData->mTargetPos.y < 0.5 * sizeFactor)
					{
						mReplayData->mGoalKeeperAnimationIdList.push_back(GoalKeeperSaveDown);
						mReplayData->mGoalKeeperAnimationTimeList.push_back(0.0f);
						mReplayData->mGoalKeeperPosList.push_back(lastPos);
						mGoalKeeperFree = false;
						mGoalKeeperActionResult ++;
					}
					else if (ray * app->mGoalKeeper->mSpeed < 0.35f && app->mShotCalculator->mReplayData->mTargetPos.y >= 0.5 * sizeFactor
						&& app->mShotCalculator->mReplayData->mTargetPos.y <= 1.8 * sizeFactor)
					{
						mReplayData->mGoalKeeperAnimationIdList.push_back(GoalKeeperSaveBlock);
						mReplayData->mGoalKeeperAnimationTimeList.push_back(0.0f);
						mReplayData->mGoalKeeperPosList.push_back(lastPos);
						mGoalKeeperFree = false;
						mGoalKeeperActionResult ++;
					}

					else
					{
						mReplayData->mGoalKeeperAnimationIdList.push_back(lastAnimationId);
						//mReplayData->mGoalKeeperAnimationTimeList.push_back(lastAnimationTime);
						mReplayData->mGoalKeeperAnimationTimeList.push_back(emptyTime);	
						mReplayData->mGoalKeeperPosList.push_back(lastPos);
					}
				}
				else
				{
					mReplayData->mGoalKeeperAnimationIdList.push_back(lastAnimationId);
					//mReplayData->mGoalKeeperAnimationTimeList.push_back(lastAnimationTime);
					mReplayData->mGoalKeeperAnimationTimeList.push_back(emptyTime);	
					mReplayData->mGoalKeeperPosList.push_back(lastPos);
				}
			}
			else
			{
				mReplayData->mGoalKeeperAnimationIdList.push_back(lastAnimationId);
				//mReplayData->mGoalKeeperAnimationTimeList.push_back(lastAnimationTime);
				mReplayData->mGoalKeeperAnimationTimeList.push_back(emptyTime);	
				mReplayData->mGoalKeeperPosList.push_back(lastPos);
			}
		}

		else if (lastAnimationId == GoalKeeperMoveLeft)
		{

			lastPos.x += 1.16f * app->mGoalKeeper->mSize * basescale;
			mReplayData->mGoalKeeperAnimationIdList.push_back(GoalKeeperIdle1);
			mReplayData->mGoalKeeperAnimationTimeList.push_back(0.0f);
			mReplayData->mGoalKeeperPosList.push_back(lastPos);
			mGoalKeeperFree = true;

		}

		else if (lastAnimationId == GoalKeeperMoveRight)
		{

			lastPos.x -= 1.16f * app->mGoalKeeper->mSize * basescale;	
			mReplayData->mGoalKeeperAnimationIdList.push_back(GoalKeeperIdle1);
			mReplayData->mGoalKeeperAnimationTimeList.push_back(0.0f);
			mReplayData->mGoalKeeperPosList.push_back(lastPos);
			mGoalKeeperFree = true;

		}
		else if (lastAnimationId == GoalKeeperMoveLeftHalf)
		{

			lastPos.x += 0.65f * app->mGoalKeeper->mSize * basescale;
			mReplayData->mGoalKeeperAnimationIdList.push_back(GoalKeeperIdle1);
			mReplayData->mGoalKeeperAnimationTimeList.push_back(0.0f);
			mReplayData->mGoalKeeperPosList.push_back(lastPos);
			mGoalKeeperFree = true;

		}

		else if (lastAnimationId == GoalKeeperMoveRightHalf)
		{

			lastPos.x -= 0.65f * app->mGoalKeeper->mSize * basescale;	
			mReplayData->mGoalKeeperAnimationIdList.push_back(GoalKeeperIdle1);
			mReplayData->mGoalKeeperAnimationTimeList.push_back(0.0f);
			mReplayData->mGoalKeeperPosList.push_back(lastPos);
			mGoalKeeperFree = true;

		}
		else if (lastAnimationId == GoalKeeperSaveRightUp)
		{
			{

				lastPos.x -= 2.780f * app->mGoalKeeper->mSize * basescale;
				lastPos.z -= 0.404f * app->mGoalKeeper->mSize * basescale;
				mReplayData->mGoalKeeperAnimationTimeList.push_back(0.0f);
				mReplayData->mGoalKeeperPosList.push_back(lastPos);
				mGoalKeeperFree = true;
				mGoalKeeperDone = true;
			}
		}

		else if (lastAnimationId == GoalKeeperSaveLeftUp)
		{
			{
				lastPos.x += 2.780f * app->mGoalKeeper->mSize * basescale;
				lastPos.z -= 0.404f * app->mGoalKeeper->mSize * basescale;
				mReplayData->mGoalKeeperAnimationTimeList.push_back(0.0f);
				mReplayData->mGoalKeeperPosList.push_back(lastPos);
				mGoalKeeperFree = true;
				mGoalKeeperDone = true;
			}
		}

		else if (lastAnimationId == GoalKeeperSaveRightMiddle)
		{
			{

				lastPos.x -= 2.783f * app->mGoalKeeper->mSize * basescale;
				lastPos.z -= 0.4f * app->mGoalKeeper->mSize * basescale;
				mReplayData->mGoalKeeperAnimationTimeList.push_back(0.0f);
				mReplayData->mGoalKeeperPosList.push_back(lastPos);
				mGoalKeeperFree = true;
				mGoalKeeperDone = true;
			}
		}

		else if (lastAnimationId == GoalKeeperSaveLeftMiddle)
		{
			{
				lastPos.x += 2.783f * app->mGoalKeeper->mSize * basescale;
				lastPos.z -= 0.4f * app->mGoalKeeper->mSize * basescale;
				mReplayData->mGoalKeeperAnimationTimeList.push_back(0.0f);
				mReplayData->mGoalKeeperPosList.push_back(lastPos);
				mGoalKeeperFree = true;
				mGoalKeeperDone = true;
			}
		}

		else if (lastAnimationId == GoalKeeperSaveRightDown)
		{
			{

				lastPos.x -= 0.457f * app->mGoalKeeper->mSize * basescale;
				lastPos.z -= 0.398f * app->mGoalKeeper->mSize * basescale;
				mReplayData->mGoalKeeperAnimationTimeList.push_back(0.0f);
				mReplayData->mGoalKeeperPosList.push_back(lastPos);
				mGoalKeeperFree = true;
				mGoalKeeperDone = true;
			}
		}

		else if (lastAnimationId == GoalKeeperSaveLeftDown)
		{
			{
				lastPos.x += 0.457f * app->mGoalKeeper->mSize * basescale;
				lastPos.z -= 0.398f * app->mGoalKeeper->mSize * basescale;
				mReplayData->mGoalKeeperAnimationTimeList.push_back(0.0f);
				mReplayData->mGoalKeeperPosList.push_back(lastPos);
				mGoalKeeperFree = true;
				mGoalKeeperDone = true;
			}
		}

		else if (lastAnimationId == GoalKeeperSaveDown)
		{
			{
				lastPos.x -= 0.72f * app->mGoalKeeper->mSize * basescale;
				lastPos.z -= 0.875f * app->mGoalKeeper->mSize * basescale;
				mReplayData->mGoalKeeperAnimationTimeList.push_back(0.0f);
				mReplayData->mGoalKeeperPosList.push_back(lastPos);
				mGoalKeeperFree = true;
				mGoalKeeperDone = true;
			}
		}
		else if (lastAnimationId == GoalKeeperSaveBlock)
		{
			{
				lastPos.x -= 0.375f * app->mGoalKeeper->mSize * basescale;
				lastPos.z -= 0.508f * app->mGoalKeeper->mSize * basescale;
				mReplayData->mGoalKeeperAnimationTimeList.push_back(0.0f);
				mReplayData->mGoalKeeperPosList.push_back(lastPos);
				mGoalKeeperFree = true;
				mGoalKeeperDone = true;
			}
		}


		else if (lastAnimationId == GoalKeeperSaveUp )
		{
			{
				lastPos.x -= 0.36f * app->mGoalKeeper->mSize * basescale; // 0.42 idi
				lastPos.z -= 0.492f * app->mGoalKeeper->mSize * basescale;
				mReplayData->mGoalKeeperAnimationTimeList.push_back(0.0f);
				mReplayData->mGoalKeeperPosList.push_back(lastPos);
				mGoalKeeperFree = true;
				mGoalKeeperDone = true;
			}
		}

		if (lastAnimationId == GoalKeeperSaveUp ||
			lastAnimationId == GoalKeeperSaveBlock ||
			lastAnimationId == GoalKeeperSaveDown ||
			lastAnimationId == GoalKeeperSaveLeftDown ||
			lastAnimationId == GoalKeeperSaveRightDown ||
			lastAnimationId == GoalKeeperSaveLeftMiddle ||
			lastAnimationId == GoalKeeperSaveRightMiddle ||
			lastAnimationId == GoalKeeperSaveLeftUp ||
			lastAnimationId == GoalKeeperSaveRightUp )
		{

			int key = mReplayData->mTargetIndex % 3;
			if (mReplayData->mShotEndRegion == SoccerGoalRegion)
			{
				if (key <= 1)
					mReplayData->mGoalKeeperAnimationIdList.push_back(PlayerDefeat2);
				else
					mReplayData->mGoalKeeperAnimationIdList.push_back(PlayerDefeat1);
			}
			else
			{
				if (mReplayData->mGoalKeeperSaved && 
					(mGoalKeeperChooseResult == Fly ||
					mGoalKeeperChooseResult == One_Strafe_And_Fly ||
					mGoalKeeperChooseResult == Two_Strafe_And_Fly))
				{
					if (key <= 1)
						mReplayData->mGoalKeeperAnimationIdList.push_back(PlayerVictory1);
					else
						mReplayData->mGoalKeeperAnimationIdList.push_back(PlayerIdle3);// was PlayerVictory2
				}
				else
					mReplayData->mGoalKeeperAnimationIdList.push_back(PlayerIdle3);
			}
		}
	}

	else if(mGoalKeeperDone || !mGoalKeeperFree || !waitOK || mReplayData->mTargetIndex == gReplayLenght)
	{
		animationSet* anSet = app->mPlayerGraphics->mGoalKeeperPhyModel->getAnimation(lastAnimationId);

		float newTime = lastAnimationTime + deltaTime * 30.0f * app->mPlayerGraphics->mGoalKeeperPhyModel->mAnimationSpeed * app->mGoalKeeper->mSpeed;
		if (anSet != NULL)
		{

			if (newTime >= anSet->getNumberOfFrames() - 1)
			{
				newTime = anSet->getNumberOfFrames() - 1.001f;			
				if(newTime < 0.0f || lastAnimationId == GoalKeeperIdle1)
				{
					newTime = 0.0f;
				}

				mGoalKeeperFree = true;
			}
		}
		mReplayData->mGoalKeeperAnimationIdList.push_back(lastAnimationId);
		mReplayData->mGoalKeeperAnimationTimeList.push_back(newTime);
		mReplayData->mGoalKeeperPosList.push_back(lastPos);
	}

	// for collision update
	vec3 gkPos = mReplayData->mGoalKeeperPosList[mReplayData->mGoalKeeperPosList.size() - 1];
	if (!mGoalKeeperCollided && mathUtil::abs(app->mBall->mBallPos.z - gkPos.z) < 1.0f * app->mGoalKeeper->mSize && mathUtil::abs(app->mBall->mBallPos.x - gkPos.x) < 3.5f * app->mGoalKeeper->mSize &&
		app->mBall->mBallPos.y < 3.0f && !mLinePassed)
	{
		vec3 pos = app->mShotCalculator->mReplayData->mGoalKeeperPosList[lastIndex ];
		app->mPlayerGraphics->mGoalKeeperPhyModel->getMesh(0)->setActiveAnimationId(app->mShotCalculator->mReplayData->mGoalKeeperAnimationIdList[lastIndex ]);
		app->mPlayerGraphics->mGoalKeeperPhyModel->getMesh(0)->setAnimationTime(app->mShotCalculator->mReplayData->mGoalKeeperAnimationTimeList[lastIndex]);

		animationSet* anSet = app->mPlayerGraphics->mGoalKeeperPhyModel->getAnimation(app->mPlayerGraphics->mGoalKeeperPhyModel->getMesh(0)->getActiveAnimationId());

		if (anSet != NULL)
		{
			anSet->computeActiveTransforms(app->mShotCalculator->mReplayData->mGoalKeeperAnimationTimeList[lastIndex ]);
		}



		matrix mat;
		mat.makeIdentity();
		mat.m[12] = pos.x;
		mat.m[13] = pos.y;
		mat.m[14] = pos.z;


		mat.m[0] *= app->mGoalKeeper->mSize * basescale;
		mat.m[1] *= app->mGoalKeeper->mSize * basescale;
		mat.m[2] *= app->mGoalKeeper->mSize * basescale;
		mat.m[4] *= app->mGoalKeeper->mSize * basescale;
		mat.m[5] *= app->mGoalKeeper->mSize * basescale;
		mat.m[6] *= app->mGoalKeeper->mSize * basescale;
		mat.m[8] *= app->mGoalKeeper->mSize * basescale;
		mat.m[9] *= app->mGoalKeeper->mSize * basescale;
		mat.m[10] *= app->mGoalKeeper->mSize * basescale;



		if( app->mPlayerGraphics->mGoalKeeperPhyModel->getMesh(0)->getActiveAnimationId() == GoalKeeperSaveLeftMiddle ||
			app->mPlayerGraphics->mGoalKeeperPhyModel->getMesh(0)->getActiveAnimationId() == GoalKeeperSaveRightMiddle)
		{
			float angle = 31.0f;

			matrix matrot;
			if (app->mPlayerGraphics->mGoalKeeperPhyModel->getMesh(0)->getActiveAnimationId() == GoalKeeperSaveRightMiddle)
				matrot.rotateY(mathUtil::degreesToRadians(-angle));
			else
				matrot.rotateY(mathUtil::degreesToRadians(angle));

			mat = mat * matrot;
		}
		else if( app->mPlayerGraphics->mGoalKeeperPhyModel->getMesh(0)->getActiveAnimationId() == GoalKeeperSaveLeftDown ||
			app->mPlayerGraphics->mGoalKeeperPhyModel->getMesh(0)->getActiveAnimationId() == GoalKeeperSaveRightDown)
		{
			float angle = 8.0f;

			matrix matrot;
			if (app->mPlayerGraphics->mGoalKeeperPhyModel->getMesh(0)->getActiveAnimationId() == GoalKeeperSaveRightDown)
				matrot.rotateY(mathUtil::degreesToRadians(-angle));
			else
				matrot.rotateY(mathUtil::degreesToRadians(angle));

			mat = mat * matrot;
		}
		else if( app->mPlayerGraphics->mGoalKeeperPhyModel->getMesh(0)->getActiveAnimationId() == GoalKeeperSaveLeftUp ||
			app->mPlayerGraphics->mGoalKeeperPhyModel->getMesh(0)->getActiveAnimationId() == GoalKeeperSaveRightUp)
		{
			float angle = 12.5f;

			matrix matrot;
			if (app->mPlayerGraphics->mGoalKeeperPhyModel->getMesh(0)->getActiveAnimationId() == GoalKeeperSaveRightUp)
				matrot.rotateY(mathUtil::degreesToRadians(-angle));
			else
				matrot.rotateY(mathUtil::degreesToRadians(angle));

			mat = mat * matrot;

			float time = app->mShotCalculator->mReplayData->mGoalKeeperAnimationTimeList[lastIndex];
			float offset = 0.0f;
			if (time > 23.0f && time < 28.0f)
				offset = ((time - 23.0f) / 5.0f) * 0.3f * app->mGoalKeeper->mSize;
			else if (time >= 28.0f && time <= 30.0f)
				offset = 0.3f * app->mGoalKeeper->mSize;
			else if (time > 30.0f && time < 35.0f)
				offset = ((5.0f - (time - 30.0f)) / 5.0f) * 0.3f * app->mGoalKeeper->mSize;
			mat.m[13] = offset;
		}
		else if (lastAnimationId == GoalKeeperSaveDown)
		{
			mat.m[12] += 0.1f * app->mGoalKeeper->mSize;
			mat.m[13] -= 0.25f * app->mGoalKeeper->mSize;
		}


		app->mPlayerGraphics->mGoalKeeperPhyModel->setTransform(mat);
	}



}

void shotCalculator::calculateDefenders(float deltaTime, int defIndex)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);

	float lastIndex = mReplayData->mDefenderAnimationIdList[defIndex].size() - 1;
	int lastAnimationId =  mReplayData->mDefenderAnimationIdList[defIndex][lastIndex];
	float lastAnimationTime =  mReplayData->mDefenderAnimationTimeList[defIndex][lastIndex];
	vec3 lastPos =  mReplayData->mDefenderPosList[defIndex][lastIndex];


	float ray = 10.0f;

	if (mDefenderTargetIndices[defIndex] > 0)
		ray = (float)(mDefenderTargetIndices[defIndex] + sezgi)* 0.01f - (float)lastIndex * 0.01f;

	if(ray < 0.0f)
		ray = 0.0f;





	

		bool reset = false;
		animationSet* anSet = app->mPlayerGraphics->mDefenderPhyModel->getAnimation(lastAnimationId);

		float newTime = lastAnimationTime + deltaTime * 30.0f * app->mPlayerGraphics->mDefenderPhyModel->mAnimationSpeed;
		if (anSet != NULL)
		{

			if (newTime >= anSet->getNumberOfFrames())
			{
				newTime = 0.0f;
				

				if (lastAnimationId == PlayerJump)
				{
					reset = true;
				}

			}
		}
		if (reset)
		{
			float timerand = rand() % 100;

			mReplayData->mDefenderAnimationIdList[defIndex].push_back(PlayerIdle3);
			mReplayData->mDefenderAnimationTimeList[defIndex].push_back(timerand);
			mReplayData->mDefenderPosList[defIndex].push_back(lastPos);	
		}
		else
		{
			// make a desicion
			if (lastAnimationId == PlayerIdle3 || lastAnimationId == PlayerIdle2)
			{
				if (ray < 1.0f && ray > 0.1 && !mDefenderCollided ) 
				{
					mReplayData->mDefenderAnimationIdList[defIndex].push_back(PlayerJump);
					mReplayData->mDefenderAnimationTimeList[defIndex].push_back(0.01f);
					mReplayData->mDefenderPosList[defIndex].push_back(lastPos);
				}

				else
				{
					mReplayData->mDefenderAnimationIdList[defIndex].push_back(lastAnimationId);
					mReplayData->mDefenderAnimationTimeList[defIndex].push_back(newTime);
					mReplayData->mDefenderPosList[defIndex].push_back(lastPos);
				}
			}
			else
			{
				mReplayData->mDefenderAnimationIdList[defIndex].push_back(lastAnimationId);
					mReplayData->mDefenderAnimationTimeList[defIndex].push_back(newTime);
					mReplayData->mDefenderPosList[defIndex].push_back(lastPos);
			}
		}

	vec3 difd = app->mDefender->mPosList[defIndex] - app->mBall->mBallPos;
	difd.y = 0.0f;
	float difdl = difd.length();
	if (!mDefenderCollided && difdl <= 0.6f )
	{
		// for collision update

		vec3 pos = app->mShotCalculator->mReplayData->mDefenderPosList[defIndex][lastIndex];
		app->mPlayerGraphics->mDefenderPhyModel->getMesh(0)->setActiveAnimationId(app->mShotCalculator->mReplayData->mDefenderAnimationIdList[defIndex][lastIndex]);
		app->mPlayerGraphics->mDefenderPhyModel->getMesh(0)->setAnimationTime(app->mShotCalculator->mReplayData->mDefenderAnimationTimeList[defIndex][lastIndex]);

		animationSet* anSet = app->mPlayerGraphics->mDefenderPhyModel->getAnimation(app->mPlayerGraphics->mDefenderPhyModel->getMesh(0)->getActiveAnimationId());

		if (anSet != NULL)
		{
			anSet->computeActiveTransforms(app->mShotCalculator->mReplayData->mDefenderAnimationTimeList[defIndex][lastIndex]);
		}



		matrix mat;
		mat.rotateY(app->mDefender->mAngleList[defIndex]);

		mat.m[12] = pos.x;
		mat.m[13] = pos.y;
		mat.m[14] = pos.z;


		mat.m[0] *= app->mDefender->mSizes[defIndex];
		mat.m[1] *= app->mDefender->mSizes[defIndex];
		mat.m[2] *= app->mDefender->mSizes[defIndex];
		mat.m[4] *= app->mDefender->mSizes[defIndex];
		mat.m[5] *= app->mDefender->mSizes[defIndex];
		mat.m[6] *= app->mDefender->mSizes[defIndex];
		mat.m[8] *= app->mDefender->mSizes[defIndex];
		mat.m[9] *= app->mDefender->mSizes[defIndex];
		mat.m[10] *= app->mDefender->mSizes[defIndex];

		app->mPlayerGraphics->mDefenderPhyModel->setTransform(mat);
	}



}


void shotCalculator::calculateShotScore()
{

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	mReplayData->mDirek = mDirek;

	if (app->mGameMode != footballCraftApp::HitTargetsMode)
	{

		//if(mDirek > 0)
		//engine::getInstance()->mRenderer->mSlowMotion = true;

		if (mReplayData->mShotEndRegion != SoccerGoalRegion)
		{
			mReplayData->mReplayRawData.mScore = 0;
			return;
		}

		vec3 dist = app->mBall->mBallPos - mReplayData->mGoalPos;
		float distLen = dist.length();

		if (mDirek > 2)
			mDirek = 2;

		int numdefenders = 0;

		for (int d = 0; d < mReplayData->mReplayRawData.mNumberOfDefenders; d++)
		{
			if(app->mDefender->mPosList[d].z >= app->mBall->mBallPos.z)
				numdefenders ++;
		}

		if (mPointTopDirek)
		{
			mReplayData->mGoalPos.y =  app->mSoccerField->mSoccerGoalHeight;
		}
		if (mPointRorLDirek)
		{
			mReplayData->mGoalPos.x =  app->mSoccerField->mSoccerGoalWidth / 2.0f;
		}






		float direkoffset = mDirek * 175.0f;
		float skilloffset = (mathUtil::abs(app->mAim->mAimOffsetX) * (1.0f + ((float)(app->mCurrentSwerveStars) / 10.0f))) * 1.0f ;
		float gkskilloffset = (((app->mGoalKeeper->mSize - 1.0f) + 0.01f) * 20.0f + ((app->mGoalKeeper->mSpeed - 0.75f) + 0.01f) * 10.0f + (( (float)app->mCurrentKeeperAnticipitationStars / 10.0f ) + 0.01f) * 1.0f) * 20.0f;
		float koseoffset = mathUtil::abs(mReplayData->mGoalPos.x) * 75.0f +  mReplayData->mGoalPos.y * 75.0f;	
		float timeoffset = ((app->mTimer->mTimeLimit - app->mTimer->mTime) / app->mTimer->mTimeLimit) * 100.0f;
		float lenoffset =  distLen * 16.0f;
		float defenderoffset = numdefenders * 40.0f;

		mReplayData->mReplayRawData.mScore = lenoffset + defenderoffset + skilloffset + gkskilloffset + koseoffset + timeoffset + direkoffset;

		if (mGoalKeeperCollided || mDefenderCollided)
		{
			mReplayData->mReplayRawData.mScore -= 100.0f;
		}

		if (app->mGameMode == footballCraftApp::TournamentMode)
			mReplayData->mReplayRawData.mScore = (int)(0.94f * (float)(mReplayData->mReplayRawData.mScore));
		else if (app->mGameMode == footballCraftApp::FreeShotsMode)
			mReplayData->mReplayRawData.mScore = (int)(0.98f * (float)(mReplayData->mReplayRawData.mScore));
		else if (app->mGameMode == footballCraftApp::CustonDistanceMode)
			mReplayData->mReplayRawData.mScore = (int)(0.98f * (float)(mReplayData->mReplayRawData.mScore));
		else if (app->mGameMode == footballCraftApp::OnlineMode)
			mReplayData->mReplayRawData.mScore = (int)(0.98f * (float)(mReplayData->mReplayRawData.mScore));
		else if (app->mGameMode == footballCraftApp::WallKickMode)
			mReplayData->mReplayRawData.mScore = (int)(1.01f * (float)(mReplayData->mReplayRawData.mScore));


		mReplayData->mReplayRawData.mScore *= 1.06f;

        // final check for error scores
        if (mReplayData->mReplayRawData.mScore > 2100 && (mDirek == 0 || distLen < 30.0f))
        {
            mReplayData->mReplayRawData.mScore = 1500 + (rand() % 500);
        }

		/*LOGE("lenoffset :%f", lenoffset);
		LOGE("koseoffset :%f", koseoffset);
		LOGE("timeoffset :%f", timeoffset);
		LOGE("defenderoffset :%f", defenderoffset);
		LOGE("gkskilloffset :%f", gkskilloffset);
		LOGE("skilloffset :%f", skilloffset);
		LOGE("direkoffset :%f", direkoffset);

		LOGE("targetx :%f", mReplay->mGoalPos.x);
		LOGE("targety :%f", mReplay->mGoalPos.y);*/


	}
	else
	{
		if (mTargetHitted)
		{
			if (app->mGameDifficulty == 0)
				mReplayData->mReplayRawData.mScore = 250;
			if (app->mGameDifficulty == 1)
				mReplayData->mReplayRawData.mScore = 500;
			if (app->mGameDifficulty == 2)
				mReplayData->mReplayRawData.mScore = 1000;
		}
		else
		{
			mReplayData->mReplayRawData.mScore = 0;			
		}
	}


}

void shotCalculator::calculateTargetPos()
{

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);

	vec3 ballPos = app->mBall->mBallPos;
	vec3 ballVector = app->mBall->mBallVector; 


	float sinAimY = app->mAim->mAimOffsetY / 90.0f;
	float cosAimY = sqrt(1.0 - sinAimY * sinAimY);
	if(cosAimY < 0.5f)
		cosAimY = 0.5f;
	float aimX = -app->mAim->mAimOffsetX /  cosAimY;


	int count = gReplayLenght;
	int iter = 1;
	bool passed = false;
	while(count > 0)
	{
		iter ++;
		count --;
		float deltaTime = 0.01f;

		ballPos = ballPos + ballVector * deltaTime;


		float speed = sqrt(ballVector.x * ballVector.x + ballVector.z * ballVector.z);
		float pow = 0.45f * (mathUtil::abs(speed) / 0.05f);
		float surtunme = mAirForceConstant * (speed * speed);

		if (pow < 0.01f)
			pow = 0.01f;

		float lower = 1.0f - ((surtunme / pow) * deltaTime);
		if(lower < 0.0f)lower = 0.0f;
		if(lower > 1.0f)lower = 1.0f;

		ballVector.x *= lower;
		ballVector.z *= lower;
		if (ballVector.y > 0.0f)
			ballVector.y *= lower;

		float horLen = sqrt(ballVector.x * ballVector.x + ballVector.z * ballVector.z);
		float factor = horLen / 2.0f;
		if(factor < 0.0f)factor = 0.0f;
		if(factor > 1.0f)factor = 1.0f;


		// yere carpma
		if(ballPos.y <= app->mBall->mRadius)
		{
			ballPos.y = app->mBall->mRadius;

			if (mathUtil::abs(ballVector.y) < 1.0f)
				ballVector.y = 0.0f;

			ballVector.y *= -0.75f;

			ballVector.x *= 0.995f;
			ballVector.z *= 0.995f;

			aimX *= 0.975;
		}


		// yercekimi
		if (ballPos.y > app->mBall->mRadius && (ballVector.y != 0.0f || (mTopNetCount > 0)))
		{
			//if(mTopNetCount == 0 || mTopNetCount >= 4)
			ballVector.y -= (9.8f - (horLen / 80.0f) * 9.8f) * deltaTime;
		}


		// falso
		if (horLen > 2.0f && iter > 10)
		{
			matrix mat;

			float falsoAngle = mathUtil::degreesToRadians(aimX);

			mat.rotateY( falsoAngle * 0.1f *  deltaTime * (horLen / app->mMaxShotSwerve));
			vec3 falsoVec;
			falsoVec.x = ballVector.x;
			falsoVec.y = 0.0f;
			falsoVec.z = ballVector.z;
			falsoVec = mathUtil::transformVec3(falsoVec, mat);
			ballVector.x = falsoVec.x;
			ballVector.z = falsoVec.z;
		}

		for (int d = 0; d < app->mDefender->mNumberOfDefenders; d++)
		{

			vec3 difd = app->mDefender->mPosList[d] - ballPos;
			difd.y = 0.0f;
			float difdl = difd.length();
			if (mDefenderTargetIndices[d] == -1 && difdl <= 1.2f && ballPos.y > 1.2f)
			{
				mDefenderTargetIndices[d] = iter;
			}
		}


		if (ballPos.z >= app->mGoalKeeper->mPos.z - 0.2)
		{
			passed = true;
			mReplayData->mTargetPos = ballPos;
			if (mathUtil::abs(mReplayData->mTargetPos.x - app->mGoalKeeper->mPos.x) > 6.0f || mReplayData->mTargetPos.y > 5.0f)
			{
				mBadTarget = true;
			}
			mReplayData->mTargetIndex = iter;
			//LOGE("Target Index :%i", mReplay->mTargetIndex);

			{
				float yeroff = 0.0f;
				if (mReplayData->mTargetPos.y <= 0.55 * app->mGoalKeeper->mSize) // yerden kurtaris sansini artir
				{
					yeroff = 0.25 / app->mGoalKeeper->mSpeed;
					if (app->mMaxDecisionWaitTime - yeroff < 0.0f)
					{
						yeroff = app->mMaxDecisionWaitTime;
					}
				}

				float time = (float)(iter + (sezgi - ((app->mMaxDecisionWaitTime - yeroff) * 100.0f)))* 0.01f; // topun kaleye ulasmasi icin kalan sure
				
				mKeeperBallDifX = ballPos.x - app->mGoalKeeper->mPos.x;


				if (mathUtil::abs(mKeeperBallDifX) < 0.3f * app->mGoalKeeper->mSize) // yok
				{
					mGoalKeeperChooseResult = Stay;
				}
				else if (mathUtil::abs(mKeeperBallDifX) >= 0.3f * app->mGoalKeeper->mSize && mathUtil::abs(mKeeperBallDifX) <= 0.85f * app->mGoalKeeper->mSize && time * app->mGoalKeeper->mSpeed >= 0.3 + 0.7) // 1 kayma s�resi ve aksiyon s�resi toplami
				{
					mGoalKeeperChooseResult = Half_Strafe;
				}
				else if (mathUtil::abs(mKeeperBallDifX) > 0.85f * app->mGoalKeeper->mSize && mathUtil::abs(mKeeperBallDifX) < 1.5f * app->mGoalKeeper->mSize && time * app->mGoalKeeper->mSpeed >= 0.56 + 0.7) // 1 kayma s�resi ve aksiyon s�resi toplami
				{
					mGoalKeeperChooseResult = One_Strafe;
				}
				else if (mathUtil::abs(mKeeperBallDifX) >= 1.55f * app->mGoalKeeper->mSize && mathUtil::abs(mKeeperBallDifX) <= 2.1f * app->mGoalKeeper->mSize && time * app->mGoalKeeper->mSpeed >= 0.86 + 0.7) // 1 kayma s�resi ve aksiyon s�resi toplami
				{
					mGoalKeeperChooseResult = One_And_Half_Strafe;
				}				
				else if(mathUtil::abs(mKeeperBallDifX) > 2.1f * app->mGoalKeeper->mSize && mathUtil::abs(mKeeperBallDifX) < 2.62f * app->mGoalKeeper->mSize && time * app->mGoalKeeper->mSpeed >= 1.14 + 0.7) // 2 kayma s�resi ve aksiyon s�resi toplami
				{
					mGoalKeeperChooseResult = Two_Strafe;
				}
				else if(time * app->mGoalKeeper->mSpeed < 1.0 + 0.1 || 
					(mathUtil::abs(mKeeperBallDifX) <= 2.0 * app->mGoalKeeper->mSize && ballPos.y <= 0.55 * app->mGoalKeeper->mSize) ||
					(mathUtil::abs(mKeeperBallDifX) <= 3.1 * app->mGoalKeeper->mSize && ballPos.y > 0.55 * app->mGoalKeeper->mSize && ballPos.y <= 1.2 * app->mGoalKeeper->mSize) ||
					(mathUtil::abs(mKeeperBallDifX) <= 3.05 * app->mGoalKeeper->mSize && ballPos.y > 1.2 * app->mGoalKeeper->mSize)) // 1 ucma ve kayma s�resinden az zman varsa
				{
					mGoalKeeperChooseResult = Fly;
				}
				else if (	(ballPos.y <= 0.55 * app->mGoalKeeper->mSize && mathUtil::abs(mKeeperBallDifX) > 3.16f * app->mGoalKeeper->mSize && time * app->mGoalKeeper->mSpeed >= 0.65 + 1.0) ||
					(ballPos.y > 0.55 * app->mGoalKeeper->mSize && ballPos.y <= 1.2 * app->mGoalKeeper->mSize && mathUtil::abs(mKeeperBallDifX) > 4.26f * app->mGoalKeeper->mSize && time * app->mGoalKeeper->mSpeed >= 0.65 + 1.0) ||
					(ballPos.y > 1.2 * app->mGoalKeeper->mSize && mathUtil::abs(mKeeperBallDifX) > 4.21f * app->mGoalKeeper->mSize && time * app->mGoalKeeper->mSpeed >= 0.65 + 1.0) )		
				{
					mGoalKeeperChooseResult = Two_Strafe_And_Fly;
				}
				else // 1 kayma + 1 ucma
				{
					mGoalKeeperChooseResult = One_Strafe_And_Fly;
				}

				//LOGE("mGoalKeeperChooseResult  :%i", mGoalKeeperChooseResult);



			}

			break;
		}	

	}


	if (!passed)
	{
		mReplayData->mTargetPos = ballPos;
		mReplayData->mTargetIndex = gReplayLenght;
		mBadTarget = true;

	}



}

void shotCalculator::calculateBallWay()
{ 
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);

	engine::getInstance()->mRenderer->mSlowMotion = false;

	mGoalKeeperChooseResult = Stay;
	mGoalKeeperActionResult = 0;


	for (int i = 0; i < MAXDEFENDERS; i++)
		mDefenderTargetIndices[i] = -1;

	mBadTarget = false;
	calculateTargetPos();

	mReplayData->mShotEndRegion = SoccerFieldOutRegion;
	mReplayData->mGoalKeeperSaved = false;

	// raw data filled here

	mReplayData->mReplayRawData.mScore = 0;
	mReplayData->mReplayRawData.mBallPos = app->mBall->mBallPos;
	mReplayData->mReplayRawData.mNumberOfDefenders = app->mDefender->mNumberOfDefenders;
	mReplayData->mReplayRawData.mGoalKeeperPos = vec3(app->mGoalKeeper->mCurrentTransform.m[12], app->mGoalKeeper->mCurrentTransform.m[13], app->mGoalKeeper->mCurrentTransform.m[14]);

	mReplayData->mReplayRawData.mUserPlayerData.mPlayerShirtNumber = app->mPlayer->mShirtNumber;
	mReplayData->mReplayRawData.mUserPlayerData.mPlayerNickName = app->mPlayer->mNickName;
	mReplayData->mReplayRawData.mUserPlayerData.mCountry = app->mCountry;
	mReplayData->mReplayRawData.mUserPlayerData.mRivalCountry = app->mRivalCountry;

	mReplayData->mReplayRawData.mUserPlayerData.mShirtType = app->mPlayer->mShirtType;
	mReplayData->mReplayRawData.mUserPlayerData.mShortType = app->mPlayer->mShortType;
	mReplayData->mReplayRawData.mUserPlayerData.mSockType = app->mPlayer->mSockType;
	mReplayData->mReplayRawData.mUserPlayerData.mSkinType = app->mPlayer->mSkinType;
	mReplayData->mReplayRawData.mUserPlayerData.mHairType = app->mPlayer->mHairType;
	mReplayData->mReplayRawData.mUserPlayerData.mShoeType = app->mPlayer->mShoeType;
	mReplayData->mReplayRawData.mUserPlayerData.mBallType = app->mPlayer->mBallType;

	mReplayData->mReplayRawData.mUserPlayerData.mShirtColor1 = app->mPlayer->mShirtColor1;
	mReplayData->mReplayRawData.mUserPlayerData.mShirtColor2 = app->mPlayer->mShirtColor2;
	mReplayData->mReplayRawData.mUserPlayerData.mShirtColor3 = app->mPlayer->mShirtColor3;
	mReplayData->mReplayRawData.mUserPlayerData.mShortColor1 = app->mPlayer->mShortColor1;
	mReplayData->mReplayRawData.mUserPlayerData.mShortColor2 = app->mPlayer->mShortColor2;
	mReplayData->mReplayRawData.mUserPlayerData.mSockColor1 = app->mPlayer->mSockColor1;
	mReplayData->mReplayRawData.mUserPlayerData.mSockColor2 = app->mPlayer->mSockColor2;
	mReplayData->mReplayRawData.mUserPlayerData.mHairColor1 = app->mPlayer->mHairColor1;


	mReplayData->mReplayRawData.mDefenderReplayData.mShirtType = app->mDefender->mShirtType;
	mReplayData->mReplayRawData.mDefenderReplayData.mShortType = app->mDefender->mShortType;
	mReplayData->mReplayRawData.mDefenderReplayData.mSockType = app->mDefender->mSockType;

	mReplayData->mReplayRawData.mDefenderReplayData.mShirtColor1 = app->mDefender->mShirtColor1;
	mReplayData->mReplayRawData.mDefenderReplayData.mShirtColor2 = app->mDefender->mShirtColor2;
	mReplayData->mReplayRawData.mDefenderReplayData.mShirtColor3 = app->mDefender->mShirtColor3;
	mReplayData->mReplayRawData.mDefenderReplayData.mShortColor1 = app->mDefender->mShortColor1;
	mReplayData->mReplayRawData.mDefenderReplayData.mShortColor2 = app->mDefender->mShortColor2;
	mReplayData->mReplayRawData.mDefenderReplayData.mSockColor1 = app->mDefender->mSockColor1;
	mReplayData->mReplayRawData.mDefenderReplayData.mSockColor2 = app->mDefender->mSockColor2;


	mReplayData->mReplayRawData.mGoalKeeperReplayData.mShirtType = app->mGoalKeeper->mShirtType;
	mReplayData->mReplayRawData.mGoalKeeperReplayData.mShortType = app->mGoalKeeper->mShortType;
	mReplayData->mReplayRawData.mGoalKeeperReplayData.mSockType = app->mGoalKeeper->mSockType;
	mReplayData->mReplayRawData.mGoalKeeperReplayData.mSkinType = app->mGoalKeeper->mSkinType;
	mReplayData->mReplayRawData.mGoalKeeperReplayData.mHairType = app->mGoalKeeper->mHairType;
	mReplayData->mReplayRawData.mGoalKeeperReplayData.mShoeType = app->mGoalKeeper->mShoeType;

	mReplayData->mReplayRawData.mGoalKeeperReplayData.mShirtColor1 = app->mGoalKeeper->mShirtColor1;
	mReplayData->mReplayRawData.mGoalKeeperReplayData.mShirtColor2 = app->mGoalKeeper->mShirtColor2;
	mReplayData->mReplayRawData.mGoalKeeperReplayData.mShirtColor3 = app->mGoalKeeper->mShirtColor3;
	mReplayData->mReplayRawData.mGoalKeeperReplayData.mShortColor1 = app->mGoalKeeper->mShortColor1;
	mReplayData->mReplayRawData.mGoalKeeperReplayData.mShortColor2 = app->mGoalKeeper->mShortColor2;
	mReplayData->mReplayRawData.mGoalKeeperReplayData.mSockColor1 = app->mGoalKeeper->mSockColor1;
	mReplayData->mReplayRawData.mGoalKeeperReplayData.mSockColor2 = app->mGoalKeeper->mSockColor2;
	mReplayData->mReplayRawData.mGoalKeeperReplayData.mHairColor1 = app->mGoalKeeper->mHairColor1;




	for (int j = 0; j < app->mDefender->mNumberOfDefenders; j++)
	{
		mReplayData->mReplayRawData.mDefenderSizes[j] = app->mDefender->mSizes[j];	
		mReplayData->mReplayRawData.mSkinTypes[j] = app->mDefender->mSkinTypes[j];	
		mReplayData->mReplayRawData.mHairTypes[j] = app->mDefender->mHairTypes[j];	
		mReplayData->mReplayRawData.mShoeTypes[j] = app->mDefender->mShoeTypes[j];	
		mReplayData->mReplayRawData.mHairColors1[j] = app->mDefender->mHairColors[j];	
		mReplayData->mReplayRawData.mDefenderPoses[j] = app->mDefender->mPosList[j];	
	}
	mReplayData->mReplayRawData.mGoalKeeperSize = app->mGoalKeeper->mSize;

	mReplayData->mReplayRawData.mSignYawAngle = app->mSign->mSignYawAngle;
	mReplayData->mReplayRawData.mAimOffsetX = app->mAim->mAimOffsetX;
	mReplayData->mReplayRawData.mAimOffsetY = app->mAim->mAimOffsetY;
	mReplayData->mReplayRawData.mShotPowerPercent = app->mShotInputs->mShotPowerPercent;

	mReplayData->mReplayRawData.mLeftFoot = app->mCurrentLeftFoot;
	mReplayData->mReplayRawData.mShootType = app->mCurrentShootType;

	mReplayData->mReplayRawData.mShotPowerStars = app->mCurrentShotPowerStars;
	mReplayData->mReplayRawData.mSwerveStars = app->mCurrentSwerveStars;
	mReplayData->mReplayRawData.mPokerFaceStars = app->mCurrentPokerFaceStars;	

	mReplayData->mReplayRawData.mKeeperSizeStars = app->mCurrentKeeperSizeStars;
	mReplayData->mReplayRawData.mKeeperSpeedStars = app->mCurrentKeeperSpeedStars;
	mReplayData->mReplayRawData.mKeeperAnticipitationStars = app->mCurrentKeeperAnticipitationStars;	

	// end of raw data fill

	mReplayData->mBallWayList.clear();
	mReplayData->mGoalKeeperAnimationIdList.clear();
	mReplayData->mGoalKeeperAnimationTimeList.clear();
	mReplayData->mGoalKeeperPosList.clear();
	mReplayData->mFirstDirekIndex = -1;
	mReplayData->mFirstTouchSoccerGoalIndex = -1;



	for (int d = 0; d < MAXDEFENDERS; d++)
	{
		mReplayData->mDefenderAnimationIdList[d].clear();
		mReplayData->mDefenderAnimationTimeList[d].clear();
		mReplayData->mDefenderPosList[d].clear();
	}


	bool hitTargetFirstIndex = false;
	mDirek = 0; 
	fromReverseNets = false;
	fromNets = false;
	fromTopReverseNets = false;
	fromTopNets = false;

	mAdvertisementCheckFinished = false;
	mSupporterCheckFinished = false;
	mReturningTopNets = true;
	mLinePassed = false;
	mLeftDirek = false;
	mRightDirek = false;
	mUstDirek = false;
	mPointRorLDirek = false;
	mPointTopDirek = false;
	mTopNetCount = 0;
	mBackNetCount = 0;
	mLeftNetCount = 0;
	mRightNetCount = 0;
	mGoalKeeperFree = true;
	mGoalKeeperDone = false;
	mGoalKeeperCollided = false;
	mDefenderCollided = false;
	mUstAgSurtunmeCount = 0;
	mTargetHitted = false;




	matrix matStart;
	matStart.makeIdentity();
	matStart.m[12] = app->mBall->mBallPos.x;
	matStart.m[13] = app->mBall->mBallPos.y; 
	matStart.m[14] = app->mBall->mBallPos.z;

	mReplayData->mBallWayList.push_back(matStart);

	mReplayData->mGoalKeeperAnimationIdList.push_back(GoalKeeperIdle1);
	mReplayData->mGoalKeeperAnimationTimeList.push_back(0.0f);
	mReplayData->mGoalKeeperPosList.push_back(app->mGoalKeeper->mPos);




	for (int d = 0; d < mReplayData->mReplayRawData.mNumberOfDefenders; d++)
	{
		mReplayData->mDefenderAnimationIdList[d].push_back(PlayerIdle3);		
		mReplayData->mDefenderAnimationTimeList[d].push_back(0.0f);
		mReplayData->mDefenderPosList[d].push_back(app->mDefender->mPosList[d]);
	}


	float sinAimY = app->mAim->mAimOffsetY / 90.0f;
	float cosAimY = sqrt(1.0 - sinAimY * sinAimY);
	if(cosAimY < 0.5f)
		cosAimY = 0.5f;
	float aimX = -app->mAim->mAimOffsetX /  cosAimY;


	if (app->mGameMode != footballCraftApp::HitTargetsMode)
	{
		for (int i = 0; i < sezgi; i++)
		{
			calculateGoalKeeper(0.01f);
			for (int d = 0; d < mReplayData->mReplayRawData.mNumberOfDefenders; d++)
			{
				calculateDefenders(0.01f, d);
			}
		}
	}

	app->mBall->verticalSpeed = 0.0;

	int count = gReplayLenght;
	while(count > 0)
	{

		count --;
		mCurrentIndex = count;
		float deltaTime = 0.01f;

		app->mBall->mBallPreviousPos = app->mBall->mBallPos;
		app->mBall->mBallPreviousVector = app->mBall->mBallVector;

		app->mBall->mBallPos = app->mBall->mBallPos + app->mBall->mBallVector * deltaTime;



		float speed = sqrt(app->mBall->mBallVector.x * app->mBall->mBallVector.x + app->mBall->mBallVector.z * app->mBall->mBallVector.z);
		float pow = 0.45f * (mathUtil::abs(speed) / 0.05f);
		float surtunme = mAirForceConstant * (speed * speed);

		if (pow < 0.01f)
			pow = 0.01f;

		float lower = 1.0f - ((surtunme / pow) * deltaTime);
		if(lower < 0.0f)lower = 0.0f;
		if(lower > 1.0f)lower = 1.0f;

		app->mBall->mBallVector.x *= lower;
		app->mBall->mBallVector.z *= lower;
		if (app->mBall->mBallVector.y > 0.0f)
			app->mBall->mBallVector.y *= lower;

		float horLen = sqrt(app->mBall->mBallVector.x * app->mBall->mBallVector.x + app->mBall->mBallVector.z * app->mBall->mBallVector.z);
		float factor = horLen / 2.0f;
		if(factor < 0.0f)factor = 0.0f;
		if(factor > 1.0f)factor = 1.0f;


		// yere carpma
		if(app->mBall->mBallPos.y <= app->mBall->mRadius)
		{
			app->mBall->mBallPos.y = app->mBall->mRadius;

			if (mathUtil::abs(app->mBall->mBallVector.y) < 1.0f)
				app->mBall->mBallVector.y = 0.0f;

			app->mBall->mBallVector.y *= -0.75f;

			app->mBall->mBallVector.x *= 0.995f;
			app->mBall->mBallVector.z *= 0.995f;

			float vSpeedOffset = deltaTime * 180.0f  * factor * (1.0f - mathUtil::abs(aimX / 90.0f));

			if (vSpeedOffset < 0.0)
				vSpeedOffset = 0.0;

			app->mBall->verticalSpeed += vSpeedOffset;


			mUstDirek = false;

			aimX *= 0.975;
		}


		if(app->mBall->verticalSpeed > 5)
			app->mBall->verticalSpeed = 5;



		if(app->mBall->verticalSpeed > horLen * 3.14)
			app->mBall->verticalSpeed = horLen * 3.14;



		// yercekimi
		if (app->mBall->mBallPos.y > app->mBall->mRadius && (app->mBall->mBallVector.y != 0.0f || (mTopNetCount > 0)))
		{
			app->mBall->mBallVector.y -= (9.8f - (horLen / 80.0f) * 9.8f) * deltaTime;
		}


		// falso
		if (horLen > 2.0f && mReplayData->mBallWayList.size() > 10)
		{

			if (mTopNetCount > 0 && fromTopReverseNets)
			{
				aimX = 0;
			}
			else
			{
				matrix mat;

				float falsoAngle = mathUtil::degreesToRadians(aimX);
				// max 15 min 
				mat.rotateY( falsoAngle * 0.1f *  deltaTime * (horLen / app->mMaxShotSwerve));
				vec3 falsoVec;
				falsoVec.x = app->mBall->mBallVector.x;
				falsoVec.y = 0.0f;
				falsoVec.z = app->mBall->mBallVector.z;
				falsoVec = mathUtil::transformVec3(falsoVec, mat);
				app->mBall->mBallVector.x = falsoVec.x;
				app->mBall->mBallVector.z = falsoVec.z;
			}
		}



		// transform setleme
		app->mBall->mBallVerticalAngle += app->mBall->verticalSpeed;
		app->mBall->mBallHorizontalAngle += deltaTime * (-aimX * cosAimY) * 8.0f * factor;

		vec3 rotAxis;
		rotAxis.x = app->mBall->mBallVector.z;
		rotAxis.y = 0;
		rotAxis.z = -app->mBall->mBallVector.x;
		rotAxis.normalize();


		matrix matv;
		matv.rotateWithAxis(rotAxis, mathUtil::degreesToRadians(-app->mBall->mBallVerticalAngle));

		matrix matBall;
		matBall.rotateY(mathUtil::degreesToRadians(-app->mBall->mBallHorizontalAngle));


		matBall = matv * matBall;
		matBall.m[12] = app->mBall->mBallPos.x;
		matBall.m[13] = app->mBall->mBallPos.y;
		matBall.m[14] = app->mBall->mBallPos.z;

		mReplayData->mBallWayList.push_back(matBall);



		calculateCross();

		calculateNets();

		calculateGoal();

		calculateBackPanel();

		if (app->mGameMode != footballCraftApp::HitTargetsMode)
		{
			calculateGoalKeeper(deltaTime);

			sphere sp1, sp2;
			sp1.mRadius = sp2.mRadius = app->mBall->mRadius * 1.75f;
			sp1.mPosition = app->mBall->mBallPos;
			sp2.mPosition = app->mBall->mBallPreviousPos;

			vec3 gkPos = mReplayData->mGoalKeeperPosList[mReplayData->mGoalKeeperPosList.size() - 1];
			if (!mGoalKeeperCollided && mathUtil::abs(app->mBall->mBallPos.z - gkPos.z) < 1.0f  * app->mGoalKeeper->mSize && mathUtil::abs(app->mBall->mBallPos.x - gkPos.x) < 3.5f * app->mGoalKeeper->mSize &&
				app->mBall->mBallPos.y < 3.0f && !mLinePassed)
			{

				collisionResult res = collisionTester::testContinuousSphereModel(sp1, sp2, app->mPlayerGraphics->mGoalKeeperPhyModel);
				if (res.collided == true)
				{
					mReplayData->mGoalKeeperSaved = true;
					mGoalKeeperCollided = true;

					app->mBall->verticalSpeed = 0.0;

					float Ilen = app->mBall->mBallVector.length();

					vec3 t1 = app->mBall->mBallVector;
					t1.x *= -0.075;
					t1.z *= -0.075;
					t1.y = 0.0;
					if (app->mPlayerGraphics->mGoalKeeperPhyModel->getMesh(0)->getActiveAnimationId() == GoalKeeperSaveLeftUp ||
						app->mPlayerGraphics->mGoalKeeperPhyModel->getMesh(0)->getActiveAnimationId() == GoalKeeperSaveLeftDown)
					{
						t1.x = Ilen * 0.075;
						t1.z = 0;
					}
					if (app->mPlayerGraphics->mGoalKeeperPhyModel->getMesh(0)->getActiveAnimationId() == GoalKeeperSaveRightUp ||
						app->mPlayerGraphics->mGoalKeeperPhyModel->getMesh(0)->getActiveAnimationId() == GoalKeeperSaveRightDown)
					{
						t1.x = -Ilen * 0.075;
						t1.z = 0;
					}
					vec3 N = res.collidedNor;
					N.normalize();
					vec3 I = app->mBall->mBallVector;

					I.normalize();

					vec3 R = I - (N * (I * N)) * 2.0f;

					vec3 t2 = R * (Ilen * 0.125);

					vec3 t3 = app->mBall->mBallVector;
					t3.x *= -0.075;
					t3.z *= -0.075;


					app->mBall->mBallVector = t1 + t2 + t3;
					//app->mBall->mBallVector.x *= -0.25f;
					//app->mBall->mBallVector.z *= -0.25f;

				}
			}

			sp1.mRadius = sp2.mRadius = app->mBall->mRadius * 2.0f;
			for (int d = 0; d < mReplayData->mReplayRawData.mNumberOfDefenders; d++)
			{
				calculateDefenders(deltaTime, d);

				vec3 difd = app->mDefender->mPosList[d] - app->mBall->mBallPos;
				difd.y = 0.0f;
				float difdl = difd.length();
				if (!mDefenderCollided && difdl <= 0.45f && app->mBall->mBallPos.y < 3.0f)
				{
					collisionResult res = collisionTester::testContinuousSphereModel(sp1, sp2, app->mPlayerGraphics->mDefenderPhyModel);
					if (res.collided == true)
					{
						mDefenderCollided = true;

						app->mBall->verticalSpeed = 0.0;

						float Ilen = app->mBall->mBallVector.length();

						vec3 t1 = app->mBall->mBallVector;
						t1.x *= -0.075;
						t1.z *= -0.075;
						t1.y = 0.0;

						vec3 N = res.collidedNor;
						N.normalize();
						vec3 I = app->mBall->mBallVector;

						I.normalize();

						vec3 R = I - (N * (I * N)) * 2.0f;

						vec3 t2 = R * (Ilen * 0.125);

						vec3 t3 = app->mBall->mBallVector;
						t3.x *= -0.075;
						t3.z *= -0.075;

						app->mBall->mBallVector = t1 + t2 + t3;
					}
				}
			}
		}
		else
		{
			sphere sp1, sp2;
			sp1.mRadius = sp2.mRadius = app->mBall->mRadius * 2.0f;
			sp1.mPosition = app->mBall->mBallPos;
			sp2.mPosition = app->mBall->mBallPreviousPos;

			if (!mTargetHitted && app->mBall->mBallPos.z > 51.0f && !mLinePassed)
			{
				collisionResult res = collisionTester::testContinuousSphereModel(sp1, sp2, app->mTargetModel->mTargetModel);
				if (res.collided == true)
				{
					mTargetHitted = true;
					mReplayData->mTargetIndex = gReplayLenght - count;
				}
			}
			else if (!mTargetHitted && mLinePassed && !hitTargetFirstIndex)
			{
				mReplayData->mTargetIndex = gReplayLenght - count;
				hitTargetFirstIndex = true;
			}


		}



	}



	app->mBall->mBallModel->setTransform(matStart);
	app->mBall->mBallPos.x = matStart.m[12];       
	app->mBall->mBallPos.y = matStart.m[13];
	app->mBall->mBallPos.z = matStart.m[14];

	calculateShotScore();
}




void shotCalculator::calculateGoal()
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);

	if( app->mBall->mBallPos.z >= app->mSoccerField->mSoccerFieldLenght / 2.0f + app->mBall->mRadius)
		mLinePassed = true;

	if( app->mBall->mBallPos.z >= app->mSoccerField->mSoccerFieldLenght / 2.0f - app->mBall->mRadius)
	{

		if( app->mBall->mBallPos.z < app->mSoccerField->mSoccerFieldLenght / 2.0f + agdepth - app->mBall->mRadius * 2.0f)
		{
			if(mathUtil::abs(app->mBall->mBallPos.x) <= (app->mSoccerField->mSoccerGoalWidth / 2.0f) &&
				app->mBall->mBallPos.y <= app->mSoccerField->mSoccerGoalHeight &&
				app->mBall->mBallPos.z >= (app->mSoccerField->mSoccerFieldLenght / 2.0f + app->mBall->mRadius) &&
				!fromReverseNets)
			{
				if (mReplayData->mShotEndRegion != SoccerGoalRegion)
					mReplayData->mGoalPos = app->mBall->mBallPos;
				mReplayData->mShotEndRegion = SoccerGoalRegion;
				mUstDirek = false;
				mLeftDirek = false;
				mRightDirek = false;				
			}

			if (fromNets && !fromReverseNets)
			{
				if (mReplayData->mShotEndRegion != SoccerGoalRegion)
					mReplayData->mGoalPos = app->mBall->mBallPos;
				mReplayData->mShotEndRegion = SoccerGoalRegion;
				mUstDirek = false;
				mLeftDirek = false;
				mRightDirek = false;				
			}
		}
	}
}

void shotCalculator::calculateNets()
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);

	sphere sp1;
	sp1.mRadius = app->mBall->mRadius;


	if (app->mBall->mBallPos.z >= (app->mSoccerField->mSoccerFieldLenght / 2.0f) - app->mBall->mRadius + app->mSoccerField->mGoalDirekRadius * 2.0f)
	{		

		for (int iter = 1; iter <= 5; iter++)
		{
			float t = ((float)(iter)) * 0.2f; 
			vec3 localBallPos = app->mBall->mBallPos * t + app->mBall->mBallPreviousPos * (1.0f - t);
			sp1.mPosition = localBallPos;


			if (mLeftNetCount == 0 && !mLeftDirek)
			{				
				if (collisionTester::testSphereMesh(sp1, mSolAgMesh) == true)
				{
					mLeftNetCount = 1;

					//LOGE("sol ag index %i", mCurrentIndex);
					//LOGE("sol ag %f, %f", app->mBall->mBallPreviousPos.x, app->mBall->mBallPreviousPos.z);
					//LOGE("sol ag %f, %f", app->mBall->mBallPos.x, app->mBall->mBallPos.z);
					if (app->mBall->mBallVector.x > 0.0f)
						fromReverseNets = true;
					else
						fromNets = true;

					app->mBall->verticalSpeed = 0.0;
				}
			}
			if (mRightNetCount == 0 && !mRightDirek)			
			{
				if (collisionTester::testSphereMesh(sp1, mSagAgMesh) == true)	
				{
					mRightNetCount = 1;

					//LOGE("sag ag : %i", mCurrentIndex);
					if (app->mBall->mBallVector.x < 0.0f)
						fromReverseNets = true;
					else
						fromNets = true;

					app->mBall->verticalSpeed = 0.0;

				}
			}
			if (mBackNetCount == 0)
			{
				if (collisionTester::testSphereMesh(sp1, mArkaAgMesh) == true)				
				{
					mBackNetCount = 1;



					//LOGE("arka ag : %i", mCurrentIndex);
					//LOGE("vectorx : %f", app->mBall->mBallVector.x);
					if (app->mBall->mBallVector.z < 0.0f)
						fromReverseNets = true;
					else
						fromNets = true;

					app->mBall->verticalSpeed = 0.0;

				}
			}
			if (mTopNetCount == 0 && !mUstDirek)
			{
				if (collisionTester::testSphereMesh(sp1, mUstAgMesh) == true)
				{
					mTopNetCount = 1;					


					if (app->mBall->mBallVector.y < 0.0f && app->mBall->mBallPreviousPos.y > app->mSoccerField->mSoccerGoalHeight + app->mSoccerField->mGoalDirekRadius)
					{
						//LOGE("ust ag ters");
						app->mBall->mBallPos.y = app->mSoccerField->mSoccerGoalHeight + app->mSoccerField->mGoalDirekRadius + app->mBall->mRadius * 2.0f;
						fromReverseNets = true;
						fromTopReverseNets = true;
					}
					else
					{
						//LOGE("ust ag ");
						fromNets = true;
						fromTopNets = true;
					}

					app->mBall->verticalSpeed = 0.0;

				}
			}


		}



	}





	if((mRightNetCount > 0 && mRightNetCount < 7) ||
		(mLeftNetCount > 0 && mLeftNetCount < 7) ||
		(mBackNetCount > 0 && mBackNetCount < 7))
	{
		if (mReplayData->mFirstTouchSoccerGoalIndex == -1)
			mReplayData->mFirstTouchSoccerGoalIndex =  gReplayLenght - mCurrentIndex;

		if (mRightNetCount > 0 && mRightNetCount < 7)
			mRightNetCount++;
		if (mLeftNetCount > 0 && mLeftNetCount < 7)
			mLeftNetCount++;
		if (mBackNetCount > 0 && mBackNetCount < 7)
			mBackNetCount++;

		app->mBall->mBallVector.x *= 0.6f;
		app->mBall->mBallVector.z *= 0.6f;

		if (app->mBall->mBallVector.y > 0.0f && !fromTopReverseNets)
			app->mBall->mBallVector.y *= 0.6f;

		if ((mRightNetCount == 4 || mLeftNetCount == 4) && !fromTopReverseNets)
		{
			app->mBall->mBallVector.x *= -1.0f;			
		}
		if (mBackNetCount == 4 && (!fromTopReverseNets || mAdvertisementCheckFinished))
		{
			app->mBall->mBallVector.z *= -1.0f;
		}
	}

	if(mTopNetCount > 0 && mTopNetCount < 7 && !fromTopReverseNets)
	{
		if (mReplayData->mFirstTouchSoccerGoalIndex == -1)
			mReplayData->mFirstTouchSoccerGoalIndex = gReplayLenght - mCurrentIndex;

		if (mTopNetCount > 0 && mTopNetCount < 7)
			mTopNetCount ++;

		app->mBall->mBallVector.x *= 0.9f;
		app->mBall->mBallVector.z *= 0.9f;

		if (app->mBall->mBallVector.y > 0.0f)
			app->mBall->mBallVector.y *= 0.6f;

		if (mTopNetCount == 4 && app->mBall->mBallVector.y > 0.0f)
		{
			app->mBall->mBallVector.y *= -1.0f;										
		}


	}

	if(mTopNetCount > 0 && mTopNetCount < 7 && fromTopReverseNets)
	{
		if (mReplayData->mFirstTouchSoccerGoalIndex == -1)
			mReplayData->mFirstTouchSoccerGoalIndex =  gReplayLenght - mCurrentIndex;

		if (mTopNetCount > 0 && mTopNetCount < 7)
			mTopNetCount ++;

		app->mBall->mBallVector.x *= 0.9f;
		app->mBall->mBallVector.z *= 0.9f;	

		if (app->mBall->mBallVector.y < 0.0f)
			app->mBall->mBallVector.y *= 0.6f;

		if (mTopNetCount == 4 && app->mBall->mBallVector.y < 0.0f)
		{
			app->mBall->mBallVector.y *= -1.0f;										
		}

		if (!mAdvertisementCheckFinished)
			mReturningTopNets = false;
	}

	else if (fromTopReverseNets && mTopNetCount >= 7 && app->mBall->mBallPos.y < app->mSoccerField->mSoccerGoalHeight + app->mSoccerField->mGoalDirekRadius + app->mBall->mRadius * 2.0f && app->mBall->mBallVector.y <= 0.0f &&
		app->mBall->mBallPos.z >  app->mSoccerField->mSoccerGoalWidth / 2.0f + app->mSoccerField->mGoalDirekRadius && app->mBall->mBallPos.z < (app->mSoccerField->mSoccerFieldLenght / 2.0f) + agdepth + app->mBall->mRadius &&
		mathUtil::abs(app->mBall->mBallPos.x) < app->mSoccerField->mSoccerGoalWidth / 2.0f + app->mSoccerField->mGoalDirekRadius + app->mBall->mRadius * 2.0f)
	{
		if (mReplayData->mFirstTouchSoccerGoalIndex == -1)
			mReplayData->mFirstTouchSoccerGoalIndex =  gReplayLenght - mCurrentIndex;

		if ((!mReturningTopNets && !mAdvertisementCheckFinished) || (mReturningTopNets && mAdvertisementCheckFinished))
		{
			app->mBall->mBallPos.y = app->mSoccerField->mSoccerGoalHeight + app->mSoccerField->mGoalDirekRadius + app->mBall->mRadius * 2.0f;
			app->mBall->mBallVector.y = 0.0;
		}
	}
}


void shotCalculator::calculateCross()
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);

	float direkPosz = app->mSoccerField->mSoccerFieldLenght / 2.0f + app->mSoccerField->mGoalDirekRadius;



	if( app->mBall->mBallPos.z >= app->mSoccerField->mSoccerFieldLenght / 2.0f - app->mBall->mRadius)
	{

		if( app->mBall->mBallPos.z < app->mSoccerField->mSoccerFieldLenght / 2.0f + agdepth - app->mBall->mRadius * 2.0f)
		{

			bool direkFound = false;
			for (int iter = 1; iter <= 5; iter++)
			{
				float t = ((float)(iter)) * 0.2f; 
				vec3 localBallPos = app->mBall->mBallPos * t + app->mBall->mBallPreviousPos * (1.0f - t);

				if(mathUtil::abs(localBallPos.x) <= app->mSoccerField->mSoccerGoalWidth / 2.0f &&
					localBallPos.y <= app->mSoccerField->mSoccerGoalHeight &&
					localBallPos.z >= app->mSoccerField->mSoccerFieldLenght / 2.0f + app->mBall->mRadius )
				{

				}
				else if(localBallPos.z < app->mSoccerField->mSoccerFieldLenght / 2.0f + 2.0f * app->mSoccerField->mGoalDirekRadius + app->mBall->mRadius && 
					mathUtil::abs(localBallPos.x) <= app->mSoccerField->mSoccerGoalWidth / 2.0f + 2.0f * (app->mSoccerField->mGoalDirekRadius + app->mBall->mRadius) &&
					localBallPos.y <= app->mSoccerField->mSoccerGoalHeight + 2.0f * (app->mSoccerField->mGoalDirekRadius + app->mBall->mRadius))
				{

					//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////				
					if (localBallPos.y > app->mSoccerField->mSoccerGoalHeight )
					{
						if (!mUstDirek)
						{
							float direkPos = (app->mSoccerField->mSoccerGoalHeight + app->mSoccerField->mGoalDirekRadius + app->mBall->mRadius);

							vec3 N;
							N.x = 0.0f;
							N.y = -(direkPos - localBallPos.y) / (app->mSoccerField->mGoalDirekRadius + app->mBall->mRadius);
							N.z = -(direkPosz - localBallPos.z) / (app->mSoccerField->mGoalDirekRadius + app->mBall->mRadius);

							if (N.y * N.y + N.z * N.z <= 1.0f)
							{
								vec3 dirpos;
								dirpos.set(localBallPos.x, direkPos, direkPosz);

								vec3 revDir = dirpos - localBallPos;
								revDir.x = 0.0f;
								revDir.normalize();
								vec3 hitPos;
								hitPos.x = localBallPos.x;
								hitPos.y = direkPos - revDir.y * (app->mSoccerField->mGoalDirekRadius + app->mBall->mRadius + 0.01f);								
								hitPos.z = direkPosz - revDir.z * (app->mSoccerField->mGoalDirekRadius + app->mBall->mRadius + 0.01f);

								N.normalize();

								vec3 I = app->mBall->mBallVector;
								float Ilen = app->mBall->mBallVector.length();
								I.normalize();

								vec3 R = I - (N * (I * N)) * 2.0f;

								app->mBall->mBallVector = R * (Ilen * 0.7f);


								direkFound = true;
								mUstDirek = true;
								mPointTopDirek = true;
								mDirek ++;
								mDirekIndex = mCurrentIndex;

								if (mReplayData->mFirstDirekIndex < 0)
									mReplayData->mFirstDirekIndex = gReplayLenght - mCurrentIndex;

								//LOGE("ust direk : %i", mDirekIndex);
								app->mBall->mBallPos = hitPos;
								app->mBall->verticalSpeed = 0.0;
								break;
							}
						}
					}
					else
					{
						mUstDirek = false;
					}

					if (localBallPos.y <= app->mSoccerField->mSoccerGoalHeight + (app->mSoccerField->mGoalDirekRadius + app->mBall->mRadius) * 2.0f)
					{

						if (localBallPos.x > app->mSoccerField->mSoccerGoalWidth / 2.0f)
						{
							if(!mRightDirek)
							{
								float direkPos = (app->mSoccerField->mSoccerGoalWidth / 2.0f + app->mSoccerField->mGoalDirekRadius + app->mBall->mRadius);

								vec3 N;
								N.x =  -(direkPos - localBallPos.x) / (app->mSoccerField->mGoalDirekRadius + app->mBall->mRadius);
								N.y = 0.0f;
								N.z = -(direkPosz - localBallPos.z) / (app->mSoccerField->mGoalDirekRadius + app->mBall->mRadius);



								if (N.x * N.x + N.z * N.z <= 1.0f)
								{
									vec3 dirpos;
									dirpos.set(direkPos, localBallPos.y, direkPosz);

									vec3 revDir = dirpos - localBallPos;
									revDir.y = 0.0f;
									revDir.normalize();
									vec3 hitPos;
									hitPos.x = direkPos - revDir.x * (app->mSoccerField->mGoalDirekRadius + app->mBall->mRadius + 0.01f);
									hitPos.y = localBallPos.y;
									hitPos.z = direkPosz - revDir.z * (app->mSoccerField->mGoalDirekRadius + app->mBall->mRadius + 0.01f);


									N.normalize();

									vec3 I = app->mBall->mBallVector;
									float Ilen = app->mBall->mBallVector.length();
									I.normalize();

									vec3 R = I - (N * (I * N)) * 2.0f;

									app->mBall->mBallVector = R * (Ilen * 0.7f);

									direkFound = true;
									mRightDirek = true;
									mPointRorLDirek = true;
									mDirek ++;
									mDirekIndex = mCurrentIndex;

									//LOGE("right direk : %i", mDirekIndex);
									if (mReplayData->mFirstDirekIndex < 0)
										mReplayData->mFirstDirekIndex = gReplayLenght - mCurrentIndex;
									app->mBall->mBallPos = hitPos;
									app->mBall->verticalSpeed = 0.0;
									break;
								}
							}
						}
						else
						{
							mRightDirek = false;
						}

						if (localBallPos.x < -app->mSoccerField->mSoccerGoalWidth / 2.0f)
						{
							if (!mLeftDirek)
							{
								float direkPos = -(app->mSoccerField->mSoccerGoalWidth / 2.0f + app->mSoccerField->mGoalDirekRadius + app->mBall->mRadius);

								vec3 N;
								N.x =  -(direkPos - localBallPos.x) / (app->mSoccerField->mGoalDirekRadius + app->mBall->mRadius);
								N.y = 0.0f;
								N.z = -(direkPosz - localBallPos.z) / (app->mSoccerField->mGoalDirekRadius + app->mBall->mRadius);


								if (N.x * N.x + N.z * N.z <= 1.0f)
								{

									vec3 dirpos;
									dirpos.set(direkPos, localBallPos.y, direkPosz);

									vec3 revDir = dirpos - localBallPos;

									revDir.y = 0.0f;
									revDir.normalize();
									vec3 hitPos;
									hitPos.x = direkPos - revDir.x * (app->mSoccerField->mGoalDirekRadius + app->mBall->mRadius + 0.01f);
									hitPos.y = localBallPos.y;
									hitPos.z = direkPosz - revDir.z * (app->mSoccerField->mGoalDirekRadius + app->mBall->mRadius + 0.01f);

									N.normalize();

									vec3 I = app->mBall->mBallVector;
									float Ilen = app->mBall->mBallVector.length();
									I.normalize();

									vec3 R = I - (N * (I * N)) * 2.0f;

									app->mBall->mBallVector = R * (Ilen * 0.7f);

									direkFound = true;
									mLeftDirek = true;
									mPointRorLDirek = true;
									mDirek ++;
									mDirekIndex = mCurrentIndex;

									//LOGE("left direk : %i", mDirekIndex);
									if (mReplayData->mFirstDirekIndex < 0)
										mReplayData->mFirstDirekIndex = gReplayLenght - mCurrentIndex;
									app->mBall->mBallPos = hitPos;
									app->mBall->verticalSpeed = 0.0;
									break;
								}
							}

						}
						else
						{
							mLeftDirek = false;
						}
					}

					//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////				
				}					
			}	
			if(!direkFound)
			{
				mUstDirek = false;
				mLeftDirek = false;
				mRightDirek = false;
			}	
			else if (mReplayData->mFirstTouchSoccerGoalIndex == -1)
				mReplayData->mFirstTouchSoccerGoalIndex =  gReplayLenght - mCurrentIndex;
		}
	}

}

void shotCalculator::calculateBackPanel()
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);

	static bool onAdverTemas = false;
	static bool onSupTemas = false;

	//if(!mAdvertisementCheckFinished)
	{
		sphere sp1;
		sp1.mRadius = app->mBall->mRadius * 1.25f;
		sp1.mPosition = app->mBall->mBallPos;

						
		if (collisionTester::testSphereMesh(sp1, mBackPanelFrontMesh) == true && onAdverTemas == false)
		{
			mAdvertisementCheckFinished = true;
			app->mBall->mBallVector.x *= 0.5f;
			app->mBall->mBallVector.z *= -0.5f;			
			onAdverTemas = true;
			app->mBall->verticalSpeed = 0.0;			
		}
		else
		{
			onAdverTemas = false;
		}
		
		if (collisionTester::testSphereMesh(sp1, mBackPanelBackMesh) == true && onAdverTemas == false)
		{
			mAdvertisementCheckFinished = true;
			app->mBall->mBallVector.x *= 0.5f;
			app->mBall->mBallVector.z *= -0.5f;			
			onAdverTemas = true;
			app->mBall->verticalSpeed = 0.0;			
		}
		else
		{
			onAdverTemas = false;
		}
	}

	//if (mAdvertisementCheckFinished)
	{
		//if(!mSupporterCheckFinished)
		{
			if(app->mBall->mBallPos.z >= app->mSoccerField->mSoccerFieldLenght / 2.0f + 10.0f && app->mBall->mBallVector.z >= 0.0 && onSupTemas == false)
			{
				mSupporterCheckFinished = true;
				app->mBall->mBallVector.x *= 0.4f;
				app->mBall->mBallVector.z *= -0.4f;
				onSupTemas = true;
				app->mBall->verticalSpeed = 0.0;
			}
			else
			{
				onSupTemas = false;
			}
		}		
	}

}
