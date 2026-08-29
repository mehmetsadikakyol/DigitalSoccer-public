#pragma once

#include "../msA/Engine/engine.h"
#include "gui.h"
#include "soccerField.h"
#include "ball.h"
#include "scoreBoard.h"
#include "shotInputs.h"
#include "goalKeeper.h"
#include "aim.h"
#include "sign.h"
#include "player.h"
#include "multiPlayer.h"
#include "playerGraphics.h"
#include "shotCalculator.h"
#include "defender.h"
#include "timer.h"
#include "gameModeManager.h"
#include "profile.h"
#include "replayManager.h"
#include "targetModel.h"
#include "../msA/Util/bitmapInterface.h"
#include "stage.h"
#include "matchScreen.h"

#define PRIZE_ENABLED_FOR_RATE 1

struct profilePicture
{
public:
	profilePicture()
	{
		mAvatarTexture = NULL;
		mTextureBuffer = NULL;
		mTextureBufferSize = 0;
	}

	texture* mAvatarTexture;
	std::string mOwnerid;
	std::string mNickName;
	int mTextureBufferSize;
	unsigned char* mTextureBuffer;
};

	

class footballCraftApp : public msAgame
{
	
public:

 enum {
	NoStatus				= 0,						
	InitStatus				= 1,
	ShotDecideStatus		= 2,					
	ShotConfirmedStatus		= 3,
	ShotStartedStatus		= 4,
	ShotEndedStatus			= 5,
	MenuStatus				= 6,
	ReplayStatus			= 7,
	ReplayStartedStatus		= 8,
	LoadingStatus			= 9,
	WaitingNetworkStatus	= 10,
	ShotWatchStatus			= 11,
	
		};
		
  enum LoadType {
	GameLoading				= 0,						
	ReplayLoading			= 1,
	
		};

    enum ReplayType {
	WorldReplay				= 0,						
	TodaysReplay			= 1,
	PlayerReplay			= 2,
		};

	  enum TutorialStatus
	  {
		TutorialStatusWelcome		= 0,						
		TutorialStatusTurn			= 1,
		TutorialStatusBallPoint		= 2,
		TutorialStatusPower			= 3,
		TutorialStatusShootConfirm	= 4,
	  };
		
enum {
	NoResion					= 0,						
	ShowMatchScoreReason		= 1,					
	ShowNewMatchReason			= 2,
		};
		
enum {
	NoGameMode					= 0,						
	TournamentMode				= 1,					
	WallKickMode				= 2,					
	HitTargetsMode				= 3,
	FreeShotsMode				= 4,
	SurvivalMode				= 5,
	OnlineMode					= 6,
	TutorialMode				= 7,
	CustonDistanceMode			= 8,
		};
		
enum ParticipantMode
{
	ParticipantModeAuto			= 0,
	ParticipantModeInvite		= 1,

};
	
		
	profile* mProfile;
	
	int mExitMatchWanted;
	int mMenuWanted;
	int mGameMode;
	int mGameStatus;
	int mGameDifficulty;
	int mGameDistanceDifficulty;
	
	bool mColorsChosen;
	bool mSkinColorsChosen;
	
	int mCurrentLeftFoot;
	int mCurrentShootType;

	int mCurrentShotPowerStars;
	int mCurrentSwerveStars;
	int mCurrentPokerFaceStars;

	int mCurrentKeeperSizeStars;
	int mCurrentKeeperSpeedStars;
	int mCurrentKeeperAnticipitationStars;

	float mMaxShotPower;
	float mMaxShotSwerve;
	float mMaxDecisionWaitTime;

	bool mSurfaceDirty;
	
	
	float mShotLifeTime;
	
	float mShotVelocity;
	
	bool mBackButtonEnable;
	bool mShowAds;

	stageRawData mCurrentStage;

	int mCurrentStageIndex;
	
	int mInitReason;
	bool mPlaying;
	bool mGameResourcesLoaded;
	bool mActionSoundPlayed;
	bool mActionSoundPlayed2;

	int mLoadingPercent; 

	TutorialStatus mCurrentTutorialStatus;
	
	footballCraftApp();
	 
	virtual void prestep();
	 
	virtual void step();
	
	virtual void poststep();
	
	virtual void restoreGPUdatas();

	virtual void initGPU();

	virtual void init(int w, int h);	
	
	virtual void load();	
	
	virtual void backPressed();
	
	virtual void onTouchDown(touchManager* tm);
	
	virtual void onTouchMove(touchManager* tm);
	
	virtual void onTouchUp(touchManager* tm);

	virtual int getGameStatus();

	virtual void setGameStatus(int status);
			
	virtual void startPlay();

	virtual void playInitSound();
	
	stageRawData loadStage(std::string filename, int difficulty);

	void refreshNewStage();

	void saveStage(stageRawData stage, std::string filename);

	void prepareStage(int index, bool createTextures = true);
	
	virtual void surfaceCreated();

	virtual void onSensorChanged(touchManager* tm);

	virtual void renderPreBuffers();

	virtual void processNetwork();

	virtual void postProcessNetwork();

	virtual bool canResume();
    
    virtual void resume();

    virtual bool phyCanStep();

	virtual void setSurfaceDirty();

	void refreshMenuCamera();

	void loadSoundResources();

	void reloadNickNameTexture();
	
	void exitMatch();
	
	void exitApp();
	
	void shotOk();

	std::vector<profilePicture> mProfilePictures;

	std::vector<vec3> generateTutorialPositions(int numdefs);

	std::vector<vec3> generateWallKickPositions(int numdefs);

	std::vector<vec3> generatePenaltyPositions(int numdefs);
	
	std::vector<vec3> generateRandomShootsPositions(int numdefs, float distoffset, bool customoffset = false);

	std::vector<vec3> generateMixedPositions(int numdefs);

	replayRawData getReplayInfo(const char* fileName);
	
	void saveReplaysFromProfile();

	bool saveReplay(const char* fileName);

	bool saveReplay(const char* fileName, int repsize, unsigned char* repdata);
	
	bool loadReplay(const char* fileName);
	
	void enableMenu();
	
	void disableMenu();
	
	void loadGameResources();

	void startReplay();

	void prepareTournament();
	
	void prepareOnlineMode();

	void prepareWallKick();
	
	void prepareHitTargets();
	
	void prepareFreeShots();

	void prepareCustomDistance();

	void prepareSurvival();	

	void prepareTutorialMode();

	void prepareReplay();
    
    void createColorTextures(bool onlyPlayer);
  
    void prepareNewOnline();
    
	void startLoading();

	void reloadRivalNickNameTexture();

	void showInterstitialAds();

	void updateAchivementStatus();

	matrix calculatePlayerShootOffsetTransform(bool fromreplay = false);

	matchScreen* mMatchScreen;
    
	engine* mEngine;
	
	gui* mGui;
	
	soccerField* mSoccerField;
	
	ball* mBall;
	
	shotInputs* mShotInputs;
	
	goalKeeper* mGoalKeeper;
	
	player* mPlayer;

	aim* mAim;

	sign* mSign;

	shotCalculator* mShotCalculator;

	defender* mDefender;

	multiPlayer* mMultiPlayer;

	int mRemainingShoots;
	int mSurvivalGoalCount;

	bool mShowMatchResult;
	bool mPlayedLastLevel;

	bool mShotConfirmed;

	int mStrikesInARow;
	int mGoalsInARow;
	
	bool mActionAnimStarted;
	float mActionStartOffset;
	
	bool mNickTextureDirty;
	
	int mNickTextureBufferSize;
	
	unsigned char* mNickTextureBuffer;

	int mRivalNickTextureBufferSize;
	
	unsigned char* mRivalNickTextureBuffer;
	
	ParticipantMode mParticipantMode;

	float mAutoMatchTimer;

	label* labelAutoMatchTimer;

	timer* mTimer;
	
	gameModeManager* mGameModeManager;
	
	replayManager* mReplayManager;
	
	targetModel* mTargetModel;
	
	scoreBoard* mScoreBoard;

	playerGraphics* mPlayerGraphics;
	
	LoadType mLoadType;
	ReplayType mReplayType;
	int mReplayIndex;

	int mPurchasedStars;
	
	int mProVersion;

	bool mUsePhoto;
    
    std::string mCountry;	
    std::string mRivalCountry;

	std::wstring mTeamName;
	std::wstring mRivalTeamName;
		
	bool mStopReplayWanted;
	bool mReplayIniting;
	
	bool mReplayStoppedByUser;
	int mSignedIn;

    int reqExit;
    int reqHandleInvites;
    int reqInvite;
    int reqDisconnect;
    int reqSignOperation;
    int reqAutoMatch;
    int reqHighScores;
    int reqCheckAchivements;
    int reqInAppProduct;
    int reqLikePages;	
    int reqWatchVideo;
    int reqMoreapps;
    int reqBanner;
    int reqInterstitial;
    int statusDataReady;

    int mNickNameEditTextCheckRequest;
    int mNickNameEditTextVisibilityRequest;
    int mTeamNameEditTextVisibilityRequest;

	float mMenuYaw;
	float mMenuPitch;

	stillConnectedNetworkInfo mUserStillConnectedNetworkInfo;

	initNetworkInfo mUserInitNetworkInfo;
	shotConfirmNetworkInfo mUserShotConfirmNetworkInfo;

	initNetworkInfo mRivalInitNetworkInfo;
	shotConfirmNetworkInfo mRivalShotConfirmNetworkInfo;

	bool mMatchNetworkDataReady;

	int mMultiplayerCurrentShotIndex;

	bool mUserPlayerTurn;

	bool mUserIsServer;

	bool mIsCpuMultiplayer;

	void setOwnerNetworkId(std::string val);

	std::string mOwnerNetworkId;

	float mShootConnectionWaitTimer;

	bool mRivalLeaved;

	int mAdShowFrequency;
	int mAdShowCounter;

	int mSnapShotReplay;

	float mMenuAutoRotateTimer;
};

