
#include "interface.h"


#ifdef IS_IOS
#include <OpenGLES/ES2/gl.h>
#include <OpenGLES/ES2/glext.h>
#endif

#ifdef IS_ANDROID
#include <jni.h>
#include <android/log.h>
#include <GLES2/gl2.h>
#include <GLES2/gl2ext.h>
#endif


#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#include <stdio.h>
#include <sstream>



#include "../msA/Util/glUtil.h"
#include "../msA/Util/networkMessage.h"
#include "../msA/Util/profileRepository.h"

#include "../msA/Engine/engine.h"
#include "../msA/Graphics/shaderDB.h"



#include "footballCraftApp.h"
#include "localization.h"

bool gAppOpened = false;
msAgame* gApp = NULL;

#define MSG_MOBILE_ID							1
#define MSG_COUNTRY_CODE						2
#define MSG_SAVE_PATH							3
#define MSG_TIME								4

#define MSG_CUSTOM_TEXTBOX_TEXT					5
#define MSG_HIGH_SCORE_LISTS					6
#define MSG_EXIT_INFO							7
#define MSG_CUSTOM_TEXTBOX_CHECK				8
#define MSG_CURRENT_STATUS						9
#define MSG_CAN_NAVIGATE						10
#define MSG_SCORE_TYPE_1						11 // best goal score
#define MSG_SCORE_TYPE_2						12 // player todays best goal score
#define MSG_SCORE_TYPE_3						13 // best goal nickname
#define MSG_SCORE_TYPE_4						14 // best goal country
#define MSG_SCORE_TYPE_5						15 // player todays best goal nickname
#define MSG_CHECK_ACHIVEMENTS					16
#define MSG_LAST_PLAYED_DATE					17


#define MSG_CUSTOM_TEXTBOX_VISIBILITY			18
#define MSG_SHARE								19
#define MSG_SIGNED_IN							20
#define MSG_SIGN_OPERATION						21
#define MSG_SCORE_TYPE_6						22 // player todays best goal country
#define MSG_SCORE_TYPE_7						23 // best goal year
#define MSG_SCORE_TYPE_8						24 // best goal month
#define MSG_SCORE_TYPE_9						25 // best goal day
#define MSG_SCORE_TYPE_10						26 // player todays best goal year
#define MSG_SCORE_TYPE_11						27 // player todays best goal month
#define MSG_SCORE_TYPE_12						28 // player todays best goal day
#define MSG_CUSTOM_TEXTBOX2_TEXT				29
#define MSG_CUSTOM_TEXTBOX2_VISIBILITY			30

#define MSG_CHART_INITED						31
#define MSG_STORE_READY							32
#define MSG_STORE_IN_APP_ITEM1_PRICE			33
#define MSG_STORE_IN_APP_ITEM2_PRICE			34
#define MSG_STORE_IN_APP_ITEM3_PRICE			35
#define MSG_STORE_IN_APP_ITEM4_PRICE			36
#define MSG_STORE_IN_APP_ITEM5_PRICE			37
#define MSG_STORE_IN_APP_ITEM6_PRICE			38
#define MSG_LIKE_PAGES							39
#define MSG_WATCH_VIDEO							40
#define MSG_GOLD_PLUS							41
#define MSG_STORE_IN_APP_PRODUCT				42
#define MSG_ADD1_READY							43
#define MSG_ADD2_READY							44
#define MSG_PRO_VERSION							45
#define MSG_BANNER_ACTIVE						46
#define MSG_INTERSTITIAL						47
#define MSG_MARKET_BUT_ENABLE					48
//#define MSG_RATE_US								49
#define MSG_ADD3_READY							50
#define MSG_GAME_COUNT							51
//#define MSG_MOREAPPS_READY						52
#define MSG_MOREAPPS_REQ						53
#define MSG_OUT_TIME                            54
#define MSG_SAVE_LOAD                           55
#define MSG_ADD_FREQ                            56
#define MSG_SCORE_TYPE_18						57 // player's 10th (lowest) best goal score

#define MSG_AUTOMATCH_REQ						60
#define MSG_OWNER_NETWORK_ID					61
#define MSG_CREATE_GAME_FAILED					62
#define MSG_IS_CPU_MULTIPLAYER					63
#define MSG_STATUS_DATA_READY					64
#define MSG_USER_PLAYER_TURN					65
#define MSG_DISCONNECT_REQ						66
#define MSG_INVITE_REQ							67
#define MSG_PARTIPICANT_MODE					68
#define MSG_PREPARE_NEW_ONLINE					69
#define MSG_ONLINE_INVITES						70
#define MSG_HANDLE_INVITES						71
#define MSG_PEER_LEFT							72

#define MSG_SCORE_TYPE_13						73 // best survival
#define MSG_SCORE_TYPE_14						74 // best multiplayer
#define MSG_SCORE_TYPE_15						75 // total score
#define MSG_SCORE_TYPE_16						76 // goals in a row
#define MSG_SCORE_TYPE_17						77 // total shots

#define MSG_MULTIPLAYER_SHOT_INDEX				78

#define MSG_SHIRT_NUMBER                        80
#define MSG_RIVAL_SHIRT_NUMBER                  81
#define MSG_RIVAL_NICK_NAME		                82
#define MSG_GOLD_COUNT                          83
#define MSG_SKILL_COUNT                         84
#define MSG_PROFILE_DATA_SIZE                   85
#define MSG_SAVE								86
#define MSG_LOAD								87
#define MSG_SAVE_GAME_NAME						88
#define NETWORK_INIT_INFO_SIZE					89
#define SHOOT_CONFIRM_INFO_SIZE					90
#define REPLAY_DATA_0_SIZE                      91
#define REPLAY_DATA_1_SIZE                      92

#define MSG_DEVICE_QUALITY                      99
#define MSG_RESTORE_PURCHASES                   100
#define MSG_LANGUAGE_CODE                       101



#ifdef IS_ANDROID

extern "C" 
{
	JNIEXPORT void JNICALL Java_msA_Engine_game_createApp( JNIEnv * env, jobject obj, jstring pkgname );

	JNIEXPORT void JNICALL Java_msA_Engine_game_init(JNIEnv * env, jobject obj, jint width, jint height, jfloat density);

	JNIEXPORT void JNICALL Java_msA_Engine_game_step(JNIEnv * env, jobject obj);

	JNIEXPORT void JNICALL Java_msA_Engine_game_exit(JNIEnv * env, jobject obj);

	JNIEXPORT void JNICALL Java_msA_Engine_game_sendFloatData(JNIEnv * env, jobject obj, jint index, jfloat val);

	JNIEXPORT float JNICALL Java_msA_Engine_game_getFloatData(JNIEnv * env, jobject obj, jint index);

	JNIEXPORT void JNICALL Java_msA_Engine_game_sendIntData(JNIEnv * env, jobject obj, jint index, jint val);

	JNIEXPORT int JNICALL Java_msA_Engine_game_getIntData(JNIEnv * env, jobject obj, jint index);

	JNIEXPORT void JNICALL Java_msA_Engine_game_sendStringData(JNIEnv * env, jobject obj, jint index, jstring val);

	JNIEXPORT jstring JNICALL Java_msA_Engine_game_getStringData(JNIEnv * env, jobject obj, jint index);

	JNIEXPORT void JNICALL Java_msA_Engine_game_sendWideStringData(JNIEnv * env, jobject obj, jint index, jstring val);

	JNIEXPORT jstring JNICALL Java_msA_Engine_game_getWideStringData(JNIEnv * env, jobject obj, jint index);

	JNIEXPORT void JNICALL Java_msA_Engine_game_surfaceCreated(JNIEnv * env, jobject obj);

	JNIEXPORT void JNICALL Java_msA_Engine_game_updateInputManager( JNIEnv * env, jobject obj, jint action, jint pid, jfloat x, jfloat y, jfloat z);

	JNIEXPORT void JNICALL Java_msA_Engine_game_backPressed( JNIEnv * env, jobject obj);

	JNIEXPORT void JNICALL Java_msA_Engine_game_load( JNIEnv * env, jobject obj);

	JNIEXPORT void JNICALL Java_msA_Engine_game_pauseEngine( JNIEnv * env, jobject obj);

	JNIEXPORT void JNICALL Java_msA_Engine_game_resumeEngine( JNIEnv * env, jobject obj);

	JNIEXPORT void JNICALL Java_msA_Engine_game_sendPlateTexture( JNIEnv * env, jobject obj, jstring text);

	JNIEXPORT void JNICALL Java_msA_Engine_game_sendNetwotkData( JNIEnv * env, jobject obj, jbyteArray jbIn, jint size, jstring sender);

	JNIEXPORT jbyteArray JNICALL Java_msA_Engine_game_getNetwotkData( JNIEnv * env, jobject obj, jint index);

	JNIEXPORT void JNICALL Java_msA_Engine_game_sendAvatarTexture( JNIEnv * env, jobject obj, jbyteArray jbIn, jint size, jstring owner, jstring nick);

	JNIEXPORT void JNICALL Java_msA_Engine_game_sendAchivementStatus(JNIEnv * env, jobject obj, jint index, jint val);

	JNIEXPORT int JNICALL Java_msA_Engine_game_getAchivementStatus(JNIEnv * env, jobject obj, jint index);

	JNIEXPORT void JNICALL Java_msA_Engine_game_sendNickNameTexture( JNIEnv * env, jobject obj, jint index, jbyteArray jbIn, jint size);

	JNIEXPORT jbyteArray JNICALL Java_msA_Engine_game_getBestGoalReplayData( JNIEnv * env, jobject obj, jint index);

	JNIEXPORT void JNICALL Java_msA_Engine_game_sendHighScore( JNIEnv * env, jobject obj, jint index, jint id, jint score, jstring nickName, jstring country, jstring deviceId, jint year, jint month, jint day, jbyteArray replaydata, jint replaydatasize);

	JNIEXPORT void JNICALL Java_msA_Engine_game_saveHighScores( JNIEnv * env, jobject obj);

	JNIEXPORT void JNICALL Java_msA_Engine_game_sendSavedGame(JNIEnv * env, jobject obj, jint index, jstring saveddate, jstring filename);

	// injectCpuMatch()/injectCpuShot() are plain C++ (interface.h) that iOS calls directly -
	// Android's MultiplayerNetworkClient declares them as native methods, which needs a JNI
	// export of its own per platform, same as every other entry point in this block. Missing
	// here, so Java's call threw UnsatisfiedLinkError the moment CPU fallback kicked in.
	JNIEXPORT void JNICALL Java_msA_Engine_game_injectCpuMatch(JNIEnv * env, jobject obj);

	JNIEXPORT void JNICALL Java_msA_Engine_game_injectCpuShot(JNIEnv * env, jobject obj);

};


JNIEXPORT void JNICALL Java_msA_Engine_game_sendSavedGame(JNIEnv * env, jobject obj, jint index, jstring saveddate, jstring filename)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(gApp);
	if (index < MAX_SAVED_GAME)
	{
		jboolean res;
		const char *buffer1 = env->GetStringUTFChars( saveddate, &res );
		const char *buffer2 = env->GetStringUTFChars( filename, &res );

		app->mProfile->mSavedGames[index].mSavedDate = buffer1;
		app->mProfile->mSavedGames[index].mFileName = buffer2;
		app->mProfile->mSavedGames[index].mValid = true;
        
        if (app->mGui->getMenu(gui::MainMenu) != NULL)
            if( dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu)) != NULL)
            {
                dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu))->labelSavedDate[index]->mText = app->mProfile->mSavedGames[index].mSavedDate;
                dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu))->labelSavedName[index]->mText = app->mProfile->mSavedGames[index].mFileName;
            }

		env->ReleaseStringUTFChars( saveddate, buffer1 );
		env->ReleaseStringUTFChars( filename, buffer2 );
	}

}

// injectCpuMatch()/injectCpuShot() themselves are defined further down, right after this
// #ifdef IS_ANDROID block ends - they're shared with iOS (which calls them directly, no JNI
// involved) so they can't live inside an Android-only block; only this JNI wrapper is
// Android-specific.
JNIEXPORT void JNICALL Java_msA_Engine_game_injectCpuMatch(JNIEnv * env, jobject obj)
{
	injectCpuMatch();
}

JNIEXPORT void JNICALL Java_msA_Engine_game_injectCpuShot(JNIEnv * env, jobject obj)
{
	injectCpuShot();
}


JNIEXPORT void JNICALL Java_msA_Engine_game_saveHighScores( JNIEnv * env, jobject obj)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(gApp);
	app->mProfile->saveHighScores();
}
JNIEXPORT void JNICALL Java_msA_Engine_game_sendHighScore( JNIEnv * env, jobject obj, jint index, jint id, jint score, jstring nickName, jstring country, jstring deviceId, jint year, jint month, jint day, jbyteArray replaydata, jint replaydatasize)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(gApp);

	jboolean res;

	const jchar * buffernickname = env->GetStringChars( nickName, &res );
	int lennickname = env->GetStringLength(nickName);

	const jchar * buffercountry = env->GetStringChars( country, &res );
	int lencountry = env->GetStringLength(country);

	const jchar * bufferdeviceid = env->GetStringChars( deviceId, &res );
	int lendeviceid = env->GetStringLength(deviceId);

	std::stringstream spath;
	spath << app->mSavePath;

	if (index >= 50)
	{
		spath << "/worldtodaysbestgoal";
		spath << index - 50;
		spath << ".rep";


		if (app->mProfile->mTodaysBestGoals[index - 50].mScore > 0)
			remove(spath.str().c_str());

		app->mProfile->mTodaysBestGoals[index - 50].mCountry = "";
		for (int i = 0; i < lencountry; i ++)
			app->mProfile->mTodaysBestGoals[index - 50].mCountry += buffercountry[i];

		app->mProfile->mTodaysBestGoals[index - 50].mDay = day;

		app->mProfile->mTodaysBestGoals[index - 50].mDeviceId = "";
		for (int i = 0; i < lendeviceid; i ++)
			app->mProfile->mTodaysBestGoals[index - 50].mDeviceId += bufferdeviceid[i];

		app->mProfile->mTodaysBestGoals[index - 50].mId = id;
		app->mProfile->mTodaysBestGoals[index - 50].mMonth = month;

		app->mProfile->mTodaysBestGoals[index - 50].mNickName = L"";
		for (int i = 0; i < lennickname; i ++)
			app->mProfile->mTodaysBestGoals[index - 50].mNickName += buffernickname[i];

		app->mProfile->mTodaysBestGoals[index - 50].mScore = score;
		app->mProfile->mTodaysBestGoals[index - 50].mYear = year;

	}
	else
	{
		spath << "/worldbestgoal";
		spath << index;
		spath << ".rep";

		if (app->mProfile->mWorldBestGoals[index].mScore > 0)
			remove(spath.str().c_str());

		app->mProfile->mWorldBestGoals[index].mCountry = "";
		for (int i = 0; i < lencountry; i ++)
			app->mProfile->mWorldBestGoals[index].mCountry += buffercountry[i];

		app->mProfile->mWorldBestGoals[index].mDay = day;

		app->mProfile->mWorldBestGoals[index].mDeviceId = "";
		for (int i = 0; i < lendeviceid; i ++)
			app->mProfile->mWorldBestGoals[index].mDeviceId += bufferdeviceid[i];

		app->mProfile->mWorldBestGoals[index].mId = id;
		app->mProfile->mWorldBestGoals[index].mMonth = month;

		app->mProfile->mWorldBestGoals[index].mNickName = L"";
		for (int i = 0; i < lennickname; i ++)
			app->mProfile->mWorldBestGoals[index].mNickName += buffernickname[i];

		app->mProfile->mWorldBestGoals[index].mScore = score;
		app->mProfile->mWorldBestGoals[index].mYear = year;
	}

	if (replaydatasize > 0)
	{
		jbyte *barray = (jbyte *)env->GetByteArrayElements(replaydata, NULL);

		unsigned char* replaydatatowrite = new unsigned char[replaydatasize];

		for(int i = 0; i < replaydatasize; i++)
		{
			replaydatatowrite[i] = barray[i];
		}

		FILE* file = fopen(spath.str().c_str(),"wb");

		if (file != NULL)
		{
			int chunk = 818;


			fwrite(&chunk, sizeof(int), 1, file);

			fwrite(&replaydatasize, sizeof(int), 1, file);

			fwrite(replaydatatowrite, sizeof(unsigned char), replaydatasize, file);

			fflush(file);
			fclose(file);
		}
		env->ReleaseByteArrayElements(replaydata, barray, 0 );
	}

	env->ReleaseStringChars( nickName, buffernickname );
	env->ReleaseStringChars( country, buffercountry );
	env->ReleaseStringChars( deviceId, bufferdeviceid );



}

JNIEXPORT jbyteArray JNICALL Java_msA_Engine_game_getBestGoalReplayData( JNIEnv * env, jobject obj, jint index)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(gApp);

	std::stringstream ss;
	ss << app->mSavePath;
	if (index == 0)
		ss << "/playerbestgoal0.rep";	
	else if (index == 1)
		ss << "/playertodaysbestgoal.rep";	
	app->loadReplay(ss.str().c_str());

	int size = app->mShotCalculator->mReplayData->mReplayRawData.getSerializedSize();

	LOGE("SIZE OF REPLAY : %i", size);
	size_t cursor = 0;
	unsigned char* data = new unsigned char[size];
	app->mShotCalculator->mReplayData->mReplayRawData.serialize(data, &cursor);

	jbyteArray array;

	array = env->NewByteArray(size);
	env->SetByteArrayRegion (array, 0, size, reinterpret_cast<jbyte*>(data));

	return array;
}


JNIEXPORT void JNICALL Java_msA_Engine_game_sendNickNameTexture( JNIEnv * env, jobject obj, jint index, jbyteArray jbIn, jint size)
{

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(gApp);
	//LOGE("size of nick buffer : %i", size);
	jbyte *barray = (jbyte *)env->GetByteArrayElements(jbIn, NULL);

	if (index == 0)
	{
		if (app != NULL)
		{
			if (app->mNickTextureBuffer != NULL)
			{
				delete[] app->mNickTextureBuffer;
				app->mNickTextureBuffer = NULL;
			}

			app->mNickTextureBufferSize = size;
			app->mNickTextureBuffer = new unsigned char[size];
			for(int i = 0; i < size; i++)
			{
				app->mNickTextureBuffer[i] = barray[i];
			}

			app->mNickTextureDirty = true;
		}
	}
	else if (index == 1)
	{
		if (app != NULL)
		{
			if (app->mRivalNickTextureBuffer != NULL)
			{
				delete[] app->mRivalNickTextureBuffer;
				app->mRivalNickTextureBuffer = NULL;
			}

			app->mRivalNickTextureBufferSize = size;
			app->mRivalNickTextureBuffer = new unsigned char[size];
			for(int i = 0; i < size; i++)
			{
				app->mRivalNickTextureBuffer[i] = barray[i];
			}

		}
	}


	// release it
	env->ReleaseByteArrayElements(jbIn, barray, 0 );

	if (engine::getInstance()->mSurfaceCreated)
	{
		if (index == 0)
			app->reloadNickNameTexture();
		else if (index == 1)
			app->reloadRivalNickNameTexture();
	}

}

JNIEXPORT void JNICALL Java_msA_Engine_game_sendAchivementStatus(JNIEnv * env, jobject obj, jint index, jint val)
{
	if (gApp != NULL)
	{
		footballCraftApp* app = dynamic_cast<footballCraftApp*>(gApp);

		app->mProfile->mAchivementStatus[index] = val;

		if (val == 2)
		{
			app->mProfile->mGold += app->mProfile->mAchivementRewards[index];
			
			if (app->mGui->getMenu(gui::MainMenu) != NULL)
			dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu))->updateGoldLabel();
		}
		app->mProfile->saveProfile();
	}
}

JNIEXPORT int JNICALL Java_msA_Engine_game_getAchivementStatus(JNIEnv * env, jobject obj, jint index)
{
	if (gApp != NULL)
	{
		footballCraftApp* app = dynamic_cast<footballCraftApp*>(gApp);

		return app->mProfile->mAchivementStatus[index];
	}

	return 0;
}

JNIEXPORT void JNICALL Java_msA_Engine_game_sendAvatarTexture( JNIEnv * env, jobject obj, jbyteArray jbIn, jint size, jstring owner, jstring nick)
{


	//LOGE("size of nick buffer : %i", size);
	jbyte *barray = (jbyte *)env->GetByteArrayElements(jbIn, NULL);

	jboolean res;
	const char *ownerid = env->GetStringUTFChars( owner, &res );

	const char *nickname = env->GetStringUTFChars( nick, &res );



	if (gApp != NULL)
	{
		footballCraftApp* app = dynamic_cast<footballCraftApp*>(gApp);

		profilePicture pp;
		pp.mTextureBufferSize = size;
		pp.mOwnerid = ownerid;
		pp.mNickName = nickname;
		pp.mTextureBuffer = NULL;
		if (size > 0)
		{
			pp.mTextureBuffer = new unsigned char[size];
			for(int i = 0; i < size; i++)
			{
				pp.mTextureBuffer[i] = barray[i];
			}
		}
		app->mProfilePictures.push_back(pp);

	}


	env->ReleaseStringUTFChars( nick, nickname );

	env->ReleaseStringUTFChars( owner, ownerid );


	// release it
	env->ReleaseByteArrayElements(jbIn, barray, 0 );



}

JNIEXPORT jbyteArray JNICALL Java_msA_Engine_game_getNetwotkData( JNIEnv * env, jobject obj, jint index)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(gApp);





	jbyteArray array;
	if (index == 1)
	{
		int size = app->mUserStillConnectedNetworkInfo.getSerializedSize() + 8;
		array = env->NewByteArray(size);
		env->SetByteArrayRegion (array, 0, size, reinterpret_cast<jbyte*>(app->mUserStillConnectedNetworkInfo.serialize()));
	}
	else if (index == 2)
	{
		int size = app->mUserInitNetworkInfo.getSerializedSize() + 8;
		array = env->NewByteArray(size);
		env->SetByteArrayRegion (array, 0, size, reinterpret_cast<jbyte*>(app->mUserInitNetworkInfo.serialize()));
	}
	else if (index == 3)
	{
		int size = app->mUserShotConfirmNetworkInfo.getSerializedSize() + 8;
		array = env->NewByteArray(size);
		env->SetByteArrayRegion (array, 0, size, reinterpret_cast<jbyte*>(app->mUserShotConfirmNetworkInfo.serialize()));
	}
	else if (index == 4)
	{
		int size = app->mProfile->getSerializedSize();
		unsigned char* data = new unsigned char[size];
		size_t cursor = 0;
		app->mProfile->serialize(data, &cursor);

		array = env->NewByteArray(size);
		env->SetByteArrayRegion (array, 0, size, reinterpret_cast<jbyte*>(data));

	}


	return array;
}

JNIEXPORT void JNICALL Java_msA_Engine_game_sendNetwotkData( JNIEnv * env, jobject obj, jbyteArray jbIn, jint size, jstring sender)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(gApp);

	jboolean res;

	const char *bufferid = env->GetStringUTFChars( sender, &res );

	jbyte *barray = (jbyte *)env->GetByteArrayElements(jbIn, NULL);

	if (gApp != NULL)
	{
		unsigned char* data = new unsigned char[size];

		for(int i = 0; i < size; i++)
		{
			data[i] = barray[i];
		}


		int type = (data[0] << 24) + (data[1] << 16) + (data[2] << 8) + data[3];

		if (type == 1)
		{
			//LOGE("stillConnectedNetworkInfo NETWORK MESSAGE TAKEN");
			stillConnectedNetworkInfo mesin;
			mesin.mPlayerNetworkId = bufferid;
			mesin.deserialize(data);
			//app->mCarNetworkInfoMessages.push_back(mesin); // do something with connection check
		}
		else if (type == 2)
		{
			LOGE("initNetworkInfo NETWORK MESSAGE TAKEN");
			initNetworkInfo mesin;
			mesin.mPlayerNetworkId = bufferid;
			mesin.deserialize(data);
			app->mRivalInitNetworkInfo = mesin;
		}
		else if (type == 3)
		{
			LOGE("shotConfirmNetworkInfo NETWORK MESSAGE TAKEN");
			shotConfirmNetworkInfo mesin;
			mesin.mPlayerNetworkId = bufferid;
			mesin.deserialize(data);
			app->mRivalShotConfirmNetworkInfo = mesin;
		}
		else if (strcmp(bufferid, "savedgame") == 0)
		{
			int size = type;
			size_t cursor = 0;
			app->mProfile->deserialize(data, &cursor);
			app->mPlayer->getPropertiesFromProfile();
			dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu))->updateGoldLabel();
			app->saveReplaysFromProfile();
			app->mProfile->saveProfile();

		}

		delete [] data;
	}

	env->ReleaseStringUTFChars( sender, bufferid );

	//delete [] bufferid;
	// release it
	env->ReleaseByteArrayElements(jbIn, barray, 0 );
}

JNIEXPORT void JNICALL Java_msA_Engine_game_createApp( JNIEnv * env, jobject obj, jstring pkgname )
{
	jboolean res;
	const char *buffer = env->GetStringUTFChars( pkgname, &res );


	if (!gAppOpened)
	{

		fileManager::createZipPackage(buffer);
		gApp = new footballCraftApp();
		engine::getInstance()->setGame(gApp);
	}

	gAppOpened = true;

	env->ReleaseStringUTFChars( pkgname, buffer );

}

JNIEXPORT void JNICALL Java_msA_Engine_game_init(JNIEnv * env, jobject obj, jint width, jint height, jfloat density)
{
	if(gAppOpened)
	{
		// TODO check is ios need this
		if (height < width /*&& landscape*/)
		{

		}
		else
		{
			width = engine::getInstance()->mRenderer->mWidth;
			height = engine::getInstance()->mRenderer->mHeight;
		}
		engine::getInstance()->mRenderer->mDensity = density;
		engine::getInstance()->mRenderer->onSurfaceChanged(width, height);
		engine::getInstance()->mGuiManager->onSurfaceChanged(width, height);

		if (!gApp->mInited)
		{
			gApp->init(width, height);
			gApp->mInited = true;
		}
	}
}

JNIEXPORT void JNICALL Java_msA_Engine_game_exit(JNIEnv * env, jobject obj)
{


	shaderDB::clearCash();

	fileManager::deleteTextures();

	engine::getInstance()->mRenderer->mScene->clear();

	engine::getInstance()->mGuiManager->clear();

	gAppOpened = false;

	//delete gApp;

	//gApp = NULL;

	engine::deleteInstance();

}


JNIEXPORT void JNICALL Java_msA_Engine_game_sendFloatData(JNIEnv * env, jobject obj, jint index, jfloat val)
{
}

JNIEXPORT float JNICALL Java_msA_Engine_game_getFloatData(JNIEnv * env, jobject obj, jint index)
{
	if(!gAppOpened)
		return -1.0f;

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(gApp);

	switch (index)
	{






	};
	return -1.0f;
}

JNIEXPORT int JNICALL Java_msA_Engine_game_getIntData(JNIEnv * env, jobject obj, jint index)
{
	if(!gAppOpened)
		return 0;

	int mi;


	footballCraftApp* app = dynamic_cast<footballCraftApp*>(gApp);
	int y,m,d;
	int count;

    std::stringstream ss;

	switch (index)
	{

    case REPLAY_DATA_0_SIZE:
                
        ss << app->mSavePath;
        ss << "/playerbestgoal0.rep";
        app->loadReplay(ss.str().c_str());
                
        return (int)app->mShotCalculator->mReplayData->mReplayRawData.getSerializedSize();
                
        break;
                
    case REPLAY_DATA_1_SIZE:
                
        ss << app->mSavePath;
        ss << "/playertodaysbestgoal.rep";
        app->loadReplay(ss.str().c_str());
                
        return (int)app->mShotCalculator->mReplayData->mReplayRawData.getSerializedSize();
                
        break;
        
    case NETWORK_INIT_INFO_SIZE:
        return  (int)app->mUserInitNetworkInfo.getSerializedSize() + 8;
        break;
        
    case SHOOT_CONFIRM_INFO_SIZE:
        return  (int)app->mUserShotConfirmNetworkInfo.getSerializedSize() + 8;
        break;
        
    case MSG_PROFILE_DATA_SIZE:
        return  (int)app->mProfile->getSerializedSize();
        break;

	case MSG_SAVE:
        return  app->reqSave;
        break;
	case MSG_LOAD:
        return  app->reqLoad;
        break;
            
	case MSG_SAVE_LOAD:
        return  app->reqSaveLoad;
        break;

	case MSG_SHIRT_NUMBER:
		return  app->mPlayer->mShirtNumber;
		break;

	case MSG_GOLD_COUNT:
		return  app->mProfile->mGold;
		break;
	case MSG_SKILL_COUNT:
		count = 0;
		count += app->mProfile->mShotPowerStars;
		count += app->mProfile->mSwerveStars;
		count += app->mProfile->mPokerFaceStars;
		count += app->mProfile->mKeeperSizeStars;
		count += app->mProfile->mKeeperSpeedStars;
		count += app->mProfile->mKeeperAnticipitationStars;
		if (app->mProfile->mBallType == 1)
			count += 1;
		if (app->mProfile->mBallType == 2)
			count += 2;
		if (app->mProfile->mShoeType == 1 || app->mProfile->mShoeType == 2)
			count += 1;
		if (app->mProfile->mShoeType == 3)
			count += 2;
		if (app->mProfile->mShoeType == 4)
			count += 4;
		return  count;
		break;

	case MSG_RIVAL_SHIRT_NUMBER:
		return  app->mRivalInitNetworkInfo.mUserPlayerData.mPlayerShirtNumber;
		break;



	case MSG_CHART_INITED:
		return  app->mProfile->mChartInited;
		break;
	case MSG_CURRENT_STATUS:
		return  (int)app->mGameStatus;
		break;
	case MSG_SHARE:
		return app->reqShare;
		break;

		

	case MSG_EXIT_INFO:
		return app->reqExit;
		break;

	case MSG_HANDLE_INVITES:
		return  app->reqHandleInvites;
		break;

	case MSG_INVITE_REQ:
		return  app->reqInvite;
		break;
	case MSG_DISCONNECT_REQ:
		return  app->reqDisconnect;
		break;
	case MSG_PARTIPICANT_MODE:
		return  app->mParticipantMode;
		break;

	case MSG_STATUS_DATA_READY:
		return  app->statusDataReady;
		break;


	case MSG_SIGN_OPERATION:
		return  app->reqSignOperation;
		break;

	case MSG_AUTOMATCH_REQ:
		return app->reqAutoMatch;
		break;

	// Missing here (present only in the iOS/plain-C++ getIntData below) meant
	// MultiplayerNetworkClient.pollCpuTurn()'s very first check, getIntData(63)==0, always read
	// as "not a CPU match" and returned immediately - the match itself started fine
	// (injectCpuMatch() doesn't depend on any of these), but the CPU opponent never took a turn.
	case MSG_IS_CPU_MULTIPLAYER:
		return app->mIsCpuMultiplayer ? 1 : 0;
		break;

	case MSG_USER_PLAYER_TURN:
		return app->mUserPlayerTurn ? 1 : 0;
		break;

	case MSG_MULTIPLAYER_SHOT_INDEX:
		return app->mMultiplayerCurrentShotIndex;
		break;


	case MSG_CUSTOM_TEXTBOX_VISIBILITY:
		return app->mNickNameEditTextVisibilityRequest;
		break;

	case MSG_CUSTOM_TEXTBOX2_VISIBILITY:
		return app->mTeamNameEditTextVisibilityRequest;
		break;



	case MSG_HIGH_SCORE_LISTS:
		return app->reqHighScores;
		break;

	case MSG_CUSTOM_TEXTBOX_CHECK:
		return app->mNickNameEditTextCheckRequest;
		break;

	case MSG_CAN_NAVIGATE:
		if (app->mGameStatus == footballCraftApp::MenuStatus && app->mGui->mCurrentMenuEnum == gui::MainMenu)
		{
			if(dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu))->buttonDailyBonusClose != NULL )
				if (dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu))->buttonDailyBonusClose->mVisible == true)
					return 1;
			if(dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu))->buttonGiftClose != NULL )
				if (dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu))->buttonGiftClose->mVisible == true)
					return 1;
			if(dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu))->buttonCloseGameService != NULL )
				if (dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu))->buttonCloseGameService->mVisible == true)
					return 1;
			return 0;
		}
		return 1;
		break;


	case MSG_CHECK_ACHIVEMENTS:			
		return app->reqCheckAchivements;
		break;

	case MSG_SCORE_TYPE_1:
		return app->mProfile->mBestGoals[0].mScore;
		break;

	case MSG_SCORE_TYPE_18:
		return app->mProfile->mBestGoals[9].mScore;
		break;

	case MSG_SCORE_TYPE_2:
		profileRepository::getDate(&y,&m,&d);
		if (app->mProfile->mPlayerTodaysBestGoal.mDay == d)
			return app->mProfile->mPlayerTodaysBestGoal.mScore;
		else
			return 0;
		break;

	case MSG_SCORE_TYPE_7:
		return app->mProfile->mBestGoals[0].mYear;
		break;

	case MSG_SCORE_TYPE_8:
		return app->mProfile->mBestGoals[0].mMonth;
		break;

	case MSG_SCORE_TYPE_9:
		return app->mProfile->mBestGoals[0].mDay;
		break;

	case MSG_SCORE_TYPE_10:
		return app->mProfile->mPlayerTodaysBestGoal.mYear;
		break;

	case MSG_SCORE_TYPE_11:
		return app->mProfile->mPlayerTodaysBestGoal.mMonth;
		break;

	case MSG_SCORE_TYPE_12:
		return app->mProfile->mPlayerTodaysBestGoal.mDay;
		break;

	case MSG_SCORE_TYPE_13:
		return app->mProfile->mBestSurvivalScore;
		break;

	case MSG_SCORE_TYPE_14:
		return app->mProfile->mOnlineMedals;
		break;

	case MSG_SCORE_TYPE_15:
		return app->mProfile->mTotalScore;
		break;

	case MSG_SCORE_TYPE_16:
		return app->mProfile->mBestGoalsInARow;
		break;

	case MSG_SCORE_TYPE_17:
		return app->mProfile->mTotalShots;
		break;

	case MSG_GAME_COUNT:
		return app->mProfile->mTotalShots;
		break;

	case MSG_STORE_IN_APP_PRODUCT:
		return app->reqInAppProduct;
		break;

	case MSG_LIKE_PAGES:
		return app->reqLikePages;
		break;
	case MSG_WATCH_VIDEO:
		return app->reqWatchVideo;
		break;
	case MSG_MOREAPPS_REQ:
		return app->reqMoreapps;
		break;
		case MSG_PRO_VERSION:
		return app->mProfile->mProVersion;
		break;
	case MSG_BANNER_ACTIVE:
		return app->reqBanner;
		break;
	case MSG_INTERSTITIAL:
		return app->reqInterstitial;
		break;





	};
	return 0;
}

JNIEXPORT void JNICALL Java_msA_Engine_game_sendWideStringData(JNIEnv * env, jobject obj, jint index, jstring val)
{

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(gApp);

	jboolean res;
	const jchar * buffer = env->GetStringChars( val, &res );
	int len = env->GetStringLength(val);
	int i = 0;

	switch (index)
	{	
	case MSG_CUSTOM_TEXTBOX_TEXT:
		app->mProfile->mNickName = L"";
		for (i = 0; i < len; i ++)
			app->mProfile->mNickName += buffer[i];
		app->mPlayer->mNickName = app->mProfile->mNickName;
		app->mProfile->saveProfile();
		break;	

	case MSG_CUSTOM_TEXTBOX2_TEXT:
		app->mProfile->mTeamName = L"";
		for (i = 0; i < len; i ++)
			app->mProfile->mTeamName += buffer[i];
		app->mProfile->saveProfile();
		break;

	};

	env->ReleaseStringChars( val, buffer );
}

JNIEXPORT void JNICALL Java_msA_Engine_game_sendStringData(JNIEnv * env, jobject obj, jint index, jstring val)
{

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(gApp);

	jboolean res;
	const char *buffer = env->GetStringUTFChars( val, &res );

	switch (index)
	{


	case MSG_MOBILE_ID:
		profileRepository::setMobileId(buffer);
		break;

	case MSG_COUNTRY_CODE:
		profileRepository::setCountryCode(buffer);
		break;

	case MSG_SAVE_PATH:
		profileRepository::setSavePath(buffer);
		break;

	case MSG_TIME:
		profileRepository::setTime(buffer);
		break;

	case MSG_OWNER_NETWORK_ID:
		app->setOwnerNetworkId(buffer);
		break;

	case MSG_LAST_PLAYED_DATE:
		profileRepository::setDate(buffer);
		break;

	case MSG_LANGUAGE_CODE:
		setLanguage(languageFromCode(buffer));
		break;

	case MSG_STORE_IN_APP_ITEM1_PRICE:
		dynamic_cast<storeMenu*>(app->mGui->getMenu(gui::StoreMenu))->buttonPurchases[0]->mText = buffer;
		break;
	case MSG_STORE_IN_APP_ITEM2_PRICE:
		dynamic_cast<storeMenu*>(app->mGui->getMenu(gui::StoreMenu))->buttonPurchases[1]->mText = buffer;
		break;
	case MSG_STORE_IN_APP_ITEM3_PRICE:
		dynamic_cast<storeMenu*>(app->mGui->getMenu(gui::StoreMenu))->buttonPurchases[2]->mText = buffer;
		break;
	case MSG_STORE_IN_APP_ITEM4_PRICE:
		dynamic_cast<storeMenu*>(app->mGui->getMenu(gui::StoreMenu))->buttonPurchases[3]->mText = buffer;
		break;
	case MSG_STORE_IN_APP_ITEM5_PRICE:
		dynamic_cast<storeMenu*>(app->mGui->getMenu(gui::StoreMenu))->buttonPurchases[4]->mText = buffer;
		break;
	case MSG_STORE_IN_APP_ITEM6_PRICE:
		dynamic_cast<storeMenu*>(app->mGui->getMenu(gui::StoreMenu))->buttonPurchases[5]->mText = buffer;
		break;
	};

	env->ReleaseStringUTFChars( val, buffer );
}


JNIEXPORT jstring  JNICALL Java_msA_Engine_game_getWideStringData(JNIEnv * env, jobject obj, jint index)
{

	int len = 0;
	int i = 0;
	jchar* buffer;
	jstring retString;
	const jchar* cbuffer;

	if(gAppOpened)
	{
		footballCraftApp* app = dynamic_cast<footballCraftApp*>(gApp);
		switch (index)
		{
		case MSG_CUSTOM_TEXTBOX_TEXT:
			len = app->mPlayer->mNickName.length();
			buffer = new jchar[len];
			for (i = 0; i < len; i++)
				buffer[i] = app->mPlayer->mNickName[i];
			cbuffer = buffer;
			retString = env->NewString(cbuffer, len);
			delete[]buffer;

			break;
		case MSG_CUSTOM_TEXTBOX2_TEXT:
			len = app->mProfile->mTeamName.length();
			buffer = new jchar[len];
			for (i = 0; i < len; i++)
				buffer[i] = app->mProfile->mTeamName[i];
			cbuffer = buffer;
			retString = env->NewString(cbuffer, len);
			delete[]buffer;

			break;

		case MSG_RIVAL_NICK_NAME:
			len = app->mRivalInitNetworkInfo.mUserPlayerData.mPlayerNickName.length();
			buffer = new jchar[len];
			for (i = 0; i < len; i++)
				buffer[i] = app->mRivalInitNetworkInfo.mUserPlayerData.mPlayerNickName[i];
			cbuffer = buffer;
			retString = env->NewString(cbuffer, len);
			delete[]buffer;

			break;



		case MSG_SCORE_TYPE_3:

			len = app->mProfile->mBestGoals[0].mNickName.length();
			buffer = new jchar[len];
			for (i = 0; i < len; i++)
				buffer[i] = app->mProfile->mBestGoals[0].mNickName[i];
			cbuffer = buffer;
			retString = env->NewString(cbuffer, len);
			delete[]buffer;

			break;
		case MSG_SCORE_TYPE_5:

			len = app->mProfile->mPlayerTodaysBestGoal.mNickName.length();
			buffer = new jchar[len];
			for (i = 0; i < len; i++)
				buffer[i] = app->mProfile->mPlayerTodaysBestGoal.mNickName[i];
			cbuffer = buffer;
			retString = env->NewString(cbuffer, len);
			delete[]buffer;

			break;



		};
	}
	return retString;
}


JNIEXPORT jstring  JNICALL Java_msA_Engine_game_getStringData(JNIEnv * env, jobject obj, jint index)
{


	if(gAppOpened)
	{
		footballCraftApp* app = dynamic_cast<footballCraftApp*>(gApp);
		switch (index)
		{


		case MSG_MOBILE_ID:
			return env->NewStringUTF(app->mProfile->mDeviceId.c_str());
			break;
		case MSG_COUNTRY_CODE:
			return env->NewStringUTF(app->mProfile->mCountry.c_str());
			break;
		case MSG_SCORE_TYPE_4:
			return env->NewStringUTF(app->mProfile->mBestGoals[0].mCountry.c_str());
			break;
		case MSG_SCORE_TYPE_6:
			return env->NewStringUTF(app->mProfile->mPlayerTodaysBestGoal.mCountry.c_str());
			break;
		case MSG_SAVE_GAME_NAME:
			return env->NewStringUTF(app->mRequestedSavedGameName.c_str());
			break;
			

		};
	}
	return env->NewStringUTF("");
}



JNIEXPORT void JNICALL Java_msA_Engine_game_sendIntData(JNIEnv * env, jobject obj, jint index, jint val)
{
	//if(!gAppOpened)
	//return;

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(gApp);

	mainMenu* mmen;

	/*	onlineMenu* men;



	purchaseMenu* menp;*/

	switch (index)
	{
    case MSG_PRO_VERSION:
        app->mProfile->mProVersion = val;
        break;
	case MSG_DEVICE_QUALITY:
		profileRepository::setDeviceQuality(val);
		break;
	case MSG_ADD_FREQ:
		 app->mAdShowFrequency = val;
		break;

	case MSG_SAVE_LOAD:
		 app->reqSaveLoad = val;
		break;
	case MSG_SAVE:
        app->reqSave = val;
        break;
	case MSG_LOAD:
        app->reqLoad = val;
        break;
	case MSG_EXIT_INFO:

		mmen = dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu));
		if (mmen != NULL)			
		{
			if (val == 1 && app->mGameStatus == footballCraftApp::MenuStatus && app->mGui->mCurrentMenuEnum == gui::MainMenu)
			{
				if(!app->mGamePaused)
					askForExit();					
			}	
			if (val == 0)
			{
				app->reqExit = 0;
			}
		}

		break;

	case MSG_SIGNED_IN:

		engine::getInstance()->resume();
		app->mSignedIn = val;
		mmen = dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu));
		if (mmen != NULL)
			if (mmen->buttonSignIn != NULL)
			{
				if (val == 1 && app->mGui->mCurrentMenuEnum == gui::MainMenu && app->mGameStatus == footballCraftApp::MenuStatus)
				{
					mmen->buttonSignIn->mVisible = false;
					mmen->buttonSignOut->mVisible = true;
				}
				else if (val == 0 && app->mGui->mCurrentMenuEnum == gui::MainMenu && app->mGameStatus == footballCraftApp::MenuStatus)
				{
					mmen->buttonSignIn->mVisible = true;
					mmen->buttonSignOut->mVisible = false;
				}
			}

			break;

	case MSG_PEER_LEFT:
		if (val == 1)
			app->mRivalLeaved = true;

		break;

	case MSG_ONLINE_INVITES:

		if (dynamic_cast<playMenu*>(app->mGui->getMenu(gui::PlayMenu)) != NULL)
		{
			dynamic_cast<playMenu*>(app->mGui->getMenu(gui::PlayMenu))->mOnlineInvites = val;
			if (app->mGameStatus == footballCraftApp::MenuStatus /*&& app->mGui->mCurrentMenuEnum == gui::PlayMenu*/)
			{
				if (val > 0 )
				{
					dynamic_cast<playMenu*>(app->mGui->getMenu(gui::PlayMenu))->imageInvites->mVisible = true;
					engine::getInstance()->mSoundManager->playSound(14);
				}
				else
				{
					dynamic_cast<playMenu*>(app->mGui->getMenu(gui::PlayMenu))->imageInvites->mVisible = false;
				}
			}
		}

		break;

	case MSG_OUT_TIME:

		if (app->mGameStatus == footballCraftApp::MenuStatus && val > 3 && app->mLikeOperation > 0)
		{

			if (app->mLikeOperation == 1)
			{
				app->mProfile->mFacebookLiked = 1;
				app->mProfile->mGold += 25000;
				dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu))->updateGoldLabel();
				app->mProfile->saveProfile();
			}
			else if (app->mLikeOperation == 2)
			{
				app->mProfile->mTwitterFollowed = 1;
				app->mProfile->mGold += 25000;
				dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu))->updateGoldLabel();
				app->mProfile->saveProfile();
			}
			else if (app->mLikeOperation == 3)
			{
				app->mProfile->mYoutubeSubscribed = 1;
				app->mProfile->mGold += 25000;
				dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu))->updateGoldLabel();
				app->mProfile->saveProfile();
			}
			else if (app->mLikeOperation == 4)
			{
				app->mProfile->mRatedUs = 1;
#ifdef PRIZE_ENABLED_FOR_RATE
				app->mProfile->mGold += 50000;
				dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu))->updateGoldLabel();
#endif
				app->mProfile->saveProfile();
			}

			app->mLikeOperation  = -1;

		}

		if (app != NULL && app->mGui != NULL)
					if (dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu)) != NULL)
						if(dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu))->buttonGiftClose != NULL )
									if (dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu))->buttonGiftClose->mVisible == true)
									{

										giftclose_click(0,0,0,0, false);
										gift_click(0, 0, 0, 0, false);
									}
			break;

	case MSG_CHART_INITED:
		app->mProfile->mChartInited = val;
		app->mProfile->saveProfile();
		break;
	case MSG_HANDLE_INVITES:
		app->reqHandleInvites = val;
		break;

	case MSG_SHARE:
		app->reqShare = val;
		break;


	case MSG_PREPARE_NEW_ONLINE:
		app->prepareNewOnline();
		break;

	case MSG_INVITE_REQ:
		app->reqInvite = val;
		break;

	case MSG_DISCONNECT_REQ:
		app->reqDisconnect = val;
		break;

	case MSG_STATUS_DATA_READY:
		app->statusDataReady = val;
		break;

		
	case MSG_CREATE_GAME_FAILED:

		if (val == 1)
		{
			app->labelAutoMatchTimer->mVisible = false;
			app->enableMenu();
			dynamic_cast<playMenu*>(app->mGui->getMenu(gui::PlayMenu))->mShowGameError = true;
			app->mPlayer->getPropertiesFromProfile();
			app->mGui->setMenu(gui::PlayMenu);
		}
		break;

	case MSG_CHECK_ACHIVEMENTS:			
		app->reqCheckAchivements = val;
		break;

	case MSG_SIGN_OPERATION:
		app->reqSignOperation = val;
		break;

	case MSG_AUTOMATCH_REQ:
		app->reqAutoMatch = val;
		break;


	case MSG_CUSTOM_TEXTBOX_VISIBILITY:
		app->mNickNameEditTextVisibilityRequest = val;
		break;

	case MSG_CUSTOM_TEXTBOX2_VISIBILITY:
		app->mTeamNameEditTextVisibilityRequest = val;
		break;

	case MSG_HIGH_SCORE_LISTS:
		app->reqHighScores = val;
		break;



	case MSG_CUSTOM_TEXTBOX_CHECK:
		app->mNickNameEditTextCheckRequest = val;
		break;




	case MSG_STORE_READY:
		profileRepository::setMarketReady(val);		
		break;
	case MSG_ADD1_READY:
		profileRepository::setAdvertisementReady(0, val);
		break;
	case MSG_ADD2_READY:
		profileRepository::setAdvertisementReady(1, val);
		break;
	case MSG_ADD3_READY:
		profileRepository::setAdvertisementReady(2, val);

		if(dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu))->buttonGiftClose != NULL )
			if (dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu))->buttonGiftClose->mVisible == true)
				gift_click(0,0,0,0,false);
		break;


	case MSG_LIKE_PAGES:
		app->reqLikePages = val;
		break;

	case MSG_WATCH_VIDEO:
		app->reqWatchVideo = val;
		break;
	case MSG_MOREAPPS_REQ:
		app->reqMoreapps = val;
		break;

	case MSG_GOLD_PLUS:

			if (val > 0)
			{
				app->mProfile->mGold += val;
				if (val > 10000)
				{
					app->mProfile->mPurchaseCount ++;
					app->mProfile->mProVersion = 1;
				}
			}
			else
			{
				app->mProfile->mGold += val;
				app->mProfile->mPurchaseCount --;
				if (app->mProfile->mPurchaseCount <= 0)
					app->mProfile->mProVersion = 0;
			}
			app->mProfile->saveProfile();
		dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu))->updateGoldLabel();

		if(dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu))->buttonGiftClose != NULL )
			if (dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu))->buttonGiftClose->mVisible == true)
			{

				giftclose_click(0,0,0,0, false);
				gift_click(0, 0, 0, 0, false);
			}
			break;
	case MSG_STORE_IN_APP_PRODUCT:
		app->reqInAppProduct = val;
		break;
	case MSG_BANNER_ACTIVE:
		app->reqBanner = val;
		break;
	case MSG_INTERSTITIAL:
		app->reqInterstitial = val;
		break;

	};
}

JNIEXPORT void JNICALL Java_msA_Engine_game_step(JNIEnv * env, jobject obj)
{
	if(gAppOpened)
		engine::getInstance()->step();
}

JNIEXPORT void JNICALL Java_msA_Engine_game_surfaceCreated(JNIEnv * env, jobject obj)
{
	if(gAppOpened)
	{
		footballCraftApp* app = dynamic_cast<footballCraftApp*>(gApp);

		/*if (app->mCurrentStatus == footballCraftApp::GamePlayStatus)
		{
		if (app->mProfile->mGraphicsQuality == 1)
		renderer::getInstance()->mBloomEnabled = true;
		else
		renderer::getInstance()->mBloomEnabled = false;
		}
		else
		{
		renderer::getInstance()->mBloomEnabled = true;
		}*/


	}

	engine::getInstance()->restoreGPUdatas();
}





JNIEXPORT void JNICALL Java_msA_Engine_game_updateInputManager( JNIEnv * env, jobject obj, jint action, jint pid, jfloat x, jfloat y, jfloat z)
{

	if (!gAppOpened)
		return;



	InputCommand command;
	command.mCommandId = action;
	command.mPid = pid;
	command.mParam1 = x;
	command.mParam2 = y;
	command.mParam3 = z;
	engine::getInstance()->mGame->mCommandList.push_back(command);

}

JNIEXPORT void JNICALL Java_msA_Engine_game_backPressed( JNIEnv * env, jobject obj)
{
	if (engine::getInstance()->mGame != NULL)
	{	
		engine::getInstance()->mGame->backPressed();
	}
}




JNIEXPORT void JNICALL Java_msA_Engine_game_load( JNIEnv * env, jobject obj)
{
	if (engine::getInstance()->mGame != NULL)
	{	
		engine::getInstance()->mGame->load();
	}
}

JNIEXPORT void JNICALL Java_msA_Engine_game_pauseEngine( JNIEnv * env, jobject obj)
{
	engine::getInstance()->pause();
}

JNIEXPORT void JNICALL Java_msA_Engine_game_resumeEngine( JNIEnv * env, jobject obj)
{
	if (gApp != NULL && gAppOpened)
	{
		footballCraftApp* app = dynamic_cast<footballCraftApp*>(gApp);
		if (app != NULL && app->mGui != NULL)
			if (dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu)) != NULL)
				if(dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu))->buttonGiftClose != NULL )
					if (dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu))->buttonGiftClose->mVisible == true)
						return;

		if (app != NULL && app->mGui != NULL)
			if (dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu)) != NULL)
				if(dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu))->buttonCloseGameService != NULL )
					if (dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu))->buttonCloseGameService->mVisible == true)
						return;

	}
	engine::getInstance()->resume();
}


JNIEXPORT void JNICALL Java_msA_Engine_game_sendPlateTexture( JNIEnv * env, jobject obj, jstring text)
{

	jboolean res;
	const char *plateText = env->GetStringUTFChars( text, &res );


	if (gApp != NULL)
	{
		footballCraftApp* app = dynamic_cast<footballCraftApp*>(gApp);

		LOGE("Plate Texture Request Sended");
		//app->createPlateTexture(plateText);
	}

	env->ReleaseStringUTFChars( text, plateText );




}


#endif

// Unconditional (not inside an IS_ANDROID or IS_IOS/IS_PC block): iOS calls these two directly,
// Android calls them through the JNI wrapper declared/implemented inside the #ifdef IS_ANDROID
// block above. Used to live inside the iOS/PC-only "#ifndef IS_ANDROID" block further down,
// which compiled them out of the Android build and broke that JNI wrapper's link step.
void injectCpuMatch()
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(gApp);
	if (app == NULL)
		return;

	app->mIsCpuMultiplayer = true;

	initNetworkInfo info;

	// Guaranteed to string-compare greater than any real relay-issued id (those are
	// lowercase-hex UUIDs), so mUserInitNetworkInfo.mPlayerNetworkId always sorts first
	// and we're always treated as the server for this fake match.
	std::stringstream idStream;
	idStream << "zzz-cpu-" << arc4random_uniform(1000000);
	info.mPlayerNetworkId = idStream.str();

	info.mReplayVersion = 1;

	std::stringstream teamStream;
	teamStream << "Player Team" << (1 + arc4random_uniform(99));
	std::string teamNameNarrow = teamStream.str();
	info.mTeamName = std::wstring(teamNameNarrow.begin(), teamNameNarrow.end());

	info.mShotPowerStars = 1 + arc4random_uniform(3);
	info.mSwerveStars = 1 + arc4random_uniform(3);
	info.mPokerFaceStars = 1 + arc4random_uniform(3);
	info.mKeeperSizeStars = 1 + arc4random_uniform(3);
	info.mKeeperSpeedStars = 1 + arc4random_uniform(3);
	info.mKeeperAnticipitationStars = 1 + arc4random_uniform(3);
	info.mOnlineMedals = arc4random_uniform(21);

	// We're the server, so our own already-generated positions are what both "sides" use.
	for (int i = 0; i < 5; i++)
	{
		info.mBallPoses[i] = app->mUserInitNetworkInfo.mBallPoses[i];
		info.mKeeperPoses[i] = app->mUserInitNetworkInfo.mKeeperPoses[i];
		info.mDefenderPoses[i] = app->mUserInitNetworkInfo.mDefenderPoses[i];
	}

	info.mUserPlayerData.mPlayerShirtNumber = 2 + arc4random_uniform(21);
	info.mUserPlayerData.mBallType = arc4random_uniform(3);

	std::stringstream nickStream;
	nickStream << "Player" << (10 + arc4random_uniform(90));
	std::string nickNarrow = nickStream.str();
	info.mUserPlayerData.mPlayerNickName = std::wstring(nickNarrow.begin(), nickNarrow.end());

	const char* countries[] = { "US", "DE", "ES", "IT", "FR", "BR", "RU", "GB", "TR", "AR" };
	std::string country = countries[arc4random_uniform(10)];
	info.mUserPlayerData.mCountry = country;
	info.mUserPlayerData.mRivalCountry = country;

	info.mUserPlayerData.mSkinType = arc4random_uniform(5);
	info.mUserPlayerData.mHairType = arc4random_uniform(4);
	info.mUserPlayerData.mShoeType = arc4random_uniform(3);
	info.mUserPlayerData.mHairColor1 = ivec3(32, 32, 32);

	info.mUserPlayerData.mShirtType = arc4random_uniform(6);
	info.mUserPlayerData.mShortType = arc4random_uniform(4);
	info.mUserPlayerData.mSockType = arc4random_uniform(2);

	info.mUserPlayerData.mShirtColor1 = ivec3(255, 255, 255);

	ivec3 shirtColor2Choices[] = { ivec3(0, 0, 0), ivec3(255, 0, 0), ivec3(0, 0, 255) };
	info.mUserPlayerData.mShirtColor2 = shirtColor2Choices[arc4random_uniform(3)];

	info.mUserPlayerData.mShirtColor3 = ivec3(32, 32, 32);
	info.mUserPlayerData.mShortColor1 = ivec3(255, 255, 255);
	info.mUserPlayerData.mShortColor2 = ivec3(32, 32, 32);
	info.mUserPlayerData.mSockColor1 = ivec3(32, 32, 32);
	info.mUserPlayerData.mSockColor2 = ivec3(255, 255, 255);

	app->mRivalInitNetworkInfo = info;
}

void injectCpuShot()
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(gApp);
	if (app == NULL)
		return;

	shotConfirmNetworkInfo info;
	info.mPlayerNetworkId = app->mRivalInitNetworkInfo.mPlayerNetworkId;
	info.mShootIndex = app->mMultiplayerCurrentShotIndex;
	info.mLeftFoot = arc4random_uniform(2);

	// Two bands away from center rather than one continuous range: +4..+10 or -10..-4.
	if (arc4random_uniform(2) == 0)
		info.mSignYawAngle = 4.0f + (arc4random_uniform(601) / 100.0f);
	else
		info.mSignYawAngle = -4.0f - (arc4random_uniform(601) / 100.0f);

	info.mAimOffsetY = -35.0f + (arc4random_uniform(1501) / 100.0f);
	info.mAimOffsetX = -80.0f + (arc4random_uniform(16001) / 100.0f);
	info.mShotPowerPercent = 80.0f + (arc4random_uniform(2001) / 100.0f);
	// mScore is irrelevant here - shotOk() skips the network-score-override for a CPU
	// opponent and keeps its own locally-computed calculateBallWay() result instead.
	info.mScore = 0;

	app->mRivalShotConfirmNetworkInfo = info;
}

#ifdef IS_PC
void createApp( )
{


	if (!gAppOpened)
	{
		fileManager::setRootPath("");
		gApp = new footballCraftApp();
		engine::getInstance()->setGame(gApp);
	}

	gAppOpened = true;

}
#endif

#ifndef IS_ANDROID




#ifdef IS_IOS
void createApp(std::string pkgname )
{


	if (!gAppOpened)
	{
		fileManager::setRootPath(pkgname);
		gApp = new footballCraftApp();
		engine::getInstance()->setGame(gApp);
	}

	gAppOpened = true;

}
#endif

void engineStep()
{
	if(gAppOpened)
		engine::getInstance()->step();
}

void engineInit(int width, int height, float density)
{
	if(gApp != NULL)
	{
		engine::getInstance()->mRenderer->mDensity = density;
		engine::getInstance()->mRenderer->onSurfaceChanged(width, height);
		engine::getInstance()->mGuiManager->onSurfaceChanged(width, height);

		if (!gApp->mInited)
		{
			gApp->init(width, height);
			gApp->mInited = true;
		}
		else
		{
			gApp->initGPU();
		}

	}
}

void engineSurfaceCreated()
{

	if(gAppOpened)
	{
		renderer::getInstance()->mBloomEnabled = false;
	}

	engine::getInstance()->restoreGPUdatas();
}

void updateInputManager( int action, int pid, float x, float y, float z)
{

	if (!gAppOpened)
		return;

	InputCommand command;
	command.mCommandId = action;
	command.mPid = pid;
	command.mParam1 = x;
	command.mParam2 = y;
	command.mParam3 = z;
	engine::getInstance()->mGame->mCommandList.push_back(command);
}

void pauseEngine()
{
	engine::getInstance()->pause();
}

void resumeEngine()
{
	if (gApp != NULL && gAppOpened)
	{
		footballCraftApp* app = dynamic_cast<footballCraftApp*>(gApp);
		if (app != NULL && app->mGui != NULL)
			if (dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu)) != NULL)
				if(dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu))->buttonGiftClose != NULL )
					if (dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu))->buttonGiftClose->mVisible == true)
						return;

		if (app != NULL && app->mGui != NULL)
			if (dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu)) != NULL)
				if(dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu))->buttonCloseGameService != NULL )
					if (dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu))->buttonCloseGameService->mVisible == true)
						return;

	}
	engine::getInstance()->resume();
}

void sendWideStringData(int index, std::wstring val)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(gApp);

	switch (index)
	{       
	case MSG_CUSTOM_TEXTBOX_TEXT:
		app->mProfile->mNickName = val;
		app->mPlayer->mNickName = app->mProfile->mNickName;
		app->mProfile->saveProfile();
		break;

	case MSG_CUSTOM_TEXTBOX2_TEXT:
		app->mProfile->mTeamName = val;
		app->mProfile->saveProfile();
		break;

	};
}

void sendStringData(int index, std::string val)
{

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(gApp);

	//onlineMenu* men;
	//profileMenu* menpro;
	switch (index)
	{


	case MSG_MOBILE_ID:
		profileRepository::setMobileId(val);
		break;

	case MSG_COUNTRY_CODE:
		profileRepository::setCountryCode(val);
		break;

	case MSG_LANGUAGE_CODE:
		setLanguage(languageFromCode(val));
		break;

	case MSG_SAVE_PATH:
		profileRepository::setSavePath(val);
		break;

	case MSG_TIME:
		profileRepository::setTime(val);		
		break;


	case MSG_OWNER_NETWORK_ID:
		app->setOwnerNetworkId(val);
		break;

	case MSG_LAST_PLAYED_DATE:

		profileRepository::setDate(val);		
		break;

	case MSG_STORE_IN_APP_ITEM1_PRICE:
		dynamic_cast<storeMenu*>(app->mGui->getMenu(gui::StoreMenu))->buttonPurchases[0]->mText = val;
		break;
	case MSG_STORE_IN_APP_ITEM2_PRICE:
		dynamic_cast<storeMenu*>(app->mGui->getMenu(gui::StoreMenu))->buttonPurchases[1]->mText = val;
		break;
	case MSG_STORE_IN_APP_ITEM3_PRICE:
		dynamic_cast<storeMenu*>(app->mGui->getMenu(gui::StoreMenu))->buttonPurchases[2]->mText = val;
		break;
	case MSG_STORE_IN_APP_ITEM4_PRICE:
		dynamic_cast<storeMenu*>(app->mGui->getMenu(gui::StoreMenu))->buttonPurchases[3]->mText = val;
		break;
	case MSG_STORE_IN_APP_ITEM5_PRICE:
		dynamic_cast<storeMenu*>(app->mGui->getMenu(gui::StoreMenu))->buttonPurchases[4]->mText = val;
		break;
	case MSG_STORE_IN_APP_ITEM6_PRICE:
		dynamic_cast<storeMenu*>(app->mGui->getMenu(gui::StoreMenu))->buttonPurchases[5]->mText = val;
		break;
	};


}

std::wstring getWideStringData(int index)
{


	if(gAppOpened)
	{
		footballCraftApp* app = dynamic_cast<footballCraftApp*>(gApp);
		switch (index)
		{
		case MSG_CUSTOM_TEXTBOX_TEXT:
			return app->mPlayer->mNickName;
			break;
		case MSG_CUSTOM_TEXTBOX2_TEXT:
			return app->mProfile->mTeamName;
			break;

		case MSG_RIVAL_NICK_NAME:
			return app->mRivalInitNetworkInfo.mUserPlayerData.mPlayerNickName;
			break;

		case MSG_SCORE_TYPE_3:
			return app->mProfile->mBestGoals[0].mNickName;

			break;
		case MSG_SCORE_TYPE_5:
			return app->mProfile->mPlayerTodaysBestGoal.mNickName;
			break;


		};

	}
	return L"";
}

std::string getStringData(int index)
{


	if(gAppOpened)
	{
		footballCraftApp* app = dynamic_cast<footballCraftApp*>(gApp);
		switch (index)
		{
		case MSG_MOBILE_ID:
			return app->mProfile->mDeviceId;
			break;
		case MSG_COUNTRY_CODE:
			return app->mProfile->mCountry;
			break;

		case MSG_SCORE_TYPE_4:
			return app->mProfile->mBestGoals[0].mCountry;
			break;
		case MSG_SCORE_TYPE_6:
			return app->mProfile->mPlayerTodaysBestGoal.mCountry;
			break;
		case MSG_SAVE_GAME_NAME:
			return app->mRequestedSavedGameName;
			break;

		};
	}
	return "";
}

float getFloatData(int index)
{
	if(!gAppOpened)
		return -1.0f;

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(gApp);

	switch (index)
	{




	};
	return -1.0f;
}

void sendFloatData(int index, float val)
{

}



void sendIntData(int index, int val)
{
	//if(!gAppOpened)
	//return;

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(gApp);
	/*onlineMenu* men;
	purchaseMenu* menp;*/
	mainMenu* mmen;

	switch (index)
	{
    case MSG_PRO_VERSION:
        app->mProfile->mProVersion = val;
        break;
            
    case MSG_RESTORE_PURCHASES:
        app->reqRestorePurchases = val;
        break;
		
	case MSG_DEVICE_QUALITY:
		profileRepository::setDeviceQuality(val);
		break;
	case MSG_ADD_FREQ:
		 app->mAdShowFrequency = val;
		break;
	case MSG_SAVE_LOAD:
		 app->reqSaveLoad = val;
		break;
	case MSG_SAVE:
        app->reqSave = val;
        break;
	case MSG_LOAD:
        app->reqLoad = val;
        break;
	case MSG_EXIT_INFO:

		mmen = dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu));
		if (mmen != NULL)			
		{
			if (val == 1 && app->mGameStatus == footballCraftApp::MenuStatus && app->mGui->mCurrentMenuEnum == gui::MainMenu)
			{
				if(!app->mGamePaused)
					askForExit();					
			}	
			if (val == 0)
			{
				app->reqExit = 0;
			}
		}

		break;


	case MSG_SIGNED_IN:
		engine::getInstance()->resume();
		app->mSignedIn = val;

		break;

	case MSG_PEER_LEFT:
		if (val == 1)
			app->mRivalLeaved = true;

		break;



	case MSG_ONLINE_INVITES:

		if (dynamic_cast<playMenu*>(app->mGui->getMenu(gui::PlayMenu)) != NULL)
		{
			dynamic_cast<playMenu*>(app->mGui->getMenu(gui::PlayMenu))->mOnlineInvites = val;
			if (app->mGameStatus == footballCraftApp::MenuStatus /*&& app->mGui->mCurrentMenuEnum == gui::PlayMenu*/)
			{
				if (val > 0 )
				{
					dynamic_cast<playMenu*>(app->mGui->getMenu(gui::PlayMenu))->imageInvites->mVisible = true;
					engine::getInstance()->mSoundManager->playSound(14);
				}
				else
				{
					dynamic_cast<playMenu*>(app->mGui->getMenu(gui::PlayMenu))->imageInvites->mVisible = false;
				}
			}
		}

		break;

	case MSG_OUT_TIME:


		if (app->mGameStatus == footballCraftApp::MenuStatus && val > 3 && app->mLikeOperation > 0)
		{

			if (app->mLikeOperation == 1)
			{
				app->mProfile->mFacebookLiked = 1;
				app->mProfile->mGold += 25000;
				dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu))->updateGoldLabel();
				app->mProfile->saveProfile();
			}
			else if (app->mLikeOperation == 2)
			{
				app->mProfile->mTwitterFollowed = 1;
				app->mProfile->mGold += 25000;
				dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu))->updateGoldLabel();
				app->mProfile->saveProfile();
			}
			else if (app->mLikeOperation == 3)
			{
				app->mProfile->mYoutubeSubscribed = 1;
				app->mProfile->mGold += 25000;
				dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu))->updateGoldLabel();
				app->mProfile->saveProfile();
			}
			else if (app->mLikeOperation == 4)
			{
				app->mProfile->mRatedUs = 1;
#ifdef PRIZE_ENABLED_FOR_RATE
				app->mProfile->mGold += 50000;
				dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu))->updateGoldLabel();
#endif
				app->mProfile->saveProfile();
			}

			app->mLikeOperation  = -1;

		}

			if (app != NULL && app->mGui != NULL)
				if (dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu)) != NULL)
					if(dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu))->buttonGiftClose != NULL )
								if (dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu))->buttonGiftClose->mVisible == true)
								{

									giftclose_click(0,0,0,0, false);
									gift_click(0, 0, 0, 0, false);
								}





			break;

	case MSG_CHART_INITED:
		app->mProfile->mChartInited = val;
		app->mProfile->saveProfile();
		break;

	case MSG_HANDLE_INVITES:
		app->reqHandleInvites = val;
		break;


	case MSG_SHARE:
		app->reqShare = val;
		break;



	case MSG_PREPARE_NEW_ONLINE:
		app->prepareNewOnline();
		break;

	case MSG_INVITE_REQ:
		app->reqInvite = val;
		break;

	case MSG_DISCONNECT_REQ:
		app->reqDisconnect = val;
		break;
	case MSG_STATUS_DATA_READY:
		app->statusDataReady = val;
		break;


	case MSG_CREATE_GAME_FAILED:

		if (val == 1)
		{
			app->labelAutoMatchTimer->mVisible = false;
			app->enableMenu();
			dynamic_cast<playMenu*>(app->mGui->getMenu(gui::PlayMenu))->mShowGameError = true;
			app->mPlayer->getPropertiesFromProfile();
			app->mGui->setMenu(gui::PlayMenu);
		}
		break;

	case MSG_SIGN_OPERATION:
		app->reqSignOperation = val;
		break;

	case MSG_AUTOMATCH_REQ:
		app->reqAutoMatch = val;
		break;

	case MSG_IS_CPU_MULTIPLAYER:
		app->mIsCpuMultiplayer = (val != 0);
		break;


	case MSG_CUSTOM_TEXTBOX_VISIBILITY:
		app->mNickNameEditTextVisibilityRequest = val;
		break;

	case MSG_CUSTOM_TEXTBOX2_VISIBILITY:
		app->mTeamNameEditTextVisibilityRequest = val;
		break;

	case MSG_HIGH_SCORE_LISTS:
		app->reqHighScores = val;
		break;

	case MSG_CHECK_ACHIVEMENTS:			
		app->reqCheckAchivements = val;
		break;

	case MSG_CUSTOM_TEXTBOX_CHECK:
		app->mNickNameEditTextCheckRequest = val;
		break;
		
	case MSG_STORE_READY:
		profileRepository::setMarketReady(val);		
		break;
	case MSG_ADD1_READY:
		profileRepository::setAdvertisementReady(0, val);
		break;
	case MSG_ADD2_READY:
		profileRepository::setAdvertisementReady(1, val);
		break;
	case MSG_ADD3_READY:
		profileRepository::setAdvertisementReady(2, val);

		if(dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu))->buttonGiftClose != NULL )
			if (dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu))->buttonGiftClose->mVisible == true)
				gift_click(0,0,0,0, false);
		break;
	case MSG_STORE_IN_APP_PRODUCT:
		app->reqInAppProduct = val;
		break;

	case MSG_LIKE_PAGES:
		app->reqLikePages = val;
		break;

	case MSG_WATCH_VIDEO:
		app->reqWatchVideo = val;
		break;
	case MSG_MOREAPPS_REQ:
		app->reqMoreapps = val;
		break;
	case MSG_GOLD_PLUS:
			if (val > 0)
			{
				app->mProfile->mGold += val;
				if (val > 50000)
				{
					app->mProfile->mPurchaseCount ++;
					app->mProfile->mProVersion = 1;
				}
			}
			else
			{
				app->mProfile->mGold += val;
				app->mProfile->mPurchaseCount --;
				if (app->mProfile->mPurchaseCount <= 0)
					app->mProfile->mProVersion = 0;
			}
			app->mProfile->saveProfile();
		dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu))->updateGoldLabel();

		if(dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu))->buttonGiftClose != NULL )
			if (dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu))->buttonGiftClose->mVisible == true)
			{

				giftclose_click(0,0,0,0, false);
				gift_click(0, 0, 0, 0, false);
			}
			break;
			
	case MSG_BANNER_ACTIVE:
		app->reqBanner = val;
		break;
	case MSG_INTERSTITIAL:
		app->reqInterstitial = val;
		break;



	};
}


int getIntData(int index)
{
	if(!gAppOpened)
		return 0;


	footballCraftApp* app = dynamic_cast<footballCraftApp*>(gApp);
	int y,m,d;
	
	int count;


    std::stringstream ss;

    switch (index)
	{
            
    case MSG_RESTORE_PURCHASES:
        return (int)app->reqRestorePurchases;
            
        break;
            
    case REPLAY_DATA_0_SIZE:
       
        ss << app->mSavePath;
        ss << "/playerbestgoal0.rep";
        app->loadReplay(ss.str().c_str());
        
        return (int)app->mShotCalculator->mReplayData->mReplayRawData.getSerializedSize();
        
        break;
        
    case REPLAY_DATA_1_SIZE:
            
        ss << app->mSavePath;
        ss << "/playertodaysbestgoal.rep";
        app->loadReplay(ss.str().c_str());
            
        return (int)app->mShotCalculator->mReplayData->mReplayRawData.getSerializedSize();
            
        break;
        

    case NETWORK_INIT_INFO_SIZE:
        return  (int)app->mUserInitNetworkInfo.getSerializedSize() + 8;
        break;
            
    case SHOOT_CONFIRM_INFO_SIZE:
        return  (int)app->mUserShotConfirmNetworkInfo.getSerializedSize() + 8;
        break;
            
    case MSG_PROFILE_DATA_SIZE:
        return  (int)app->mProfile->getSerializedSize();
        break;
	case MSG_SAVE:
        return  app->reqSave;
        break;
	case MSG_LOAD:
        return  app->reqLoad;
        break;
	case MSG_SAVE_LOAD:
		return  app->reqSaveLoad;
		break;

	case MSG_GOLD_COUNT:
		return  app->mProfile->mGold;
		break;
	case MSG_SKILL_COUNT:
		count = 0;
		count += app->mProfile->mShotPowerStars;
		count += app->mProfile->mSwerveStars;
		count += app->mProfile->mPokerFaceStars;
		count += app->mProfile->mKeeperSizeStars;
		count += app->mProfile->mKeeperSpeedStars;
		count += app->mProfile->mKeeperAnticipitationStars;
		if (app->mProfile->mBallType == 1)
			count += 1;
		if (app->mProfile->mBallType == 2)
			count += 2;
		if (app->mProfile->mShoeType == 1 || app->mProfile->mShoeType == 2)
			count += 1;
		if (app->mProfile->mShoeType == 3)
			count += 2;
		if (app->mProfile->mShoeType == 4)
			count += 4;
		return  count;
		break;

	case MSG_SHIRT_NUMBER:
		return  app->mPlayer->mShirtNumber;
		break;

	case MSG_RIVAL_SHIRT_NUMBER:
		return  app->mRivalInitNetworkInfo.mUserPlayerData.mPlayerShirtNumber;
		break;

	case MSG_CHART_INITED:
		return  app->mProfile->mChartInited;
		break;

	case MSG_CURRENT_STATUS:
		return  (int)app->mGameStatus;
		break;

	case MSG_SHARE:
		return app->reqShare;
		break;

	case MSG_EXIT_INFO:
		return app->reqExit;
		break;


	case MSG_HANDLE_INVITES:
		return  app->reqHandleInvites;
		break;

	case MSG_INVITE_REQ:
		return  app->reqInvite;
		break;

	case MSG_DISCONNECT_REQ:
		return  app->reqDisconnect;
		break;


	case MSG_PARTIPICANT_MODE:
		return  app->mParticipantMode;
		break;

	case MSG_STATUS_DATA_READY:
		return  app->statusDataReady;
		break;

	case MSG_SIGN_OPERATION:
		return  app->reqSignOperation;
		break;

	case MSG_AUTOMATCH_REQ:
		return app->reqAutoMatch;
		break;

	case MSG_IS_CPU_MULTIPLAYER:
		return app->mIsCpuMultiplayer ? 1 : 0;
		break;

	case MSG_USER_PLAYER_TURN:
		return app->mUserPlayerTurn ? 1 : 0;
		break;

	case MSG_MULTIPLAYER_SHOT_INDEX:
		return app->mMultiplayerCurrentShotIndex;
		break;


	case MSG_CUSTOM_TEXTBOX_VISIBILITY:
		return app->mNickNameEditTextVisibilityRequest;
		break;

	case MSG_CUSTOM_TEXTBOX2_VISIBILITY:
		return app->mTeamNameEditTextVisibilityRequest;
		break;

	case MSG_HIGH_SCORE_LISTS:
		return app->reqHighScores;
		break;

	case MSG_CUSTOM_TEXTBOX_CHECK:
		return app->mNickNameEditTextCheckRequest;
		break;

	case MSG_GAME_COUNT:
		return app->mProfile->mTotalShots;
		break;

	case MSG_CAN_NAVIGATE:
		if (app->mGameStatus == footballCraftApp::MenuStatus && app->mGui->mCurrentMenuEnum == gui::MainMenu)
		{
			if(dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu))->buttonDailyBonusClose != NULL )
				if (dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu))->buttonDailyBonusClose->mVisible == true)
					return 1;
			if(dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu))->buttonGiftClose != NULL )
				if (dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu))->buttonGiftClose->mVisible == true)
					return 1;
			if(dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu))->buttonCloseGameService != NULL )
				if (dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu))->buttonCloseGameService->mVisible == true)
					return 1;
			return 0;
		}
		return 1;
		break;
		
		case MSG_CHECK_ACHIVEMENTS:			
		return app->reqCheckAchivements;
		break;
		

	case MSG_SCORE_TYPE_1:
		return app->mProfile->mBestGoals[0].mScore;
		break;

	case MSG_SCORE_TYPE_18:
		return app->mProfile->mBestGoals[9].mScore;
		break;

	case MSG_SCORE_TYPE_2:
		profileRepository::getDate(&y,&m,&d);
		if (app->mProfile->mPlayerTodaysBestGoal.mDay == d)
			return app->mProfile->mPlayerTodaysBestGoal.mScore;
		else
			return 0;
		break;

	case MSG_SCORE_TYPE_7:
		return app->mProfile->mBestGoals[0].mYear;
		break;

	case MSG_SCORE_TYPE_8:
		return app->mProfile->mBestGoals[0].mMonth;
		break;

	case MSG_SCORE_TYPE_9:
		return app->mProfile->mBestGoals[0].mDay;
		break;

	case MSG_SCORE_TYPE_10:
		return app->mProfile->mPlayerTodaysBestGoal.mYear;
		break;

	case MSG_SCORE_TYPE_11:
		return app->mProfile->mPlayerTodaysBestGoal.mMonth;
		break;

	case MSG_SCORE_TYPE_12:
		return app->mProfile->mPlayerTodaysBestGoal.mDay;
		break;

	case MSG_SCORE_TYPE_13:
		return app->mProfile->mBestSurvivalScore;
		break;

	case MSG_SCORE_TYPE_14:
		return app->mProfile->mOnlineMedals;
		break;

	case MSG_SCORE_TYPE_15:
		return app->mProfile->mTotalScore;
		break;

	case MSG_SCORE_TYPE_16:
		return app->mProfile->mBestGoalsInARow;
		break;

	case MSG_SCORE_TYPE_17:
		return app->mProfile->mTotalShots;
		break;

	case MSG_STORE_IN_APP_PRODUCT:
		return app->reqInAppProduct;
		break;

	
	case MSG_LIKE_PAGES:
		return app->reqLikePages;
		break;

	case MSG_WATCH_VIDEO:
		return app->reqWatchVideo;
		break;
	case MSG_MOREAPPS_REQ:
		return app->reqMoreapps;
		break;
	case MSG_PRO_VERSION:
		return app->mProfile->mProVersion;
		break;
	case MSG_BANNER_ACTIVE:
		return app->reqBanner;
		break;
	case MSG_INTERSTITIAL:
		return app->reqInterstitial;
		break;

	};
	return 0;
}

void sendAvatarTexture( char *bIn, int size, std::string owner, std::string nick)
{

	if (gApp != NULL)
	{
		footballCraftApp* app = dynamic_cast<footballCraftApp*>(gApp);

		profilePicture pp;
		pp.mTextureBufferSize = size;
		pp.mOwnerid = owner;
		pp.mNickName = nick;
		pp.mTextureBuffer = NULL;
		if (size > 0)
		{
			pp.mTextureBuffer = new unsigned char[size];
			for(int i = 0; i < size; i++)
			{
				pp.mTextureBuffer[i] = bIn[i];
			}
		}

		app->mProfilePictures.push_back(pp);

	}

}


void sendPlateTexture( std::string text)
{


	if (gApp != NULL)
	{
		footballCraftApp* app = dynamic_cast<footballCraftApp*>(gApp);


		LOGE("Plate Texture Request Sended");
		//app->createPlateTexture(text);
	}

}

void backPressed()
{
	if (engine::getInstance()->mGame != NULL)
	{	
		engine::getInstance()->mGame->backPressed();
	}
}

void refreshOrientation()
{



}

unsigned char* getNetwotkData( int index)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(gApp);



	unsigned char* data;
	if (index == 1)
	{
		data = app->mUserStillConnectedNetworkInfo.serialize();
	}
	else if (index == 2)
	{
		data = app->mUserInitNetworkInfo.serialize();
	}
	else if (index == 3)
	{
		data = app->mUserShotConfirmNetworkInfo.serialize();
	}
	else if (index == 4)
	{
		data = new unsigned char[app->mProfile->getSerializedSize()];
		size_t cursor = 0;
		app->mProfile->serialize(data, &cursor);
	}

	return data;

}

void sendHighScore(int index, int ids, int score, std::wstring nickName, std::string country, std::string deviceId, int year, int month, int day, unsigned char* replaydata, int replaydatasize)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(gApp);

	std::stringstream spath; 
	spath << app->mSavePath;   		

	if (index >= 50)
	{
		spath << "/worldtodaysbestgoal";
		spath << index - 50;
		spath << ".rep";



		if (app->mProfile->mTodaysBestGoals[index - 50].mScore > 0)
			remove(spath.str().c_str());

		app->mProfile->mTodaysBestGoals[index - 50].mCountry = country;
		app->mProfile->mTodaysBestGoals[index - 50].mDay = day;
		app->mProfile->mTodaysBestGoals[index - 50].mDeviceId = deviceId;
		app->mProfile->mTodaysBestGoals[index - 50].mId = ids;
		app->mProfile->mTodaysBestGoals[index - 50].mMonth = month;
		app->mProfile->mTodaysBestGoals[index - 50].mNickName = nickName;
		app->mProfile->mTodaysBestGoals[index - 50].mScore = score;
		app->mProfile->mTodaysBestGoals[index - 50].mYear = year;

	}
	else
	{
		spath << "/worldbestgoal";
		spath << index;
		spath << ".rep";

		if (app->mProfile->mWorldBestGoals[index].mScore > 0)
			remove(spath.str().c_str());

		app->mProfile->mWorldBestGoals[index].mCountry = country;
		app->mProfile->mWorldBestGoals[index].mDay = day;
		app->mProfile->mWorldBestGoals[index].mDeviceId = deviceId;
		app->mProfile->mWorldBestGoals[index].mId = ids;
		app->mProfile->mWorldBestGoals[index].mMonth = month;
		app->mProfile->mWorldBestGoals[index].mNickName = nickName;
		app->mProfile->mWorldBestGoals[index].mScore = score;
		app->mProfile->mWorldBestGoals[index].mYear = year;
	}

	if (replaydatasize > 0)
	{
		FILE* file = fopen(spath.str().c_str(),"wb");

		if (file != NULL)
		{
			int chunk = 818;


			fwrite(&chunk, sizeof(int), 1, file);

			fwrite(&replaydatasize, sizeof(int), 1, file);

			fwrite(replaydata, sizeof(unsigned char), replaydatasize, file);

			fflush(file);
			fclose(file);
		}
	}

}

unsigned char* getBestGoalReplayData(int index)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(gApp);

	std::stringstream ss;
	ss << app->mSavePath;
	if (index == 0)
		ss << "/playerbestgoal0.rep";	
	else if (index == 1)
		ss << "/playertodaysbestgoal.rep";	
	app->loadReplay(ss.str().c_str());

	int size = app->mShotCalculator->mReplayData->mReplayRawData.getSerializedSize();
	size_t cursor = 0;
	unsigned char* data = new unsigned char[size];
	app->mShotCalculator->mReplayData->mReplayRawData.serialize(data, &cursor);

	return data;
}

void sendNetwotkData(unsigned char* jbIn, int size, std::string sender)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(gApp);

	if (gApp != NULL)
	{
		unsigned char* data = jbIn;

		int type = (data[0] << 24) + (data[1] << 16) + (data[2] << 8) + data[3];
		if (type == 1)
		{
			//LOGE("stillConnectedNetworkInfo NETWORK MESSAGE TAKEN");
			stillConnectedNetworkInfo mesin;
			mesin.mPlayerNetworkId = sender;
			mesin.deserialize(data);
			//app->mCarNetworkInfoMessages.push_back(mesin); // do something with connection check
		}
		else if (type == 2)
		{
			LOGE("initNetworkInfo NETWORK MESSAGE TAKEN");
			initNetworkInfo mesin;
			mesin.mPlayerNetworkId = sender;
			mesin.deserialize(data);
			app->mRivalInitNetworkInfo = mesin;
		}
		else if (type == 3)
		{
			LOGE("shotConfirmNetworkInfo NETWORK MESSAGE TAKEN");
			shotConfirmNetworkInfo mesin;
			mesin.mPlayerNetworkId = sender;
			mesin.deserialize(data);
			app->mRivalShotConfirmNetworkInfo = mesin;
		}
		else if (sender.compare("savedgame") == 0)
		{
			int sizetest = (data[3] << 24) + (data[2] << 16) + (data[1] << 8) + data[0];
			size_t cursor = 0;
			app->mProfile->deserialize(data, &cursor);
			app->mPlayer->getPropertiesFromProfile();
			dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu))->updateGoldLabel();
			app->saveReplaysFromProfile();
			app->mProfile->saveProfile();

		}
	}

}

void sendAchivementStatus(int index, int val)
{
	if (gApp != NULL)
	{
		footballCraftApp* app = dynamic_cast<footballCraftApp*>(gApp);

		app->mProfile->mAchivementStatus[index] = val;

		if (val == 2)
		{
			app->mProfile->mGold += app->mProfile->mAchivementRewards[index];
			
			if (app->mGui->getMenu(gui::MainMenu) != NULL)
			dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu))->updateGoldLabel();
		}
		app->mProfile->saveProfile();
	}
}

int getAchivementStatus(int index)
{
	if (gApp != NULL)
	{
		footballCraftApp* app = dynamic_cast<footballCraftApp*>(gApp);

		return app->mProfile->mAchivementStatus[index];
	}
	return 0;
}

void saveHighScores()
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(gApp);
	app->mProfile->saveHighScores();
}

void sendSavedGame(int index, std::string saveddate, std::string filename)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(gApp);
	if (index < MAX_SAVED_GAME)
	{
		app->mProfile->mSavedGames[index].mSavedDate = saveddate;
		app->mProfile->mSavedGames[index].mFileName = filename;
		app->mProfile->mSavedGames[index].mValid = true;
        
        if (app->mGui->getMenu(gui::MainMenu) != NULL)
           if( dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu)) != NULL)
           {
               dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu))->labelSavedDate[index]->mText = app->mProfile->mSavedGames[index].mSavedDate;
               dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu))->labelSavedName[index]->mText = app->mProfile->mSavedGames[index].mFileName;
           }
	}
	
}

void sendNickNameTexture(int index, unsigned char* jbIn, int size)
{

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(gApp);


	if (index == 0)
	{
		if (app != NULL)
		{
			if (app->mNickTextureBuffer != NULL)
			{
				delete[] app->mNickTextureBuffer;
				app->mNickTextureBuffer = NULL;
			}

			app->mNickTextureBufferSize = size;
			app->mNickTextureBuffer = new unsigned char[size];
			for(int i = 0; i < size; i++)
			{
				app->mNickTextureBuffer[i] = jbIn[i];
			}

			app->mNickTextureDirty = true;
		}
	}
	else if (index == 1)
	{
		if (app != NULL)
		{
			if (app->mRivalNickTextureBuffer != NULL)
			{
				delete[] app->mRivalNickTextureBuffer;
				app->mRivalNickTextureBuffer = NULL;
			}

			app->mRivalNickTextureBufferSize = size;
			app->mRivalNickTextureBuffer = new unsigned char[size];
			for(int i = 0; i < size; i++)
			{
				app->mRivalNickTextureBuffer[i] = jbIn[i];
			}

		}
	}



	if (engine::getInstance()->mSurfaceCreated)
	{
		if (index == 0)
			app->reloadNickNameTexture();
		else if (index == 1)
			app->reloadRivalNickNameTexture();
	}

	// todo try to delete jbIn

}
#endif







