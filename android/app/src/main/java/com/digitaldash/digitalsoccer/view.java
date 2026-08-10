package com.digitaldash.digitalsoccer;


import java.io.File;
import java.io.FileNotFoundException;
import java.io.FileOutputStream;
import java.io.IOException;
import java.net.ConnectException;
import java.nio.ByteBuffer;
import java.nio.ByteOrder;
import java.text.SimpleDateFormat;
import java.util.Calendar;
import java.util.List;
import java.util.Timer;
import java.util.TimerTask;

import javax.microedition.khronos.egl.EGLConfig;
import javax.microedition.khronos.opengles.GL10;


import com.android.billingclient.api.ProductDetails;
import com.android.billingclient.api.BillingFlowParams;

import com.google.android.gms.ads.AdRequest;
import com.google.android.gms.ads.AdView;
import com.google.android.gms.ads.LoadAdError;
import com.google.android.gms.ads.interstitial.InterstitialAd;
import com.google.android.gms.ads.interstitial.InterstitialAdLoadCallback;
import com.google.android.gms.auth.api.signin.GoogleSignIn;
import com.google.android.gms.auth.api.signin.GoogleSignInAccount;
import com.google.android.gms.auth.api.signin.GoogleSignInClient;
import com.google.android.gms.auth.api.signin.GoogleSignInOptions;
import com.google.android.gms.common.api.GoogleApiClient;
import com.google.android.gms.drive.Drive;
import com.google.android.gms.games.Games;



import msA.Engine.game;


import android.content.ComponentName;
import android.content.Context;
import android.content.Intent;
import android.content.pm.ActivityInfo;
import android.content.pm.PackageInfo;
import android.content.pm.PackageManager;
import android.content.pm.PackageManager.NameNotFoundException;
import android.content.pm.ResolveInfo;
import android.graphics.Bitmap;
import android.graphics.Typeface;
import android.hardware.SensorManager;
import android.net.Uri;
import android.opengl.GLES20;
import android.opengl.GLSurfaceView;
import android.os.Build;
import android.os.Environment;
import android.util.DisplayMetrics;
import android.util.Log;
import android.view.MotionEvent;
import android.view.View;
import android.widget.EditText;
import android.annotation.SuppressLint;
import android.app.Activity;
import android.app.ActivityManager;
import android.provider.Settings.System;

import androidx.annotation.NonNull;
import androidx.core.content.FileProvider;

import com.chartboost.sdk.CBLocation;
import com.chartboost.sdk.Chartboost;
import com.chartboost.sdk.ChartboostDelegate;
import com.chartboost.sdk.Libraries.CBLogging.Level;
import com.chartboost.sdk.Model.CBError.CBClickError;
import com.chartboost.sdk.Model.CBError.CBImpressionError;
import com.google.android.gms.tasks.OnCompleteListener;
import com.google.android.gms.tasks.OnFailureListener;
import com.google.android.gms.tasks.OnSuccessListener;
import com.google.android.gms.tasks.Task;

public class view extends GLSurfaceView {
   
 
	public Context mContext;
	
	public DigitalSoccerActivity mActivity;
	
	public int mWidth;
	public int mHeight;
	
	public float mRatio;
	public float mDensity;
	public float mScaledDensity;
	public boolean mSurfaceCreateMessageTaken;
	
	public renderer mRenderer;
	public Bitmap mCoverImage;
	
	String mStoragePath;
	
	public float mSensorX;
	public float mSensorY;
	public float mSensorZ;
	
	public boolean mMoreAppsReady = false;
	
	public boolean mBackPressed;
	
	public boolean mSurfaceCreated = false;
	
	public boolean mFirstSignMessage = false;
	
	public EditText editTextNickName;
	
	public EditText editTextTeamName;



	
	boolean mSignInProgress = false;
	
	boolean mSignInClicked = false;
	
	public boolean mSendNickName;
	
	public boolean mSendRivalNickName;
	
	public boolean mNickNameChangeFromTextBox;
	
	public String mNickNameFromEngine;
	
	public boolean mSendInitAgain;
	
	public boolean mRoomClosed;
	
	public boolean mCloseAds;
		
	public int mMessageSendTryCount;
	
	public int mHandleRequestTimer;
	
	public int mLoginTimeOutTimer;

	public String [] mItemPrices = new String[6];
	
    public view(Context context) 
    {
        super(context);     
        
        mLoginTimeOutTimer = 0;
        
        mItemPrices[0] = "Tier 2";
        mItemPrices[1] = "Tier 4";
        mItemPrices[2] = "Tier 7";
        mItemPrices[3] = "Tier 16";
        mItemPrices[4] = "Tier 30";
        mItemPrices[5] = "Tier 51";
        
        mMessageSendTryCount = 20;
        
        mHandleRequestTimer = -1;
  
        mNickNameChangeFromTextBox = true;
             
        mNickNameFromEngine = ""; 
        
        mCloseAds = false;
        
        mRoomClosed = true;
        
        mSurfaceCreateMessageTaken = false;
        
        mSendInitAgain = false;
        
        mSensorX = 0.0f; 
    	mSensorY = 0.0f;
    	mSensorZ = 0.0f;
    	mSendNickName = false;
    	mSendRivalNickName = false;
    	mBackPressed = false;
        
        Log.e( "msA", "View Started" );
        
        mContext = context;
        
        mActivity = (DigitalSoccerActivity) context;
        
        PackageInfo info = null;
        try 
        {          
        	info = getContext().getPackageManager().getPackageInfo(mContext.getPackageName(), 0);        	
        } 
        catch( NameNotFoundException e )
        {
           Log.e( "CRITICAL ERROR", e.toString() );
           return;
        }
         
        


	
		String state = Environment.getExternalStorageState();
		if(Environment.MEDIA_MOUNTED.equals(state)) 
		{
		    File baseDirFile = context.getExternalFilesDir(null);
		    if(baseDirFile == null) 
		    {
		    	mStoragePath = context.getFilesDir().toString();
		    } 
		    else 
		    {
		    	mStoragePath = baseDirFile.toString();
		    }
		} 
		else 
		{
			mStoragePath = context.getFilesDir().toString();
		}
		 
		File dir = new File (mStoragePath);  
     	if (!dir.exists())
        {
     		dir.mkdirs();
        } 
      	
		String deviceID = "AND" + System.getString(mContext.getContentResolver(), System.ANDROID_ID);
		
		String countryCode = mContext.getResources().getConfiguration().locale.getCountry();
		
    	Calendar c = Calendar.getInstance();
    	SimpleDateFormat df = new SimpleDateFormat("HH-mm-ss");
    	String formattedTime = df.format(c.getTime());
    	
 
    	int totalMemory = getTotalMemory();
    	
    	if (totalMemory <= 512) {
        	msA.Engine.game.sendIntData(99, 1); // low device
        }
        
		msA.Engine.game.sendStringData(1, deviceID);
		msA.Engine.game.sendStringData(2, countryCode);
		msA.Engine.game.sendStringData(3, mStoragePath);
		msA.Engine.game.sendStringData(4, formattedTime);
		
        msA.Engine.game.createApp(info.applicationInfo.sourceDir);

        this.setKeepScreenOn(true); 
        
        DisplayMetrics metrics = new DisplayMetrics();
        ((Activity) context).getWindowManager().getDefaultDisplay().getMetrics(metrics);
        
    	mWidth = metrics.widthPixels;
		mHeight =  metrics.heightPixels;
		mDensity = metrics.density;
		mScaledDensity = metrics.scaledDensity;
		
		mRatio = (float) mWidth / mHeight;       
		
		setEGLContextClientVersion(2); 
		    
		eglConfigChooser mChooser = new eglConfigChooser();	    
	    setEGLConfigChooser(mChooser);
	  
		mRenderer = new renderer(); 
		mRenderer.init(this);
		setRenderer(mRenderer);
		
		Log.e( "msA", "View ended" );
    }
    
    @SuppressLint("NewApi")
	public int getTotalMemory()
	{
       	ActivityManager actManager = (ActivityManager) mContext.getSystemService(Context.ACTIVITY_SERVICE);
    	ActivityManager.MemoryInfo memInfo = new ActivityManager.MemoryInfo();
    	actManager.getMemoryInfo(memInfo);
    	
    	int avMemory = 512;
    	if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.JELLY_BEAN)
    	{
    		long totalMemory = memInfo.totalMem;
    	    avMemory = (int)(totalMemory / (1024*1024));
    	}
    	return avMemory;
	}
    
    public ByteBuffer generateScreenShotBuffer()
	{
        int screenshotSize = mWidth * mHeight;
        ByteBuffer bb = ByteBuffer.allocateDirect(screenshotSize * 4);
        bb.order(ByteOrder.nativeOrder());
        GLES20.glReadPixels(0, 0, mWidth, mHeight, GLES20.GL_RGBA, GLES20.GL_UNSIGNED_BYTE, bb);
      
        return bb;
	}
    
	public Bitmap generateScreenShot()
	{
        int screenshotSize = mWidth * mHeight;
        ByteBuffer bb = ByteBuffer.allocateDirect(screenshotSize * 4);
        bb.order(ByteOrder.nativeOrder());
        GLES20.glReadPixels(0, 0, mWidth, mHeight, GLES20.GL_RGBA, GLES20.GL_UNSIGNED_BYTE, bb);
        int pixelsBuffer[] = new int[screenshotSize];
        bb.asIntBuffer().get(pixelsBuffer);
        bb = null;

        for (int i = 0; i < screenshotSize; ++i) 
        {
            // The alpha and green channels' positions are preserved while the      red and blue are swapped
            pixelsBuffer[i] = ((pixelsBuffer[i] & 0xff00ff00)) |    ((pixelsBuffer[i] & 0x000000ff) << 16) | ((pixelsBuffer[i] & 0x00ff0000) >> 16);
        }

        Bitmap bitmap = Bitmap.createBitmap(mWidth, mHeight, Bitmap.Config.ARGB_8888);
        bitmap.setPixels(pixelsBuffer, screenshotSize-mWidth, -mWidth, 0, 0, mWidth, mHeight);

        return bitmap;
	}
   
    
    public boolean onTouchEvent(final MotionEvent event) 
    {
       
    	int index = event.getActionIndex();

 
        int eventaction = event.getAction();  
        int actioncode = eventaction & MotionEvent.ACTION_MASK;
        
    	for (int i = 0; i < event.getPointerCount(); i++)
    	{  		
    		
            if (index == i)
            {
	            if (actioncode == MotionEvent.ACTION_DOWN || actioncode == MotionEvent.ACTION_POINTER_DOWN)
	            {           
	            	// finger touches the screen            	 	
	            	game.updateInputManager(0, event.getPointerId(i), event.getX(i), event.getY(i), 0);	            	
	            }	
	            else if (actioncode == MotionEvent.ACTION_MOVE )
	            { 
	            	game.updateInputManager(1, event.getPointerId(i), event.getX(i), event.getY(i), 0);	            	
	            }
	            else if (actioncode == MotionEvent.ACTION_UP || actioncode == MotionEvent.ACTION_POINTER_UP || actioncode == MotionEvent.ACTION_CANCEL)
	            { 
	            	game.updateInputManager(2, event.getPointerId(i), event.getX(i), event.getY(i), 0);
	            }
            }
            else
            {
	            if (actioncode == MotionEvent.ACTION_MOVE )
	            { 
	            	game.updateInputManager(1, event.getPointerId(i), event.getX(i), event.getY(i), 0);	            	
	            }
            }
     	}
        return true;
    }
    

     static class renderer implements GLSurfaceView.Renderer {
    
    	public boolean mPaused;
    	public view mView;
    	
    	public long startTime;
    	public long endTime;
    	
    	
    	
    	public void init(view v)
    	{
    		mPaused = false;
    		
    		mView = v;
    		//Thread.currentThread().setPriority(Thread.MAX_PRIORITY);
    		
    		startTime = java.lang.System.currentTimeMillis();
    	}
    	

    	
      	private void shareScreenshot(Context context)
    	{
    		

    	    try {
    	        // image naming and path  to include sd card  appending name you choose for file
    	        String snapshotPath = mView.mStoragePath  + "/snapshot.png";
    	     
    	        File imageFile = new File(snapshotPath);

    	        FileOutputStream outputStream = new FileOutputStream(imageFile);
    	        mView.mCoverImage.compress(Bitmap.CompressFormat.PNG, 100, outputStream);
    	       
    	        outputStream.flush();
    	        outputStream.close();
    	        
    	        
    	        Uri uri = Uri.parse("file:///" + snapshotPath);

				if (Build.VERSION.SDK_INT > Build.VERSION_CODES.M)
				{
					uri = FileProvider.getUriForFile(context,"com.digitaldash.digitalsoccer.files", imageFile);

				}



/*
				if (intent.resolveActivity(getApplicationContext().getPackageManager()) != null) {

					startActivityForResult(intent, REQUEST_CODE_CAMERA);

				}*/

    	        String text = "#DigitalSoccer : https://play.google.com/store/apps/details?id=com.digitaldash.digitalsoccer ";
    	       
    	        Intent shareIntent = new Intent();
    	        shareIntent.setAction(Intent.ACTION_SEND);
    	        shareIntent.putExtra(Intent.EXTRA_TEXT, text);
    	        shareIntent.putExtra(Intent.EXTRA_STREAM, uri);
    	        shareIntent.setType("image/*");
    	        shareIntent.addFlags(Intent.FLAG_GRANT_READ_URI_PERMISSION);
    	        mView.mContext.startActivity(Intent.createChooser(shareIntent, "Share Your Goal Picture"));
    	     
    	          
    	       
    	    }
    	    catch (Throwable e) 
    	    {
    	        // Several error may come out with file handling or OOM
    	        e.printStackTrace();
    	    }
    	}
      	

	    
	    
    	public void updateGameRequest()
    	{
    		final DigitalSoccerActivity act = (DigitalSoccerActivity)mView.mContext;
    		
    		class UpdateUIText implements Runnable
            {
             
				public EditText mEditText;
				public String mStr;
            	public UpdateUIText(EditText editText, String str)
            	{
            		mEditText = editText;
            		mStr = str;
            	}
            	public void run() 
            	{            		
            		mEditText.setText(mStr);
            	}
            }
			
			class UpdateUI implements Runnable
            {
             
				public EditText mEditText;
				public int visibility;
            	public UpdateUI(EditText editText, int vis)
            	{
            		mEditText = editText;
            		visibility = vis;
            	}
            	public void run() 
            	{
            		
            		mEditText.setVisibility(visibility);
            	}
            }
			
			class UpdateGoogleIn implements Runnable
            {
				public int mOperationType;

				
            	public UpdateGoogleIn(int operation)
            	{
            		mOperationType = operation;
            	}
            	public void run() 
            	{
            		if (mOperationType == 1)
            		{

            				if (!mView.mSignInProgress)
            				{
            					
            					mView.mSignInClicked = true;
            					mView.mSignInProgress = true;




								final DigitalSoccerActivity act = (DigitalSoccerActivity)mView.mContext;
								//94:43:49:9D:B8:DE:F3:B4:84:04:80:9C:32:FA:14:C7:14:82:88:70 bu idi debug
								//DD:0E:A6:15:6D:1A:22:58:B6:BF:1A:05:CE:0F:6D:24:43:22:58:40 bu release idi

								GoogleSignInOptions gso = new GoogleSignInOptions.Builder(GoogleSignInOptions.DEFAULT_GAMES_SIGN_IN)
										.requestScopes(Drive.SCOPE_APPFOLDER).build();

								GoogleSignInClient googleSignInClient = GoogleSignIn.getClient(act, gso);

								// Kullanıcıyı giriş yapmaya yönlendir
								Intent signInIntent = googleSignInClient.getSignInIntent();
								act.startActivityForResult(signInIntent, act.RC_SIGN_IN);

							}

            		} 
            		else if(mOperationType == 2)
            		{

						GoogleSignInOptions gso = new GoogleSignInOptions.Builder(GoogleSignInOptions.DEFAULT_GAMES_SIGN_IN)
								.requestScopes(Drive.SCOPE_APPFOLDER).build();
						GoogleSignInClient googleSignInClient = GoogleSignIn.getClient(act, gso);

						googleSignInClient.signOut()
								.addOnCompleteListener(new OnCompleteListener<Void>() {
									@Override
									public void onComplete(@NonNull Task<Void> task) {
										mView.mSignInClicked = false;
										mView.mSignInProgress = false;

										// show sign-in button, hide the sign-out button
										msA.Engine.game.sendIntData(20, 0);
									}
								});

            		}
            		
            	}
            }
			
			
			
			class UpdateInterstitial implements Runnable
            {
             
				public InterstitialAd mInterstitialAd;
				public int reqType;
			
            	public UpdateInterstitial(InterstitialAd ad, int req)
            	{
            		mInterstitialAd = ad;
            		reqType = req;
            		
            	}
            	public void run() 
            	{
            		if (reqType != 3)
            		{
	            		try 
	    				{    					
	    					Thread.sleep(100);					
	    				} 
	    				catch (InterruptedException e) 
	    				{
	    					
	    				}
            		}
            		if (reqType == 1 && mInterstitialAd != null)
            		{
						final DigitalSoccerActivity act = (DigitalSoccerActivity)mView.mContext;
						mInterstitialAd.show(act);


						//reload
						AdRequest adRequest = new AdRequest.Builder().build();

						// Interstitial reklam yükle
						InterstitialAd.load(act, "ca-app-pub-2521663686789318/5820384784", adRequest, new InterstitialAdLoadCallback() {
							@Override
							public void onAdLoaded(InterstitialAd interstitialAd) {
								act.mInterstitialAd = interstitialAd;

								// add 1 ready
								msA.Engine.game.sendIntData(43, 1);

							}

							@Override
							public void onAdFailedToLoad(LoadAdError adError) {
								// Reklam yüklenemezse hata mesajını ele al
								act.mInterstitialAd = null;
							}
						});

            		}
            		else if (reqType == 2)
    				{					
    					mView.mCloseAds = false;
    					if (Chartboost.hasInterstitial(CBLocation.LOCATION_GAME_SCREEN))
    						Chartboost.showInterstitial(CBLocation.LOCATION_GAME_SCREEN);
    					
    					Chartboost.cacheInterstitial(CBLocation.LOCATION_GAME_SCREEN);				
    				}
            		else if (reqType == 4)
    				{					
    					
    					if (Chartboost.hasInterstitial(CBLocation.LOCATION_GAME_SCREEN))
    						Chartboost.showInterstitial(CBLocation.LOCATION_GAME_SCREEN);
				
    				}
            		if (reqType == 3)
            		{	
            			if (mInterstitialAd == null)
	            		{
		            		//TODOMSA
	            		}
	            		if (act.mChartboostInited)
    						Chartboost.cacheInterstitial(CBLocation.LOCATION_GAME_SCREEN);	
            		}
            	
            	}
            }
			
			class UpdateMoreApps implements Runnable
            {
             
			
            	public UpdateMoreApps()
            	{
            		
            		
            	}
            	public void run() 
            	{
            		try 
	    			{    					
	    				Thread.sleep(100);					
	    			} 
	    			catch (InterruptedException e) 
	    			{
	    				
	   
            		}
            	
    				if (Chartboost.hasMoreApps(CBLocation.LOCATION_GAME_SCREEN) && mView.mMoreAppsReady)
    				{
    					Chartboost.showMoreApps(CBLocation.LOCATION_GAME_SCREEN);
    				
    					Chartboost.cacheMoreApps(CBLocation.LOCATION_GAME_SCREEN);
    				}
    				else
    				{
    					mView.mContext.startActivity(new Intent(Intent.ACTION_VIEW, Uri.parse("https://play.google.com/store/apps/developer?id=Digital+Dash")));					
    				}
            	
            	}
            }
			

			

			
			class GooglePlayRunnable implements Runnable
            {
             
				public int reqType;
				private static final int RC_LEADERBOARD_UI = 9002;
				private static final int RC_ACHIEVEMENTS_UI = 9003;

			
            	public GooglePlayRunnable(int req)
            	{
    
            		reqType = req;
            		
            	}
            	public void run() 
            	{
            		try 
    				{    					
    					Thread.sleep(100);					
    				} 
    				catch (InterruptedException e) 
    				{
    					
    				}
            		
            		
            		
        			try
        			{
						if (reqType == 1)
        				{

	        					//update high Scores first
	        					act.sendHighScores();
	        					
	        					int REQUEST_LEADERBOARD = 1;
								Games.getLeaderboardsClient(act, GoogleSignIn.getLastSignedInAccount(act))
										.getAllLeaderboardsIntent()
										.addOnSuccessListener(new OnSuccessListener<Intent>() {
											@Override
											public void onSuccess(Intent intent) {
												// Tüm leaderboards ekranını başlat
												act.startActivityForResult(intent, RC_LEADERBOARD_UI);
											}
										})
										.addOnFailureListener(new OnFailureListener() {
											@Override
											public void onFailure(@NonNull Exception e) {
												Log.e("LEADBOARD", "Error showing all leaderboards", e);
											}
										});

        				}
        				else if (reqType == 2)
        				{

	        					//update Achievements first
	        					act.updateAchivements();
	        					
	        					int REQUEST_ACHIEVEMENTS = 2;

								Games.getAchievementsClient(act, GoogleSignIn.getLastSignedInAccount(act))
										.getAchievementsIntent()
										.addOnSuccessListener(intent -> act.startActivityForResult(intent, RC_ACHIEVEMENTS_UI))
										.addOnFailureListener(e -> Log.e("ACHV", "Error showing achievements", e));

        				}
        			}
        			catch(Exception e)
        			{

        			} 
            		
            	}
            }
			
				
			
			class WatchVideoRunnable implements Runnable
            {
             
				public int reqType;
			
            	public WatchVideoRunnable(int req)
            	{
    
            		reqType = req;
            		
            	}
            	public void run() 
            	{
            		
            		
            		try 
    				{    					
    					Thread.sleep(100);					
    				} 
    				catch (InterruptedException e) 
    				{
    					
    				}
            		if (reqType == 1)
        			{
        				if (Chartboost.hasRewardedVideo(CBLocation.LOCATION_GAME_SCREEN)) 
        				{
        				    Chartboost.showRewardedVideo(CBLocation.LOCATION_GAME_SCREEN);
        				    Chartboost.cacheRewardedVideo(CBLocation.LOCATION_GAME_SCREEN);
        				}
        				else 
        				{
        				    // We don't have a cached video right now, but try to get one for next time
        				    Chartboost.cacheRewardedVideo(CBLocation.LOCATION_GAME_SCREEN);
        				}

        			}	
            	}
            }
			
			


			
			class InAppRunnable implements Runnable
            {
             
				public int reqType;
			
            	public InAppRunnable(int req)
            	{
    
            		reqType = req;
            		
            	}
            	public void run() 
            	{

            		
            		try 
    				{    					
    					Thread.sleep(100);					
    				} 
    				catch (InterruptedException e) 
    				{
    					
    				}

            			String searchString = "digitalsoccer_250000_gold";
						if (reqType == 1)
							searchString = "digitalsoccer_250000_gold";
						else if (reqType == 2)
							searchString = "digitalsoccer_500000_gold";
						else if (reqType == 3)
							searchString = "digitalsoccer_1000000_gold";
						else if (reqType == 4)
							searchString = "digitalsoccer_2500000_gold";
						else if (reqType == 5)
							searchString = "digitalsoccer_5000000_gold";
						else if (reqType == 6)
							searchString = "digitalsoccer_10000000_gold";

						if ( act.productDetailsArray != null && act.productDetailsArray.size() > 0)
						{
							ProductDetails toPurchaseProduct = act.productDetailsArray.get(0);
							for (int i = 0; i < act.productDetailsArray.size(); i++) {
								ProductDetails details = act.productDetailsArray.get(i);
								if (details.getProductId().equals(searchString)) {
									toPurchaseProduct = details;
								}
							}

							String offerToken = toPurchaseProduct.getOneTimePurchaseOfferDetails().getOfferToken();

							BillingFlowParams.ProductDetailsParams productDetailsParams =
									BillingFlowParams.ProductDetailsParams.newBuilder()
											.setProductDetails(toPurchaseProduct)
											.setOfferToken(offerToken)
											.build();

							BillingFlowParams billingFlowParams = BillingFlowParams.newBuilder()
										.setProductDetailsParamsList(java.util.Collections.singletonList(productDetailsParams))
										.build();
							int responseCode = act.billingClient.launchBillingFlow(act, billingFlowParams).getResponseCode();

							// Handle the result.
						}

            	}
            }
			
			class LikeRunnable implements Runnable
            {
             
				public int reqType;
			
            	public LikeRunnable(int req)
            	{
    
            		reqType = req;
            		
            	}
            	public void run() 
            	{
            		
            		
            		try 
    				{    					
    					Thread.sleep(100);					
    				} 
    				catch (InterruptedException e) 
    				{
    					
    				}
            		if (reqType == 1)
    					mView.mContext.startActivity(new Intent(Intent.ACTION_VIEW, Uri.parse("https://www.facebook.com/digitaldashgames")));
    				else if (reqType == 2)
    					mView.mContext.startActivity(new Intent(Intent.ACTION_VIEW, Uri.parse("https://mobile.twitter.com/digitaldashgame")));
    				else if (reqType == 3)
    					mView.mContext.startActivity(new Intent(Intent.ACTION_VIEW, Uri.parse("https://www.youtube.com/channel/UCb1uYys1buateRJGsSck7Bw")));
    				else if (reqType == 4)
    					mView.mContext.startActivity(new Intent(Intent.ACTION_VIEW, Uri.parse("https://play.google.com/store/apps/details?id=com.digitaldash.digitalsoccer")));
					else if (reqType == 5)
						mView.mContext.startActivity(new Intent(Intent.ACTION_VIEW, Uri.parse("https://play.google.com/store/apps/details?id=com.sofascore.results&referrer=utm_source%3DDigital%2520Soccer")));

				}
            }
			
			class SaveLoadRunnable implements Runnable
            {
             
				public int reqType;
			
            	public SaveLoadRunnable(int req)
            	{
    
            		reqType = req;
            		
            	}
            	public void run() 
            	{
            		
            		try 
    				{    					
    					Thread.sleep(100);					
    				} 
    				catch (InterruptedException e) 
    				{
    					
    				}
            		act.showSavedGamesUI();

            		
            	}
            }
			
			class UpdateExitRequest implements Runnable
            {
             	public UpdateExitRequest()
            	{
        		
            	}
            	public void run() 
            	{	
            		act.exitFromGame();
            	}
            }
			
			
			 if (act.mSendMarketReadySignal == true)
			 {
				 act.mSendMarketReadySignal = false;
	            //send market ready signal
				 
				 for (int i = 0; i < 6; i++)
					 msA.Engine.game.sendStringData(33 + i, mView.mItemPrices[i]);
				 
				 
				 msA.Engine.game.sendIntData(32, 1); 
			 }
			int nickNameVisReq = msA.Engine.game.getIntData(18);
			int teamNameVisReq = msA.Engine.game.getIntData(30);
			int nickNameChkReq = msA.Engine.game.getIntData(8);
			
			int googleplayVisReq = msA.Engine.game.getIntData(6);						
			int interstitialvis = msA.Engine.game.getIntData(47); 
			int singoperation = msA.Engine.game.getIntData(21);			
			int reqAutoMatch = msA.Engine.game.getIntData(60);
			int reqDisconnect = msA.Engine.game.getIntData(66);
			int reqInvite = msA.Engine.game.getIntData(67);
			int reqHandleInvites = msA.Engine.game.getIntData(71);
			int inappreq = msA.Engine.game.getIntData(42);
			int pagelike = msA.Engine.game.getIntData(39);
			int watchvideo = msA.Engine.game.getIntData(40);
			int moreapps = msA.Engine.game.getIntData(53);
			int exitReq = msA.Engine.game.getIntData(7);
			int reqsaveload = msA.Engine.game.getIntData(55);
			
			if (reqsaveload != 0)
			{
				msA.Engine.game.sendIntData(55, 0);	
				
          		mView.mCoverImage = mView.generateScreenShot();
          		int width = mView.mCoverImage.getWidth();
        	    int height = mView.mCoverImage.getHeight();

        	    float bitmapRatio = (float) height / (float) 240;
        	    int newwidth = (int)((float)width / bitmapRatio);

        	    mView.mCoverImage = Bitmap.createScaledBitmap(mView.mCoverImage, newwidth, 240, true);
          		
				act.runOnUiThread(new SaveLoadRunnable(reqsaveload));
				
			}
			if (exitReq != 0)
			{
				msA.Engine.game.sendIntData(7, 0);	
				
				// show ads
				if (exitReq == 3)
				{
					mView.mCloseAds = true;
					act.runOnUiThread(new UpdateInterstitial(act.mInterstitialAd, 4));
				
					
				}
				else
				{
					// exit
					act.runOnUiThread(new UpdateExitRequest());
				}
			}



			if (reqDisconnect != 0)
			{
				msA.Engine.game.sendIntData(66, 0);
				//act.runOnUiThread(new MultiplayerRunnable(4));
			}

			
			
			
			
			if (singoperation != 0)
			{
				msA.Engine.game.sendIntData(21, 0);	
				act.runOnUiThread(new UpdateGoogleIn(singoperation));	
			}
			
			if (reqHandleInvites != 0)
			{
				mView.mHandleRequestTimer = 5;
				msA.Engine.game.sendIntData(71, 0);	
				
			}
			
			if (mView.mHandleRequestTimer > 0)
			{
				mView.mHandleRequestTimer --;
				if (mView.mHandleRequestTimer == 0)
				{
					mView.mHandleRequestTimer = -1;
					try
					{								
						act.runOnUiThread(new UpdateGoogleIn(1));

					}
					catch(Exception e)
					{

					} 
				}
			}
			
			if (reqInvite != 0)
			{
				msA.Engine.game.sendIntData(67, 0);	
				try
				{								

					act.runOnUiThread(new UpdateGoogleIn(1));

				}
				catch(Exception e)
				{

				} 
			}
			if (reqAutoMatch != 0)
			{
				msA.Engine.game.sendIntData(60, 0);	
				try
				{								

					act.runOnUiThread(new UpdateGoogleIn(1));

				}
				catch(Exception e)
				{

				} 
				
			}
			
			
			if (interstitialvis != 0)
			{
				msA.Engine.game.sendIntData(47, 0);					
				
				act.runOnUiThread(new UpdateInterstitial(act.mInterstitialAd, interstitialvis));
			}
			
			if (pagelike != 0)
			{
				msA.Engine.game.sendIntData(39, 0);	
				act.runOnUiThread(new LikeRunnable(pagelike));	
			} 
			
			if (moreapps != 0)
			{
				msA.Engine.game.sendIntData(53, 0);
				act.runOnUiThread(new UpdateMoreApps());	
			}
			
			


			if (inappreq != 0)
			{
				msA.Engine.game.sendIntData(42, 0);
			
				act.runOnUiThread(new InAppRunnable(inappreq));

			}
			
			
			if (watchvideo != 0)
			{
				msA.Engine.game.sendIntData(40, 0);		
				act.runOnUiThread(new WatchVideoRunnable(watchvideo));				
			}
			
			
			if (nickNameChkReq != 0)
			{
				msA.Engine.game.sendIntData(8, 0);	
				mView.mNickNameFromEngine = msA.Engine.game.getWideStringData(5);
				
				mView.mNickNameChangeFromTextBox = false;
			        
				mView.mSendNickName = true;
			}
			
			if (nickNameVisReq != 0)
			{
				msA.Engine.game.sendIntData(18, 0);	
				if (nickNameVisReq == 1)
					act.runOnUiThread(new UpdateUI(mView.editTextNickName, View.VISIBLE));					
				else
					act.runOnUiThread(new UpdateUI(mView.editTextNickName, View.GONE));				
			}
			if (teamNameVisReq != 0)
			{
				msA.Engine.game.sendIntData(30, 0);	
				if (teamNameVisReq == 1)
					act.runOnUiThread(new UpdateUI(mView.editTextTeamName, View.VISIBLE));					
				else
					act.runOnUiThread(new UpdateUI(mView.editTextTeamName, View.GONE));				
			}
			
			if (googleplayVisReq != 0)
			{
				msA.Engine.game.sendIntData(6, 0);	
				
				act.runOnUiThread(new GooglePlayRunnable(googleplayVisReq));	
			}  
			
			if (mView.mSendNickName)
			{
				mView.mSendNickName = false;
				
				
				if (mView.mNickNameChangeFromTextBox)				
					act.sendNickNameTexture(mView.editTextNickName.getText().toString(), 0);
				else
					act.sendNickNameTexture(mView.mNickNameFromEngine, 0);
			}
			
			if (mView.mSendRivalNickName)
			{
				mView.mSendRivalNickName = false;
				mView.mNickNameChangeFromTextBox = false;
				
				String rivalNick = msA.Engine.game.getWideStringData(82);
							
				act.sendNickNameTexture(rivalNick, 1);
				
			}
			  
    	} 
    	
    	public void updatePostGameRequest()
    	{
    		final DigitalSoccerActivity act = (DigitalSoccerActivity)mView.mContext;
    		
    		class UpdateBanner implements Runnable
            {
             
				public AdView mAdView;
				public int visibility;
            	public UpdateBanner(AdView ad, int vis)
            	{
            		mAdView = ad;
            		visibility = vis;
            	}
            	public void run() 
            	{
            		
            		mAdView.setVisibility(visibility);
            	}
            }
    		

    		class ShareSSRunnable implements Runnable
            {
             
			
            	public ShareSSRunnable()
            	{
    
            	}
            	public void run() 
            	{
            		try 
    				{    					
    					Thread.sleep(100);					
    				} 
    				catch (InterruptedException e) 
    				{
    					
    				}
            		
            		shareScreenshot(act);
            		
            	}
            }
    		
    		
    		int shotconfirmdataready = msA.Engine.game.getIntData(64);
    		int bannervis = msA.Engine.game.getIntData(46);
    		int checkAchivement = msA.Engine.game.getIntData(16); 
    		int sharescore = msA.Engine.game.getIntData(19);
			
			if (sharescore != 0)
			{
				msA.Engine.game.sendIntData(19, 0);
				
				mView.mCoverImage = mView.generateScreenShot();
				
				act.runOnUiThread(new ShareSSRunnable());
				
				
			}
			
    		if (checkAchivement != 0)
			{ 
				msA.Engine.game.sendIntData(16, 0);	
			
				act.updateAchivements();
			}
    		
    		if (bannervis != 0)
			{
				msA.Engine.game.sendIntData(46, 0);	
				if (act.mAdView != null && msA.Engine.game.getIntData(45) == 0)
				{
					if (bannervis == 1)
						act.runOnUiThread(new UpdateBanner(act.mAdView, View.VISIBLE));					
					else
						act.runOnUiThread(new UpdateBanner(act.mAdView, View.GONE));
				}
			}
			
			if (shotconfirmdataready != 0)
			{
				msA.Engine.game.sendIntData(64, 0);
				
				if (!mView.mRoomClosed)
				{

				}
			}
    		
    	}
    	
		@Override
		public void onDrawFrame(GL10 gl) 
		{
			
			final DigitalSoccerActivity act = (DigitalSoccerActivity)mView.mContext;
			
			if (mPaused) 
				return;
			
			if (mView.mSignInProgress && mView.mLoginTimeOutTimer < 100) 
			{
				mView.mLoginTimeOutTimer ++;
				return;
			}
			
			if (act.mPaused) 
				return;
			
			if (act.mExited)
				return;
			
			if (mView.mSurfaceCreateMessageTaken)
			{
				mView.mSurfaceCreateMessageTaken = false;
				createSurface();
			}
			
			// if menustatus or waitingnetworkstatus or loadinstatus
			int currentStatus = msA.Engine.game.getIntData(9);
			if ( currentStatus == 6 || currentStatus == 10 || currentStatus == 9)
			{
		    	if (act.mSensorRegistered && act.mUsesAccelerometer)
		    	{
		    		act.mSensorManager.unregisterListener(act);
		    		act.mSensorRegistered = false;
		    	}
		    	
		    	updateGameRequest();
			}
			else
			{
				if (!act.mSensorRegistered && act.mUsesAccelerometer)
		    	{
		    		act.mSensorManager.registerListener(act, act.mAccelerometer, SensorManager.SENSOR_DELAY_GAME);
		    		act.mSensorRegistered = true;
		    	}
			}
		
			
			if (act.mUsesAccelerometer)
			game.updateInputManager(3, 0, mView.mSensorX , mView.mSensorY, mView.mSensorZ );
			
			if(mView.mBackPressed)
			{
				msA.Engine.game.backPressed();
				mView.mBackPressed = false;
			}
			
			if (act.mPaused) 
				return;
				
			msA.Engine.game.step();
			
		
			updatePostGameRequest();
			
			
			endTime = java.lang.System.currentTimeMillis();
		    long dt = endTime - startTime;
		    
		    if (dt < 33)
		    {
				try 
				{
					Thread.yield();
					Thread.sleep(33 - dt);					
				} 
				catch (InterruptedException e) 
				{
					// TODO Auto-generated catch block
					//e.printStackTrace();
				}
		    }
		    
		    startTime = java.lang.System.currentTimeMillis();
			
			
			
		}
		@Override
		public void onSurfaceChanged(GL10 gl, int width, int height) 
		{
			
			
			mView.mWidth = width;
		    mView.mHeight =  height;
		    
			if (mView.mSurfaceCreateMessageTaken)
			{
				Log.e("MSA", "Surface changed : " + Integer.toString(width) + ", " + Integer.toString(height));
				mView.mSurfaceCreateMessageTaken = false;
				createSurface();
			}			
			
			
		}
		
		public void createSurface()
		{
			msA.Engine.game.init(mView.mWidth, mView.mHeight, 1);
						
			msA.Engine.game.surfaceCreated();
			
			mView.mSurfaceCreated = true;
			
			if (mView.mFirstSignMessage)
				msA.Engine.game.sendIntData(20, 1);
			 
			String str = msA.Engine.game.getWideStringData(5);
			  
			class UpdateUI implements Runnable
            {
             
				public EditText mEditText;
				public String mStr;
            	public UpdateUI(EditText editText, String str)
            	{
            		mEditText = editText;
            		mStr = str;
            	}
            	public void run() 
            	{            		
            		mEditText.setText(mStr);
            	}
            }
			
			final DigitalSoccerActivity act = (DigitalSoccerActivity)mView.mContext;
			act.runOnUiThread(new UpdateUI(mView.editTextNickName, str));
			
			act.sendNickNameTexture(mView.editTextNickName.getText().toString(), 0);


		}
		
		@Override
		public void onSurfaceCreated(GL10 gl, EGLConfig arg1)
		{
			mView.mSurfaceCreateMessageTaken = true;
	        DisplayMetrics metrics = new DisplayMetrics();
	        ((Activity) mView.mContext).getWindowManager().getDefaultDisplay().getMetrics(metrics);
	        
	        mView.mWidth = metrics.widthPixels;
	        mView.mHeight =  metrics.heightPixels;
		
		}
		
	
    }

}
