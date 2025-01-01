package com.digitaldash.digitalsoccer;


import com.google.android.gms.ads.*;
import com.google.android.gms.auth.api.identity.BeginSignInRequest;
import com.google.android.gms.auth.api.identity.Identity;
import com.google.android.gms.auth.api.identity.SignInClient;
import com.google.android.gms.auth.api.identity.SignInCredential;
import com.google.android.gms.auth.api.signin.GoogleSignIn;
import com.google.android.gms.auth.api.signin.GoogleSignInAccount;
import com.google.android.gms.auth.api.signin.GoogleSignInClient;
import com.google.android.gms.auth.api.signin.GoogleSignInOptions;
import com.google.android.gms.common.ConnectionResult;
import com.google.android.gms.common.api.ApiException;
import com.google.android.gms.common.api.GoogleApiClient;
import com.google.android.gms.common.api.PendingResult;
import com.google.android.gms.common.images.ImageManager;
import com.google.android.gms.drive.Drive;
import com.google.android.gms.games.Games;
import com.google.android.gms.games.GamesActivityResultCodes;
import com.google.android.gms.games.GamesStatusCodes;
import com.google.android.gms.games.SnapshotsClient;
import com.google.android.gms.games.snapshot.Snapshot;
import com.google.android.gms.games.snapshot.SnapshotMetadata;
import com.google.android.gms.games.snapshot.SnapshotMetadataChange;
import com.google.android.gms.games.snapshot.Snapshots;

import com.google.android.gms.ads.AdRequest;
import com.google.android.gms.ads.MobileAds;
import com.google.android.gms.ads.interstitial.InterstitialAd;
import com.google.android.gms.ads.interstitial.InterstitialAdLoadCallback;


import com.digitaldash.digitalsoccer.R;


import android.content.IntentSender;
import android.net.Uri;
import android.os.AsyncTask;
import android.os.Build;
import android.os.Bundle;
import android.os.Handler;
import android.provider.MediaStore;
import android.annotation.SuppressLint;
import android.app.Activity;
import android.app.AlertDialog;

import android.widget.Button;
import android.view.View;
import android.view.MotionEvent;
import android.view.View.OnTouchListener;

import java.io.BufferedOutputStream;
import java.io.BufferedReader;
import java.io.ByteArrayOutputStream;
import java.io.FileNotFoundException;
import java.io.IOException;
import java.io.InputStream;
import java.io.InputStreamReader;
import java.io.OutputStream;
import java.math.BigInteger;
import java.net.HttpURLConnection;
import java.net.URL;
import java.sql.Blob;
import java.text.SimpleDateFormat;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.Calendar;
import java.util.List;
import java.util.Random;
import java.util.Timer;
import java.util.TimerTask;

import org.json.JSONArray;
import org.json.JSONException;
import org.json.JSONObject;


import msA.Engine.game;
import android.content.Context;
import android.content.DialogInterface;
import android.content.Intent;
import android.content.IntentFilter;
import android.content.IntentSender.SendIntentException;
import android.content.pm.ActivityInfo;
import android.graphics.Bitmap;
import android.graphics.BitmapFactory;
import android.graphics.Canvas;
import android.graphics.Color;
import android.graphics.Paint;
import android.graphics.Rect;
import android.graphics.Typeface;
import android.graphics.drawable.BitmapDrawable;
import android.graphics.drawable.Drawable;
import android.hardware.Sensor;
import android.hardware.SensorEvent;
import android.hardware.SensorEventListener;
import android.hardware.SensorManager;
import android.text.Editable;
import android.text.InputFilter;
import android.text.TextWatcher;
import android.util.DisplayMetrics;
import android.util.Log;
import android.view.KeyCharacterMap;
import android.view.KeyEvent;
import android.view.ViewConfiguration;
import android.view.ViewGroup;
import android.view.Window;
import android.view.WindowManager;
import android.widget.EditText;
import android.widget.ImageView;
import android.widget.RelativeLayout;
import android.widget.Toast;

import androidx.annotation.NonNull;

import com.chartboost.sdk.CBLocation;
import com.chartboost.sdk.Chartboost;
import com.chartboost.sdk.ChartboostDelegate;
import com.chartboost.sdk.InPlay.CBInPlay;
import com.chartboost.sdk.Libraries.CBLogging.Level;
import com.chartboost.sdk.Model.CBError.CBClickError;
import com.chartboost.sdk.Model.CBError.CBImpressionError;

import com.android.billingclient.api.BillingClient;
import com.android.billingclient.api.BillingClient.*;
import com.android.billingclient.api.BillingClientStateListener;
import com.android.billingclient.api.PurchasesResponseListener;
import com.android.billingclient.api.PurchasesUpdatedListener;
import com.android.billingclient.api.BillingResult;
import com.android.billingclient.api.Purchase;
import com.android.billingclient.api.BillingClient.BillingResponseCode;
import com.android.billingclient.api.SkuDetails;
import com.android.billingclient.api.SkuDetailsParams;
import com.android.billingclient.api.SkuDetailsResponseListener;
import com.android.billingclient.api.ConsumeParams;
import com.android.billingclient.api.ConsumeResponseListener;
import com.android.billingclient.api.AcknowledgePurchaseParams;


import com.google.android.gms.*;
import com.google.android.gms.tasks.OnCompleteListener;
import com.google.android.gms.tasks.OnSuccessListener;
import com.google.android.gms.tasks.Task;

public class DigitalSoccerActivity extends Activity 
implements SensorEventListener,
GoogleApiClient.ConnectionCallbacks,
GoogleApiClient.OnConnectionFailedListener
{
	
    
    private Handler mHandler = new Handler();
	
	public view mView;
	
	public boolean mUsesAccelerometer;
	
	public boolean mExited;
	
	public boolean mAddInited;	
	
	public boolean mInitialized;
	
	public boolean mPaused;
	
	public int mOrientation;
	
	public ReplayNetUpdater mReplayNetUpdater;
	
	SensorManager mSensorManager;
	
	Sensor mAccelerometer;
	
	public boolean mSensorRegistered;
		
	public AdView mAdView;
	
	public InterstitialAd mInterstitialAd;
	
	public RelativeLayout mLayout;
	
	public boolean mChartboostInited;
	
	public boolean mFirstStart = true;

	boolean mHasPermanentMenuKey = true;
	boolean mHasBackKey = true;
	
	public long mLastCheckTime;
	
	String mRoomId;
	String mMyParticipantId;

	
	private static final int RC_SAVED_GAMES = 9009;
	
	private static int REQUEST_CODE_RESOLVE_ERR = 9002;
	// request code for the "select players" UI// can be any number as long as it's unique
	final static int RC_SELECT_PLAYERS = 10000;
	
	String mIncomingInvitationId;
	// arbitrary request code for the waiting room UI.// This can be any integer that's unique in your Activity.
	final static int RC_WAITING_ROOM = 10002;
	
	// request code (can be any number, as long as it's unique)
	final static int RC_INVITATION_INBOX = 10001;
	
	// (arbitrary) request code for the purchase flow
    static final int RC_REQUEST_AI_APP = 10003;
	
	int mWaitingPlayerImageCount;
		
	boolean mSendMarketReadySignal;

	private boolean verifyValidSignature(String signedData, String signature) {
		try {

			// To get key go to Developer Console > Select your app > Development Tools > Services &amp; APIs.
			String base64Key = "<PLAY_LICENSE_KEY>";
			return Security.verifyPurchase(base64Key, signedData, signature);
		} catch (IOException e) {
			return false;
		}
	}

	private void handlePurchase(Purchase purchase) {

		//if item is purchased
		if (purchase.getPurchaseState() == Purchase.PurchaseState.PURCHASED)
		{
			if (!verifyValidSignature(purchase.getOriginalJson(), purchase.getSignature())) {
				// Invalid purchase
				// show error to user
				return;

			}
			// else purchase is valid
			//if item is purchased and not consumed
			if (!purchase.isAcknowledged()) // maybe remove this if
			{
				ConsumeParams consumeParams = ConsumeParams.newBuilder()
						.setPurchaseToken(purchase.getPurchaseToken())
						.build();

				int amount = 125000;

				if (purchase.getSkus().get(0).equals("digitalsoccer_250000_gold"))
				{
					amount = 125000;
				}
				else if(purchase.getSkus().get(0).equals("digitalsoccer_500000_gold"))
				{
					amount = 250000;
				}
				else if(purchase.getSkus().get(0).equals("digitalsoccer_1000000_gold"))
				{
					amount = 500000;
				}
				else if(purchase.getSkus().get(0).equals("digitalsoccer_2500000_gold"))
				{
					amount = 1250000;
				}
				else if(purchase.getSkus().get(0).equals("digitalsoccer_5000000_gold"))
				{
					amount = 2500000;
				}
				else if(purchase.getSkus().get(0).equals("digitalsoccer_10000000_gold"))
				{
					amount = 5000000;
				}
				final int purcAmount = amount;
				billingClient.consumeAsync(consumeParams, new ConsumeResponseListener() {
					@Override
					public void onConsumeResponse(BillingResult billingResult, String purchaseToken) {
						if (billingResult.getResponseCode() == BillingClient.BillingResponseCode.OK) {


							msA.Engine.game.sendIntData(41, purcAmount);

						}
					}
				});
			}
		}
		//if purchase is pending
		else if(  purchase.getPurchaseState() == Purchase.PurchaseState.PENDING)
		{
			//Toast.makeText(getApplicationContext(),
			//		purchaseItemIDs.get(index)+" Purchase is Pending. Please complete Transaction", Toast.LENGTH_SHORT).show();
		}
		//if purchase is refunded or unknown
		else if( purchase.getPurchaseState() == Purchase.PurchaseState.UNSPECIFIED_STATE)
		{
			//Toast.makeText(getApplicationContext(), purchaseItemIDs.get(index)+" Purchase Status Unknown", Toast.LENGTH_SHORT).show();
		}


	}

	private PurchasesUpdatedListener purchasesUpdatedListener = new PurchasesUpdatedListener() {
		@Override
		public void onPurchasesUpdated(BillingResult billingResult, List<Purchase> purchases) {

			if (billingResult.getResponseCode() == BillingResponseCode.OK
					&& purchases != null) {
				for (Purchase purchase : purchases) {
					handlePurchase(purchase);
				}
			}
			//if item already purchased then check and reflect changes
			else if (billingResult.getResponseCode() == BillingClient.BillingResponseCode.ITEM_ALREADY_OWNED) {

			}
			else if (billingResult.getResponseCode() == BillingResponseCode.USER_CANCELED) {
				// Handle an error caused by a user cancelling the purchase flow.
				//msA.Engine.game.sendIntData(41, -125000);
			} else {
				// Handle any other error codes.
			}
		}
	};

	public List<SkuDetails> skuDetailsArray;


	public BillingClient billingClient;

    /** Called when the activity is first created. 
     * @param RelativeLayout(this) */
    @Override
    public void onCreate(Bundle savedInstanceState) {
    
    
    	initValues();
    	
    	super.onCreate(savedInstanceState);
    	
    	initWindow();
    	
    	initChartboost();
    	
        initEditText();
  
        initAdMob();
           
        initInAppPurchase();
        
        initGooglePlayLibs();
        
        if (mUsesAccelerometer)
        	initAccelerometer();
     
        mReplayNetUpdater = new ReplayNetUpdater();
        mReplayNetUpdater.run();
	}
    
   
    
    private Runnable decor_view_settings = new Runnable()
    {
        @SuppressLint("NewApi")
		public void run() 
        {
        	if (getWindow().getDecorView() != null && !mHasPermanentMenuKey && !mHasBackKey)
        	{
        		try
        		{
	            getWindow().getDecorView().setSystemUiVisibility(
	                    View.SYSTEM_UI_FLAG_LAYOUT_STABLE
	                    | View.SYSTEM_UI_FLAG_LAYOUT_HIDE_NAVIGATION
	                    | View.SYSTEM_UI_FLAG_LAYOUT_FULLSCREEN
	                    | View.SYSTEM_UI_FLAG_HIDE_NAVIGATION
	                    | View.SYSTEM_UI_FLAG_FULLSCREEN
	                    | View.SYSTEM_UI_FLAG_IMMERSIVE_STICKY);
        		}
        		catch (Throwable t)
        		{
        			Log.e( "msA", "Error code for decorview :" + t.toString() );
        		}
        	}
        }
    };
    
    @Override 
    public boolean onKeyDown(int keyCode, KeyEvent event) 
    {
      
        if(keyCode == KeyEvent.KEYCODE_VOLUME_DOWN || keyCode == KeyEvent.KEYCODE_VOLUME_UP)
        {
            mHandler.postDelayed(decor_view_settings, 500);
        }

        return super.onKeyDown(keyCode, event);
    }
    
    @Override
    public void onWindowFocusChanged(boolean hasFocus) 
    {
        super.onWindowFocusChanged(hasFocus);

        if(hasFocus) 
        {
            mHandler.post(decor_view_settings);
        }
    }
    

    
    private PendingResult<Snapshots.CommitSnapshotResult> writeSnapshot(Snapshot snapshot,
            byte[] data, Bitmap coverImage, String desc) {

      	 	
            // Set the data payload for the snapshot
            snapshot.getSnapshotContents().writeBytes(data);

            // Create the change operation
            SnapshotMetadataChange metadataChange = new SnapshotMetadataChange.Builder()
                    .setCoverImage(coverImage)
                    .setDescription(desc)
                    .build();

            // Commit the operation
            return Games.Snapshots.commitAndClose(mView.mGoogleApiClient, snapshot, metadataChange);
    	
    }
    
    private byte[] mSaveGameData;

    void loadFromSnapshot() {
        // Display a progress dialog
        // ...

        AsyncTask<Void, Void, Integer> task = new AsyncTask<Void, Void, Integer>() {
            @Override
            protected Integer doInBackground(Void... params) {
                // Open the saved game using its name.
                Snapshots.OpenSnapshotResult result = Games.Snapshots.open(mView.mGoogleApiClient,
                        mCurrentSaveName, true).await();

                // Check the result of the open operation
                if (result.getStatus().isSuccess()) {
                    Snapshot snapshot = result.getSnapshot();
                    // Read the byte content of the saved game.
                    try {
                        mSaveGameData = snapshot.getSnapshotContents().readFully();
                        msA.Engine.game.sendNetwotkData(mSaveGameData, mSaveGameData.length, "savedgame");
                        
                    } catch (IOException e) {
                        Log.e("msA", "Error while reading Snapshot.", e);
                    }
                } else{
                    Log.e("msA", "Error while loading: " + result.getStatus().getStatusCode());
                }

                return result.getStatus().getStatusCode();
            }

            @Override
            protected void onPostExecute(Integer status) {
                // Dismiss progress dialog and reflect the changes in the UI.
                // ...
            }
        };

        task.execute();
    }
    
    private static final int MAX_SNAPSHOT_RESOLVE_RETRIES = 3;

    /**
     * Conflict resolution for when Snapshots are opened.  Must be run in an AsyncTask or in a
     * background thread,
     */
    Snapshot processSnapshotOpenResult(Snapshots.OpenSnapshotResult result, int retryCount) {
        Snapshot mResolvedSnapshot = null;
        retryCount++;

        int status = result.getStatus().getStatusCode();
        Log.i("msA", "Save Result status: " + status);

        if (status == GamesStatusCodes.STATUS_OK) {
            return result.getSnapshot();
        } else if (status == GamesStatusCodes.STATUS_SNAPSHOT_CONTENTS_UNAVAILABLE) {
            return result.getSnapshot();
        } else if (status == GamesStatusCodes.STATUS_SNAPSHOT_CONFLICT) {
            Snapshot snapshot = result.getSnapshot();
            Snapshot conflictSnapshot = result.getConflictingSnapshot();

            // Resolve between conflicts by selecting the newest of the conflicting snapshots.
            mResolvedSnapshot = snapshot;

            if (snapshot.getMetadata().getLastModifiedTimestamp() <
                    conflictSnapshot.getMetadata().getLastModifiedTimestamp()) {
                mResolvedSnapshot = conflictSnapshot;
            }

            Snapshots.OpenSnapshotResult resolveResult = Games.Snapshots.resolveConflict(
                    mView.mGoogleApiClient, result.getConflictId(), mResolvedSnapshot).await();

            if (retryCount < MAX_SNAPSHOT_RESOLVE_RETRIES) {
                // Recursively attempt again
                return processSnapshotOpenResult(resolveResult, retryCount);
            } else {
                // Failed, log error and show Toast to the user
                String message = "Could not resolve snapshot conflicts";
                Log.e("msA", message);
                Toast.makeText(getBaseContext(), message, Toast.LENGTH_LONG).show();
            }

        }

        // Fail, return null.
        return null;
    }
    
    void saveSnapshot() {
        AsyncTask<Void, Void, Snapshots.OpenSnapshotResult> task =
                new AsyncTask<Void, Void, Snapshots.OpenSnapshotResult>() {
                    @Override
                    protected Snapshots.OpenSnapshotResult doInBackground(Void... params)
                    {
                        Snapshots.OpenSnapshotResult result = Games.Snapshots.open(mView.mGoogleApiClient,
                                mCurrentSaveName, true).await();
                        return result;
                    }

                    @Override
                    protected void onPostExecute(Snapshots.OpenSnapshotResult result) {
                        Snapshot toWrite = processSnapshotOpenResult(result, 0);

                        // Create the new snapshot
	    	            // ...
                        if (toWrite != null)
                        {
		    	            byte[] serializeddata = msA.Engine.game.getNetwotkData(4);	    	            
		    	            int totalgold = msA.Engine.game.getIntData(83);
		    	            int totalskill = msA.Engine.game.getIntData(84);
		    	            
		    	            String desc = "Skill Count : " + Integer.toString(totalskill) + " - Gold : " + Integer.toString(totalgold);
		    	           
		    	            writeSnapshot(toWrite, serializeddata, mView.mCoverImage, desc);
                        }
	    	
                    }
                };

        task.execute();
    }
    public void updateAchivements()
    {
    	try
		{								
			if (mView.mGoogleApiClient != null && mView.mGoogleApiClient.isConnected()) 
			{ 
				for (int i = 0; i < 20; i++)
                {
                    int status = msA.Engine.game.getAchivementStatus(i);
                    		
                    if (status == 1)
                    {
						String achievement_id = "";
						if (i == 0)
							achievement_id = "CgkIhpiy6a0SEAIQAg";
						else if (i == 1)
							achievement_id = "CgkIhpiy6a0SEAIQAw";
						else if (i == 2)
							achievement_id = "CgkIhpiy6a0SEAIQCg";
						else if (i == 3)
							achievement_id = "CgkIhpiy6a0SEAIQDA";						
						else if (i == 4)
							achievement_id = "CgkIhpiy6a0SEAIQBA";
						
						
						else if (i == 5)
	                        achievement_id = "CgkIhpiy6a0SEAIQBw";
	                    else if (i == 6)
	                        achievement_id = "CgkIhpiy6a0SEAIQEA";
	                    else if (i == 7)
	                        achievement_id = "CgkIhpiy6a0SEAIQCw";
	                    else if (i == 8)
	                        achievement_id = "CgkIhpiy6a0SEAIQDg";
	                    else if (i == 9)
	                        achievement_id = "CgkIhpiy6a0SEAIQDQ";
						
						
	                    else if (i == 10)
	                        achievement_id = "CgkIhpiy6a0SEAIQBQ";
	                    else if (i == 11)
	                        achievement_id = "CgkIhpiy6a0SEAIQBg";
	                    else if (i == 12)
	                        achievement_id = "CgkIhpiy6a0SEAIQCA";
	                    else if (i == 13)
	                        achievement_id = "CgkIhpiy6a0SEAIQFw";
	                    else if (i == 14)
	                        achievement_id = "CgkIhpiy6a0SEAIQDw";	
						
						
	                    else if (i == 15)
	                        achievement_id = "CgkIhpiy6a0SEAIQFg";
	                    else if (i == 16)
	                        achievement_id = "CgkIhpiy6a0SEAIQGA";
	                    else if (i == 17)
	                        achievement_id = "CgkIhpiy6a0SEAIQGg";
	                    else if (i == 18)
	                        achievement_id = "CgkIhpiy6a0SEAIQGQ";
	                    else if (i == 19)
	                        achievement_id = "CgkIhpiy6a0SEAIQCQ";	
						
						Games.Achievements.unlock(mView.mGoogleApiClient , achievement_id);
						
						msA.Engine.game.sendAchivementStatus(i, 2);
                    }
                }
    		}
		}
		catch(Exception e)
		{
			//mView.mGoogleApiClient.reconnect();  
		}
    }
   public void sendHighScores()
   {
	  
	    int bestsurvival = msA.Engine.game.getIntData(73);
		if (bestsurvival > 0)
		{
			long senddata = (long)(bestsurvival);						
			Games.Leaderboards.submitScore(mView.mGoogleApiClient, "CgkIhpiy6a0SEAIQEQ", senddata);
		}
		
	    int bestmultiplayer = msA.Engine.game.getIntData(74);
		if (bestmultiplayer > 0)
		{
			long senddata = (long)(bestmultiplayer);						
			Games.Leaderboards.submitScore(mView.mGoogleApiClient, "CgkIhpiy6a0SEAIQEg", senddata);
		}
		
	    int totalscore = msA.Engine.game.getIntData(75);
		if (totalscore > 499)
		{
			long senddata = (long)(totalscore);						
			Games.Leaderboards.submitScore(mView.mGoogleApiClient, "CgkIhpiy6a0SEAIQFA", senddata);
		}
		
	    int goalsinarow = msA.Engine.game.getIntData(76);
		if (goalsinarow > 1)
		{
			long senddata = (long)(goalsinarow);						
			Games.Leaderboards.submitScore(mView.mGoogleApiClient, "CgkIhpiy6a0SEAIQEw", senddata);
		}
		
	    int totalshots = msA.Engine.game.getIntData(77);
		if (totalshots > 0)
		{
			long senddata = (long)(totalshots);						
			Games.Leaderboards.submitScore(mView.mGoogleApiClient, "CgkIhpiy6a0SEAIQFQ", senddata);
		}
	   
   }
   
   @Override
   public void onSaveInstanceState(Bundle outState) {
	   //outState.putString("WORKAROUND_FOR_BUG_19917_KEY", "WORKAROUND_FOR_BUG_19917_VALUE");
	   //super.onSaveInstanceState(outState);
   }

    @Override    protected void onPause() {  
    
    	super.onPause();
    	
    	mPaused = true;
    	
    	mLastCheckTime = java.lang.System.currentTimeMillis();
    	
    	
    	msA.Engine.game.pauseEngine();

    	if (mChartboostInited)
    		Chartboost.onPause(this);



    	Log.i("Application", "Game Paused");
    	
    	if (mSensorRegistered && mUsesAccelerometer)
    	{
    		mSensorManager.unregisterListener(this);
    		mSensorRegistered = false;
    	}
		  
    }     
    
     
    
    @Override    protected void onResume()
    {  
    
    	
    	super.onResume();      
        	
    	long deltaTime =  (java.lang.System.currentTimeMillis() - mLastCheckTime)  / 1000 ;
    	
    	msA.Engine.game.sendIntData(54, (int)deltaTime);

    	if (mChartboostInited)
    		Chartboost.onResume(this);


    	mPaused = false;    	
    	
    	msA.Engine.game.resumeEngine();
    	
    	if (!mSensorRegistered && mUsesAccelerometer)
    	{
    		mSensorManager.registerListener(this, mAccelerometer, SensorManager.SENSOR_DELAY_GAME);
    		mSensorRegistered = true;
    	}
		
    }     
    
 
   
	public void exitFromGame()
    {
    	mExited = true;

    	onPause();
    	
    	mView.onPause();

		if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.LOLLIPOP) {
			finishAndRemoveTask();
		} else {
			finish();
		}
		//super.onBackPressed();
    }
    
    
    @Override 
    public void onBackPressed() { 
    	
    	boolean charthandle = false;

    	if (mChartboostInited)
    		if (Chartboost.onBackPressed())
    			charthandle = true;
      
    	if(!charthandle) 
    	{
	        // Do Here what ever you want do on back press;
	    	int canNavigate = msA.Engine.game.getIntData(10);
	    	if (canNavigate == 1)
	    	{
	    		mView.mBackPressed = true;    		
	    	}
	    	else
	    	{
	    		// make exit request
	    		msA.Engine.game.sendIntData(7, 1);
	    	
	    		
	    	}
    	}
    	
    }
    
    @Override
    public void onAccuracyChanged(Sensor sensor, int accuracy) {
    // can be safely ignored for this demo
    }
    
    @Override
    public void onSensorChanged(SensorEvent event) {
    	
    	mOrientation = getWindowManager().getDefaultDisplay().getRotation();
    	
    	if (mOrientation == 0)
    	{
    		mView.mSensorX = event.values[1];
        	mView.mSensorY = -event.values[0];
    	}
    	else if(mOrientation == 1)
    	{
    		mView.mSensorX = event.values[0];
        	mView.mSensorY = event.values[1];
    	}
    	else if(mOrientation == 2)
    	{
    		mView.mSensorX = -event.values[1];
        	mView.mSensorY = event.values[0];
    	}
    	else if(mOrientation == 3)
    	{
    		mView.mSensorX = -event.values[0];
        	mView.mSensorY = -event.values[1];
    	}
    	else // unknown orientation 
        {
        	mView.mSensorX = event.values[0];
           	mView.mSensorY = event.values[1];
        }
    	
    	mView.mSensorZ = event.values[2];
    	
    	// normalize
    	mView.mSensorX /= 9.81f;
    	mView.mSensorY /= 9.81f;
    	mView.mSensorZ /= 9.81f;
    	
    	//Log.e("SENSOR", "y: " + mView.mSensorY);
    	
    }

	void sendNickNameTexture(String name, int index)
	{
		int number = msA.Engine.game.getIntData(80 + index);
		
		
		if (mView.mNickNameChangeFromTextBox)
			msA.Engine.game.sendWideStringData(5, name);
		
		mView.mNickNameChangeFromTextBox = false;
		
		// Create an empty, mutable bitmap
		Typeface mTypeFaceTexture =  Typeface.createFromAsset(getAssets(), "fonts/arialbd.ttf");

    	Bitmap bitmap = Bitmap.createBitmap(256, 256, Bitmap.Config.ARGB_4444);

    	// get a canvas to paint over the bitmap

    	Canvas canvas = new Canvas(bitmap);

    	bitmap.eraseColor(0);
    	

    	// Draw the text

    	Paint textPaint = new Paint();

    	textPaint.setTypeface(mTypeFaceTexture);
    	textPaint.setTextSize(48); //56

    	textPaint.setAntiAlias(true);

    	textPaint.setARGB(0xff, 0xff, 0xff, 0xff);
    	
    	textPaint.setFakeBoldText(true);

    	// draw the text centered
    	
    	Rect bounds = new Rect();    	
    	int text_width = 0;
    	textPaint.getTextBounds(name, 0, name.length(), bounds);
    	text_width =  bounds.width();    	
    	int xOff = (128 - text_width / 2);
    	
    	 
    	canvas.drawText(name, xOff, 48, textPaint);
    	
    	Paint textPaint2 = new Paint();

    	textPaint2.setTextSize(200);    //196	
    	
    	textPaint2.setTypeface(mTypeFaceTexture);
    	
    	textPaint2.setStrokeWidth(20.0f);

    	textPaint2.setAntiAlias(true);
    	
    	textPaint2.setFakeBoldText(true);

    	textPaint2.setARGB(0xff, 0xff, 0xff, 0xff);
    	
    	textPaint2.getTextBounds(Integer.toString(number), 0, Integer.toString(number).length(), bounds);
    	text_width =  bounds.width();    	
    	xOff = (128 - text_width / 2);
    	
    	canvas.drawText(Integer.toString(number), xOff, 230, textPaint2);


    	ByteArrayOutputStream bytes = new ByteArrayOutputStream();
    	bitmap.compress(Bitmap.CompressFormat.JPEG, 40, bytes);

    	msA.Engine.game.sendNickNameTexture(index, bytes.toByteArray(), bytes.size());
    	
    	
    	bitmap.recycle();

	}

	@Override
	protected void onDestroy() 
	{		
		super.onDestroy();
		if (mChartboostInited)
			Chartboost.onDestroy(this);

		if (mAdView != null)
			mAdView.destroy();

		if(billingClient!=null){
			billingClient.endConnection();
		}

       // android.os.Process.killProcess(android.os.Process.myPid());
	}
	
	 @Override    protected void onStart()
	 {  
		 super.onStart();
		  
		 if (mFirstStart)
		 {
			 Log.e("msA", "first start google plat sign in");
			 mView.mSignInProgress = true;

			 connectToGoogle();
		 }
		 
		if (mChartboostInited)
		{
			Chartboost.onStart(this);
			Chartboost.cacheRewardedVideo(CBLocation.LOCATION_GAME_SCREEN);
			Chartboost.cacheMoreApps(CBLocation.LOCATION_GAME_SCREEN);
			Chartboost.cacheInterstitial(CBLocation.LOCATION_GAME_SCREEN);
			Log.e("msA", "mChartboost Requests done");
		}
		mFirstStart = false;
	 }
	
	 
	@Override
	protected void onStop() 
	{		
		super.onStop();
		
		//mView.mGoogleApiClient.disconnect();

		if (mChartboostInited)
		{
			Chartboost.onStop(this);
		}
	}
	

	
	@Override
	public void onConnectionFailed(ConnectionResult arg0) {
		   if (arg0.hasResolution()) 
		   { 
		        try 
		        { 
		        	arg0.startResolutionForResult(this, REQUEST_CODE_RESOLVE_ERR);
		        } 
		        catch (SendIntentException e) 
		        {
		        	mView.mSignInProgress = true;
		        	mView.mGoogleApiClient.connect();
		        }
		    }
		   else
		   {
			   // Put code here to display the sign-in button
			   mView.mSignInProgress = false;
				
			   // show sign-in button, hide the sign-out button
			   if (mView.mSurfaceCreated)
				   msA.Engine.game.sendIntData(20, 0);
				
				if (mView.mSignInClicked)
    			{
	    			AlertDialog.Builder dlgAlert  = new AlertDialog.Builder(this);
	    			//dlgAlert.setMessage("Could not sign in G+. Error Code : " + arg0.getErrorCode());
	    			dlgAlert.setMessage("Could not sign in G+.");
	    			dlgAlert.setTitle("Digital Soccer");	    			
	    			dlgAlert.setPositiveButton("Ok",
	    				    new DialogInterface.OnClickListener() {
	    				        public void onClick(DialogInterface dialog, int which) {
	    				          //dismiss the dialog  
	    				        }
	    				    });
	    			dlgAlert.setCancelable(true);
	    			dlgAlert.create().show();
    			}
		   }
		    // Save the result and resolve the connection failure upon a user click.

		    
		
		    
	}
 
	@Override
	public void onConnected(Bundle arg0) {
		 
		// The player is signed in. Hide the sign-in button and allow the
	    // player to proceed.
		mView.mSignInProgress = false;
		
		// show sign-out button, hide the sign-in button
		if (mView.mSurfaceCreated)
		{
			msA.Engine.game.sendIntData(20, 1);
		}
		else 
			mView.mFirstSignMessage = true;
		
		if (mView.mGoogleApiClient != null && mView.mGoogleApiClient.isConnected())
		{ 
			//update high Scores			
			sendHighScores();

		}

			 
	}
	

	@Override
	public void onConnectionSuspended(int arg0) {
		// Attempt to reconnect
		mView.mSignInProgress = true;
		mView.mGoogleApiClient.connect();
		
	}

	public static final int RC_SIGN_IN = 9001;
	public void connectToGoogle()
	{
		GoogleSignInOptions signInOption =
				new GoogleSignInOptions.Builder(GoogleSignInOptions.DEFAULT_GAMES_SIGN_IN)
						// Add the APPFOLDER scope for Snapshot support.
						.requestScopes(Drive.SCOPE_APPFOLDER)
						.build();

		GoogleSignInClient signInClient = GoogleSignIn.getClient(this, signInOption);
		signInClient.silentSignIn().addOnCompleteListener(this,
				new OnCompleteListener<GoogleSignInAccount>() {
					@Override
					public void onComplete(@NonNull Task<GoogleSignInAccount> task) {
						mView.mSignInProgress = false;
						if (task.isSuccessful()) {

							if (mView.mSurfaceCreated)
								msA.Engine.game.sendIntData(20, 1);
						} else {
							// Player will need to sign-in explicitly using via UI


							if (mView.mSurfaceCreated)
								msA.Engine.game.sendIntData(20, 0);
						}
					}
				});
	}
	public void showSavedGamesUI() {

		/*int maxNumberOfSavedGamesToShow = 5;
		Intent savedGamesIntent = Games.Snapshots.getSelectSnapshotIntent(mView.mGoogleApiClient,
				"Saved Games", true, true, maxNumberOfSavedGamesToShow);
		startActivityForResult(savedGamesIntent, RC_SAVED_GAMES);*/

		/*SnapshotsClient snapshotsClient =
				PlayGames.getSnapshotsClient(this);
		int maxNumberOfSavedGamesToShow = 5;

		Task<Intent> intentTask = snapshotsClient.getSelectSnapshotIntent(
				"Saved Games", true, true, maxNumberOfSavedGamesToShow);

		intentTask.addOnSuccessListener(new OnSuccessListener<Intent>() {
			@Override
			public void onSuccess(Intent intent) {
				startActivityForResult(intent, RC_SAVED_GAMES);
			}
		});*/


	}
	  @Override    protected void onRestart()
	    {  
		  super.onRestart();
	    }
	  
	  private String mCurrentSaveName = "DigitalSoccerSaved";
	    @Override
	    protected void onActivityResult(int requestCode, int resultCode, Intent data) {
	       
	    	/* if (data != null) {
	    	        if (data.hasExtra(Snapshots.EXTRA_SNAPSHOT_METADATA)) {
	    	            // Load a snapshot.
	    	            SnapshotMetadata snapshotMetadata = (SnapshotMetadata)
	    	            		data.getParcelableExtra(Snapshots.EXTRA_SNAPSHOT_METADATA);
	    	           
	    	            mCurrentSaveName = snapshotMetadata.getUniqueName();

	    	            // Load the game data from the Snapshot
	    	            // ...
	    	            
	    	            loadFromSnapshot();
	    	            
	    	            
	    	        } else if (data.hasExtra(Snapshots.EXTRA_SNAPSHOT_NEW)) {
	    	            // Create a new snapshot named with a unique string
	    	            String unique = new BigInteger(281, new Random()).toString(13);
	    	           
	    	            mCurrentSaveName = "DigitalSoccerSaved-" + unique;

	    	            // Create the new snapshot
	    	            // ...
	    	            
	    	            saveSnapshot();
	    	          
		    	           
	    	        }
	    	    }*/

			if (requestCode == RC_SIGN_IN) {
				Task<GoogleSignInAccount> task = GoogleSignIn.getSignedInAccountFromIntent(data);
				try {
					// Başarılı oturum açma
					GoogleSignInAccount account = task.getResult(ApiException.class);
					Log.d("SignIn", "Giriş başarılı! Kullanıcı: " + account.getDisplayName());
					if (mView.mSurfaceCreated)
						msA.Engine.game.sendIntData(20, 1);

				} catch (ApiException e) {
					Log.e("SignIn", "Giriş başarısız. Hata kodu: " + e.getStatusCode());


					if (mView.mSignInClicked)
					{
						AlertDialog.Builder dlgAlert  = new AlertDialog.Builder(mView.mContext);
						//dlgAlert.setMessage("Could not sign in G+. Error Code : " + resultCode);
						dlgAlert.setMessage("Could not sign in G+.");
						dlgAlert.setTitle("Digital Soccer");
						dlgAlert.setPositiveButton("Ok",
								new DialogInterface.OnClickListener() {
									public void onClick(DialogInterface dialog, int which) {
										//dismiss the dialog
									}
								});
						dlgAlert.setCancelable(true);
						dlgAlert.create().show();
					}

					if (mView.mSurfaceCreated)
						msA.Engine.game.sendIntData(20, 0);
				}
			}
	        
 	    }



	    
		public void initValues()
		{
			
			mUsesAccelerometer = false;
			
	    	mInitialized = false;
	    	
	    	mChartboostInited = false;
	    	
	    	mExited = false;
	    	
	    	mSensorRegistered = false;    	
	    	
	    	mAddInited = false;
	    	
	    	mSendMarketReadySignal = false;
	    	
	    	mPaused = false;
		}

		@SuppressLint("NewApi")
		public void initWindow()
		{
			
			mOrientation = getWindowManager().getDefaultDisplay().getRotation();
	    	
	    	Log.e( "msA", "Orientation" + Integer.toString(mOrientation) );
	    	
	    	//setRequestedOrientation(ActivityInfo.SCREEN_ORIENTATION_LANDSCAPE); 
	    	setRequestedOrientation(ActivityInfo.SCREEN_ORIENTATION_SENSOR_LANDSCAPE);
	    	
	    	//Remove title bar 
	    	this.requestWindowFeature(Window.FEATURE_NO_TITLE); 
	    	
	    	//Remove notification bar 
	    	this.getWindow().setFlags(WindowManager.LayoutParams.FLAG_FULLSCREEN, WindowManager.LayoutParams.FLAG_FULLSCREEN); 
	    	
 
	    	if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.ICE_CREAM_SANDWICH)
	    	{
	    		mHasPermanentMenuKey = ViewConfiguration.get(this).hasPermanentMenuKey();
	    		mHasBackKey = KeyCharacterMap.deviceHasKey(KeyEvent.KEYCODE_BACK);
	    	}    
	    	else 
	    	{
	    		mHasPermanentMenuKey = true;
	    	}
	    	
	    	
	    	mHandler.post(decor_view_settings);
	    	 
	        mView = new view(this);
	        
	        setContentView(mView);
		}
		
	   
		public void initChartboost()
		{
			try
			{
				mChartboostInited = true;
				Chartboost.startWithAppId(this, "<CHARTBOOST_APP_ID>", "<CHARTBOOST_APP_SIGNATURE>");
				Chartboost.setDelegate(delegate);
				Chartboost.onCreate(this);
				Log.e("msA", "mChartboostInited");
				msA.Engine.game.sendIntData(31, 1);


			}
			catch (Exception e)
			{
				mChartboostInited = false;
			}


		}
	
		
		@SuppressWarnings("deprecation")
		public void initAccelerometer()
		{ 
			mSensorManager = (SensorManager) getSystemService(Context.SENSOR_SERVICE);
			mAccelerometer = mSensorManager.getDefaultSensor(Sensor.TYPE_ACCELEROMETER);
			mSensorManager.registerListener(this, mAccelerometer, SensorManager.SENSOR_DELAY_GAME);
			mSensorRegistered = true;	 
		}
		
		public void initGooglePlayLibs()
		{
	        // Create the Google Api Client with access to the Play Games services
	        mView.mGoogleApiClient = new GoogleApiClient.Builder(this)
	                .addConnectionCallbacks(this)
	                .addOnConnectionFailedListener(this)
	                .addApi(Games.API).addScope(Games.SCOPE_GAMES)
	                .addApi(Drive.API).addScope(Drive.SCOPE_APPFOLDER)	                	                
	                // add other APIs and scopes here as needed
	                .setViewForPopups(findViewById(android.R.id.content))
	                .build();
	        
	        
		}
		

		

		



	    void complain(String message) {
	        Log.e("msA", "**** Digital Soccer in app Error: " + message);
	        //alert("Error: " + message);
	    }

	    void alert(String message) {
	        AlertDialog.Builder bld = new AlertDialog.Builder(this);
	        bld.setMessage(message);
	        bld.setNeutralButton("OK", null);
	        Log.d("msA", "Showing alert dialog: " + message);
	        bld.create().show();
	    }

		public void initInAppPurchase()
		{


			billingClient = BillingClient.newBuilder(this)
				.setListener(purchasesUpdatedListener)
				.enablePendingPurchases()
				.build();

			billingClient.startConnection(new BillingClientStateListener() {
				@Override
				public void onBillingSetupFinished(BillingResult billingResult) {
					if (billingResult.getResponseCode() ==  BillingResponseCode.OK) {
						// The BillingClient is ready. You can query purchases here.

						List<String> skuList = new ArrayList<> ();
						skuList.add("digitalsoccer_250000_gold");
						skuList.add("digitalsoccer_500000_gold");
						skuList.add("digitalsoccer_1000000_gold");
						skuList.add("digitalsoccer_2500000_gold");
						skuList.add("digitalsoccer_5000000_gold");
						skuList.add("digitalsoccer_10000000_gold");
						SkuDetailsParams.Builder params = SkuDetailsParams.newBuilder();
						params.setSkusList(skuList).setType(SkuType.INAPP);
						billingClient.querySkuDetailsAsync(params.build(),
								new SkuDetailsResponseListener() {
									@Override
									public void onSkuDetailsResponse(BillingResult billingResult,
																	 List<SkuDetails> skuDetailsList) {
										// Process the result.
										if (billingResult.getResponseCode() == BillingClient.BillingResponseCode.OK )
										{
											skuDetailsArray = new ArrayList<SkuDetails>();
											for (int i = 0; i < skuDetailsList.size(); i++)
											{
												SkuDetails details = skuDetailsList.get(i);

												skuDetailsArray.add(details);

												if (details.getSku().equals("digitalsoccer_250000_gold"))
												{
													String price = details.getPriceCurrencyCode();
													double amount = (double)details.getPriceAmountMicros() / 1000000.0;
													mView.mItemPrices[0] = Double.toString(amount) + price;
												}
												else if (details.getSku().equals("digitalsoccer_500000_gold"))
												{
													String price = details.getPriceCurrencyCode();
													double amount = (double)details.getPriceAmountMicros() / 1000000.0;
													mView.mItemPrices[1] = Double.toString(amount) + price;
												}
												else if (details.getSku().equals("digitalsoccer_1000000_gold"))
												{
													String price = details.getPriceCurrencyCode();
													double amount = (double)details.getPriceAmountMicros() / 1000000.0;
													mView.mItemPrices[2] = Double.toString(amount) + price;
												}
												else if (details.getSku().equals("digitalsoccer_2500000_gold"))
												{
													String price = details.getPriceCurrencyCode();
													double amount = (double)details.getPriceAmountMicros() / 1000000.0;
													mView.mItemPrices[3] = Double.toString(amount) + price;
												}
												else if (details.getSku().equals("digitalsoccer_5000000_gold"))
												{
													String price = details.getPriceCurrencyCode();
													double amount = (double)details.getPriceAmountMicros() / 1000000.0;
													mView.mItemPrices[4] = Double.toString(amount) + price;
												}
												else if (details.getSku().equals("digitalsoccer_10000000_gold"))
												{
													String price = details.getPriceCurrencyCode();
													double amount = (double)details.getPriceAmountMicros() / 1000000.0;
													mView.mItemPrices[5] = Double.toString(amount) + price;
												}
											}

											mSendMarketReadySignal = true;

										}
									}
								});
					}
				}
				@Override
				public void onBillingServiceDisconnected() {
					// Try to restart the connection on the next request to
					// Google Play by calling the startConnection() method.
				}
			});


		}


	    
		public void initAdMob()
		{
	    	
	    	// check pro version
	    	if (msA.Engine.game.getIntData(45) == 0)
	    	{	
	           	
	    		// smart banner
	    		{
			    	mAdView  = new AdView(this);
			    	
					mAdView.setAdUnitId("ca-app-pub-2521663686789318/4343651588"); //yenisi
					mAdView.setAdSize(AdSize.SMART_BANNER);	
	         		mAdView.setVisibility(View.GONE);  	
					mLayout.addView(mAdView);     		
	    		}
	    		// Interstitial
	    		{
					AdRequest adRequest = new AdRequest.Builder().build();

					// Interstitial reklam yükle
					InterstitialAd.load(this, "ca-app-pub-2521663686789318/5820384784", adRequest, new InterstitialAdLoadCallback() {
						@Override
						public void onAdLoaded(InterstitialAd interstitialAd) {
							mInterstitialAd = interstitialAd;

							// add 1 ready
							msA.Engine.game.sendIntData(43, 1);

							Log.e("adds", "new banner ready");

							// Reklam yüklendiğinde gösterilebilir
							//if (mInterstitialAd != null) {
							//	mInterstitialAd.show(MainActivity.this);
							//}
						}

						@Override
						public void onAdFailedToLoad(LoadAdError adError) {
							// Reklam yüklenemezse hata mesajını ele al
							mInterstitialAd = null;
						}
					});


	    		}
	    		mLayout.invalidate();	
	    		{
	         		AdRequest.Builder adRequest = new AdRequest.Builder();
	         		mAdView.loadAd(adRequest.build());
	    		}
	    	}
	    	else
	    	{
	    		mAdView = null;
	    		mInterstitialAd = null;
	    	}

		}	
		
		
		public void initEditText()
		{
			 DisplayMetrics metrics = new DisplayMetrics();
			 getWindowManager().getDefaultDisplay().getMetrics(metrics);
		        
		     float mWidth = metrics.widthPixels;
			 float mHeight =  metrics.heightPixels;
				
			 mLayout =  new RelativeLayout(this);
			
			 mView.editTextNickName = new EditText(this);             
			 mView.editTextNickName.setSingleLine();
			 mView.editTextNickName.setText(msA.Engine.game.getWideStringData(5));
			 mView.editTextNickName.setTextColor(0xFF444444);
	         mView.editTextNickName.setFilters(new InputFilter[] {new InputFilter.LengthFilter(8) });
		        
	         TextWatcher twPlate = new TextWatcher() {
		    	    public void afterTextChanged(Editable s){ 
		    	    	mView.mNickNameChangeFromTextBox = true;
		    	    	mView.mSendNickName = true;    	    	
		    	    }
		    	    public void  beforeTextChanged(CharSequence s, int start, int count, int after){
		    	      // you can check for enter key here
		    	    }
		    	    public void  onTextChanged (CharSequence s, int start, int before,int count) {
		    	    } 
		    	};
		    	
		     mView.editTextNickName.addTextChangedListener(twPlate); 
		    	
		     RelativeLayout.LayoutParams lpeditTextPlate = new RelativeLayout.LayoutParams((int) (0.24f * mWidth), (int) (0.1 * mHeight));
		     lpeditTextPlate.leftMargin = (int) (0.6858f * mWidth);
		     lpeditTextPlate.topMargin = (int) (0.34f * mHeight);
		     mLayout.addView(mView.editTextNickName, lpeditTextPlate);
		     //addContentView(mLayout, new ViewGroup.LayoutParams(ViewGroup.LayoutParams.WRAP_CONTENT, ViewGroup.LayoutParams.WRAP_CONTENT));
		    	
		     mView.editTextNickName.setVisibility(View.GONE);
		     
		     //-------------------------------------------------
		     
		     mView.editTextTeamName = new EditText(this);             
			 mView.editTextTeamName.setSingleLine();
			 mView.editTextTeamName.setText(msA.Engine.game.getWideStringData(29)); // todo get
			 mView.editTextTeamName.setTextColor(0xFF444444);
	         mView.editTextTeamName.setFilters(new InputFilter[] {new InputFilter.LengthFilter(18) });
		        
	         TextWatcher twTeam = new TextWatcher() {
		    	    public void afterTextChanged(Editable s){ 
		    	    	msA.Engine.game.sendWideStringData(29, mView.editTextTeamName.getText().toString()); //todo send 	    	
		    	    }
		    	    public void  beforeTextChanged(CharSequence s, int start, int count, int after){
		    	      // you can check for enter key here
		    	    }
		    	    public void  onTextChanged (CharSequence s, int start, int before,int count) {
		    	    } 
		    	};
		    	
		     mView.editTextTeamName.addTextChangedListener(twTeam); 
		    	
		     RelativeLayout.LayoutParams lpeditTextTeam = new RelativeLayout.LayoutParams((int) (0.24f * mWidth), (int) (0.1 * mHeight));
		     lpeditTextTeam.leftMargin = (int) (0.6858f * mWidth);
		     lpeditTextTeam.topMargin = (int) (0.34f * mHeight);
		     mLayout.addView(mView.editTextTeamName, lpeditTextTeam);
		     addContentView(mLayout, new ViewGroup.LayoutParams(ViewGroup.LayoutParams.WRAP_CONTENT, ViewGroup.LayoutParams.WRAP_CONTENT));
		    	
		     mView.editTextTeamName.setVisibility(View.GONE);
		        
		}
		
		
	
	    
	    private ChartboostDelegate delegate = new ChartboostDelegate() {

			@Override
			public boolean shouldRequestInterstitial(String location) {
				//Log.i(TAG, "SHOULD REQUEST INTERSTITIAL '"+ (location != null ? location : "null"));		
				return true;
			}
		
			@Override
			public boolean shouldDisplayInterstitial(String location) {
				//Log.i(TAG, "SHOULD DISPLAY INTERSTITIAL '"+ (location != null ? location : "null"));
				return true;
			}
		
			@Override
			public void didCacheInterstitial(String location) {
				if (Chartboost.hasInterstitial(CBLocation.LOCATION_GAME_SCREEN))
				{
					msA.Engine.game.sendIntData(44, 1);
				}
			}
		
			@Override
			public void didFailToLoadInterstitial(String location, CBImpressionError error) {
				Log.e("Chartboost", "didFailToLoadInterstitial");
				msA.Engine.game.resumeEngine();
				msA.Engine.game.sendIntData(44, 0);
			}
		
			@Override
			public void didDismissInterstitial(String location) {
				
			}
		
			@Override
			public void didCloseInterstitial(String location) {
				// user reklami kapadi
				if (mView.mCloseAds)
					exitFromGame();
			}
		
			@Override
			public void didClickInterstitial(String location) {
				// user reklama tikladi
				//if (mView.mCloseAds)
					//exitFromGame();
			}
		
			@Override
			public void didDisplayInterstitial(String location) {
				
			}
		
			@Override
			public boolean shouldRequestMoreApps(String location) {
				//Log.i(TAG, "SHOULD REQUEST MORE APPS: " +  (location != null ? location : "null"));
				return true;
			}
		
			@Override
			public boolean shouldDisplayMoreApps(String location) {
				//Log.i(TAG, "SHOULD DISPLAY MORE APPS: " +  (location != null ? location : "null"));
				return true;
			}
		
			@Override
			public void didFailToLoadMoreApps(String location, CBImpressionError error) {
				//Log.i(TAG, "DID FAIL TO LOAD MOREAPPS " +  (location != null ? location : "null")+ " Error: "+ error.name());
				//Toast.makeText(getApplicationContext(), "MORE APPS REQUEST FAILED - " + error.name(), Toast.LENGTH_SHORT).show();
			}
		
			@Override
			public void didCacheMoreApps(String location) {
				Log.e("MORE MORE", "READY READY");
				mView.mMoreAppsReady = true;
				//Log.i(TAG, "DID CACHE MORE APPS: " +  (location != null ? location : "null"));
			}
		
			@Override
			public void didDismissMoreApps(String location) {
				//Log.i(TAG, "DID DISMISS MORE APPS " +  (location != null ? location : "null"));
			}
		
			@Override
			public void didCloseMoreApps(String location) {
				//Log.i(TAG, "DID CLOSE MORE APPS: "+  (location != null ? location : "null"));
			}
		
			@Override
			public void didClickMoreApps(String location) {
				//Log.i(TAG, "DID CLICK MORE APPS: "+  (location != null ? location : "null"));
			}
		
			@Override
			public void didDisplayMoreApps(String location) {
				//Log.i(TAG, "DID DISPLAY MORE APPS: " +  (location != null ? location : "null"));
			}
		
			@Override
			public void didFailToRecordClick(String uri, CBClickError error) {
				//Log.i(TAG, "DID FAILED TO RECORD CLICK " + (uri != null ? uri : "null") + ", error: " + error.name());
				//Toast.makeText(getApplicationContext(), "FAILED TO RECORD CLICK " + (uri != null ? uri : "null") + ", error: " + error.name(), Toast.LENGTH_SHORT).show();
			}
		
			@Override
			public boolean shouldDisplayRewardedVideo(String location) {
				//Log.i(TAG, String.format("SHOULD DISPLAY REWARDED VIDEO: '%s'",  (location != null ? location : "null")));
				return true;
			}
		
			@Override
			public void didCacheRewardedVideo(String location) 
			{
				Log.e("msA", "videolar haziiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiir");
				if (Chartboost.hasRewardedVideo(CBLocation.LOCATION_GAME_SCREEN))
				{
					msA.Engine.game.sendIntData(50, 1);
				}
				
			}
		
			@Override
			public void didFailToLoadRewardedVideo(String location,
					CBImpressionError error) {
				//Log.i(TAG, String.format("DID FAIL TO LOAD REWARDED VIDEO: '%s', Error:  %s",  (location != null ? location : "null"), error.name()));
				//Toast.makeText(getApplicationContext(), String.format("DID FAIL TO LOAD REWARDED VIDEO '%s' because %s", location, error.name()), Toast.LENGTH_SHORT).show();
			}
		
			@Override
			public void didDismissRewardedVideo(String location) {
				//Log.i(TAG, String.format("DID DISMISS REWARDED VIDEO '%s'",  (location != null ? location : "null")));
			}
		
			@Override
			public void didCloseRewardedVideo(String location) {
				//Log.i(TAG, String.format("DID CLOSE REWARDED VIDEO '%s'",  (location != null ? location : "null")));
			}
		
			@Override
			public void didClickRewardedVideo(String location) {
				//Log.i(TAG, String.format("DID CLICK REWARDED VIDEO '%s'",  (location != null ? location : "null")));
			}
		
			@Override
			public void didCompleteRewardedVideo(String location, int reward) {
				
				msA.Engine.game.sendIntData(41, reward);
			}
			
			@Override
			public void didDisplayRewardedVideo(String location) {
				//Log.i(TAG, String.format("DID DISPLAY REWARDED VIDEO '%s' FOR REWARD", location));
			}
			
			@Override
			public void willDisplayVideo(String location) {
				//Log.i(TAG, String.format("WILL DISPLAY VIDEO '%s", location));
			}
			
		};








}
