package com.digitaldash.digitalsoccer;

import java.io.BufferedOutputStream;
import java.io.BufferedReader;
import java.io.IOException;
import java.io.InputStream;
import java.io.InputStreamReader;
import java.io.OutputStream;
import java.net.HttpURLConnection;
import java.net.URL;
import java.text.SimpleDateFormat;
import java.util.Calendar;
import java.util.Random;
import java.util.Timer;
import java.util.TimerTask;

import org.json.JSONArray;
import org.json.JSONException;
import org.json.JSONObject;


import android.content.Context;
import android.content.SharedPreferences;
import android.util.Log;

public class ReplayNetUpdater {

	public Timer mBackProcessTimer;

	public int mYear, mMonth, mDay;

	private Context mContext;


	public ReplayNetUpdater(Context context)
	{
		mContext = context;
	}
	
    public class UpdateTaskReplayNet extends TimerTask {    	
    	
    	UpdateTaskReplayNet()
    	{    		
    		
    	}
    	 @Override
    	 public void run() 
    	 {    	
    		 getDate();
    		 
    		 
    		 boolean send = getTodaysBestScores();
    		 
    		 if (send)
    		 {
    			 sendPlayerBestGoal(1); 
    			 getTodaysBestScores();
    		 }
    		 
    		 send = getWorldBestScores();
    		 
    		 if (send)
    		 {
    			 sendPlayerBestGoal(0);
    			 getWorldBestScores();
    		 }
    		 
    		 
    		 msA.Engine.game.saveHighScores();
    		 
    		 cancel(); 			
    	 }
    }
    
	public void run()
	{
		mBackProcessTimer = new Timer();
		
		long delayBack = 90000000; // 1500 dk
		mBackProcessTimer.schedule(new UpdateTaskReplayNet(), 500, delayBack);
	}

	private StringBuilder inputStreamToString(InputStream is) {
		String rLine = "";
		StringBuilder answer = new StringBuilder();
		BufferedReader rd = new BufferedReader(new InputStreamReader(is));
		try {
			while ((rLine = rd.readLine()) != null) {
				answer.append(rLine);
			}
		} catch (IOException e) {
			e.printStackTrace();
		}
		return answer;
	}

	public void getDate() {

		
		OutputStream os = null;
		InputStream is = null;
		HttpURLConnection conn = null;
		try {
	
		URL url = new URL(
					"https://www.digitaldashgames.com/services/digitalsoccer/getdate.php");

			JSONObject jsonObject = new JSONObject();

			String message = jsonObject.toString();

			conn = (HttpURLConnection) url.openConnection();
			conn.setReadTimeout(10000 /* milliseconds */);
			conn.setConnectTimeout(15000 /* milliseconds */);
			conn.setRequestMethod("POST");
			conn.setDoInput(true);
			conn.setDoOutput(true);
			conn.setFixedLengthStreamingMode(message.getBytes().length);

			// make some HTTP header nicety
			conn.setRequestProperty("Content-Type",
					"application/json;charset=utf-8");
			conn.setRequestProperty("X-Requested-With", "XMLHttpRequest");

			// open
			conn.connect();

			// setup send
			os = new BufferedOutputStream(conn.getOutputStream());
			os.write(message.getBytes());
			// clean up
			os.flush();

			// do somehting with response
			is = conn.getInputStream();
			String result = inputStreamToString(is).toString();
			
			if (result.length() == 12)
			{
				result = result.substring(1, 11);
			}
			
			msA.Engine.game.sendStringData(17, result);  
			
	    	
	    	mDay = Integer.parseInt(result.substring(0, 2));
	    	mMonth = Integer.parseInt(result.substring(3, 5));
	    	mYear = Integer.parseInt(result.substring(6, 10));
			
		} catch (Exception e) {
			Log.e("msA", e.toString());
			
			Calendar c = Calendar.getInstance();
	    	SimpleDateFormat df = new SimpleDateFormat("dd-MM-yyyy");
	    	String formattedDate = df.format(c.getTime());
	    	
	    	msA.Engine.game.sendStringData(17, formattedDate);
	    	
	    	mDay = Integer.parseInt(formattedDate.substring(0, 2));
	    	mMonth = Integer.parseInt(formattedDate.substring(3, 5));
	    	mYear = Integer.parseInt(formattedDate.substring(6, 10));
		
		}  
		
	
	}
	
	
	public boolean getWorldBestScores() {

		boolean sendplayerdata = false;
		boolean playerdataalsoinlist = false;
		int playerBestGoal = msA.Engine.game.getIntData(11);
		String playerdeviceid = msA.Engine.game.getStringData(1);
		
		
		
		OutputStream os = null;
		InputStream is = null;
		HttpURLConnection conn = null;
		try {
	
		URL url = new URL(
					"https://www.digitaldashgames.com/services/digitalsoccer/getworldbestgoalsext.php");

			JSONObject jsonObject = new JSONObject();

			String message = jsonObject.toString();

			conn = (HttpURLConnection) url.openConnection();
			conn.setReadTimeout(10000 /* milliseconds */);
			conn.setConnectTimeout(15000 /* milliseconds */);
			conn.setRequestMethod("POST");
			conn.setDoInput(true);
			conn.setDoOutput(true);
			conn.setFixedLengthStreamingMode(message.getBytes().length);

			// make some HTTP header nicety
			conn.setRequestProperty("Content-Type",
					"application/json;charset=utf-8");
			conn.setRequestProperty("X-Requested-With", "XMLHttpRequest");

			// open
			conn.connect();

			// setup send
			os = new BufferedOutputStream(conn.getOutputStream());
			os.write(message.getBytes());
			// clean up
			os.flush();
 
			// do somehting with response
			is = conn.getInputStream();
			String result = inputStreamToString(is).toString();
			     
			JSONObject object = new JSONObject(result);

			JSONArray jArray = object.getJSONArray("posts");
  
			// looping through All Contacts
			for (int i = 0; i < jArray.length(); i++) {
				JSONObject c = jArray.getJSONObject(i);

				int id = Integer.parseInt(c.getString("ID"));
				int score = Integer.parseInt(c.getString("SCORE"));
				String nickname = c.getString("NICKNAME");
				String country = c.getString("COUNTRY");
				String deviceid = c.getString("DEVICEID");
				String replaydataBase64 = c.getString("REPLAYDATA");
				int year = Integer.parseInt(c.getString("YEAR"));
				int month = Integer.parseInt(c.getString("MONTH"));
				int day = Integer.parseInt(c.getString("DAY"));
				int replaydatasize = Integer.parseInt(c
						.getString("REPLAYDATASIZE"));

				byte[] replaydata = android.util.Base64.decode(
						replaydataBase64, android.util.Base64.NO_WRAP);

				msA.Engine.game.sendHighScore(i, id, score, nickname, country,
						deviceid, year, month, day, replaydata, replaydatasize);

				if (score == playerBestGoal) {
					if (deviceid.equals(playerdeviceid)) {
						playerdataalsoinlist = true;
					}
				}
				

				if (!playerdataalsoinlist && score < playerBestGoal
						&& playerBestGoal > 0) {
					sendplayerdata = true;
				}
			}

			if (!playerdataalsoinlist && jArray.length() < 50
					&& playerBestGoal > 0) {
				sendplayerdata = true;
			}

			if (jArray.length() == 0)
				return sendplayerdata;

			for (int i = jArray.length(); i < 50; i++)
				msA.Engine.game.sendHighScore(i, 0, 0, "Player", "US",
						"Empty", 2017, 1, 1, null, 0);
			
		} catch (Exception e) {
			Log.e("msA", e.toString());
			return false;
		} /*finally {
			// clean up
			try {
				if (os != null)
				os.close();
				if (is != null)
				is.close();
				if (os != null && is != null)
				conn.disconnect();
			} catch (Exception e) {
				Log.e("msA", e.toString());
			}			
		}*/
		
	 	
	
		return sendplayerdata;
	}
	
	public boolean getTodaysBestScores() {

		boolean sendplayerdata = false;
		boolean playerdataalsoinlist = false;
		int playerBestGoal = msA.Engine.game.getIntData(12);
		String playerdeviceid = msA.Engine.game.getStringData(1);
		
		OutputStream os = null;
		InputStream is = null;
		HttpURLConnection conn = null;
		try {
	
			URL url = new URL(
					"https://www.digitaldashgames.com/services/digitalsoccer/gettodaysbestgoalsext.php");

			JSONObject jsonObject = new JSONObject();

			jsonObject.put("YEAR", mYear);
			jsonObject.put("MONTH", mMonth);
			jsonObject.put("DAY", mDay);
			
			String message = jsonObject.toString();

			conn = (HttpURLConnection) url.openConnection();
			conn.setReadTimeout(10000 /* milliseconds */);
			conn.setConnectTimeout(15000 /* milliseconds */);
			conn.setRequestMethod("POST");
			conn.setDoInput(true);
			conn.setDoOutput(true);
			conn.setFixedLengthStreamingMode(message.getBytes().length);

			// make some HTTP header nicety
			conn.setRequestProperty("Content-Type",
					"application/json;charset=utf-8");
			conn.setRequestProperty("X-Requested-With", "XMLHttpRequest");

			// open
			conn.connect();

			// setup send
			os = new BufferedOutputStream(conn.getOutputStream());
			os.write(message.getBytes());
			// clean up
			os.flush();

			// do somehting with response
			is = conn.getInputStream();
			String result = inputStreamToString(is).toString();
			
			JSONObject object = new JSONObject(result);

			JSONArray jArray = object.getJSONArray("posts");

			// looping through All Contacts
			for (int i = 0; i < jArray.length(); i++) {
				JSONObject c = jArray.getJSONObject(i);

				int id = Integer.parseInt(c.getString("ID"));
				int score = Integer.parseInt(c.getString("SCORE"));
				String nickname = c.getString("NICKNAME");
				String country = c.getString("COUNTRY");
				String deviceid = c.getString("DEVICEID");
				String replaydataBase64 = c.getString("REPLAYDATA");
				int year = Integer.parseInt(c.getString("YEAR"));
				int month = Integer.parseInt(c.getString("MONTH"));
				int day = Integer.parseInt(c.getString("DAY"));
				int replaydatasize = Integer.parseInt(c
						.getString("REPLAYDATASIZE"));

				byte[] replaydata = android.util.Base64.decode(
						replaydataBase64, android.util.Base64.NO_WRAP);

				msA.Engine.game.sendHighScore(50 + i, id, score, nickname, country,
						deviceid, year, month, day, replaydata, replaydatasize);

				if (score == playerBestGoal) {
					if (deviceid.equals(playerdeviceid)) {
						playerdataalsoinlist = true;
					}
				}

				if (!playerdataalsoinlist && score < playerBestGoal
						&& playerBestGoal > 0) {
					sendplayerdata = true;
				}
			}

			if (!playerdataalsoinlist && jArray.length() < 5
					&& playerBestGoal > 0) {
				sendplayerdata = true;
			}
			
			if (jArray.length() == 0)
				return sendplayerdata;
			
			for (int i = jArray.length(); i < 5; i++)
				msA.Engine.game.sendHighScore(50 + i, 0, 0, "Player", "US",
						"Empty", 2017, 1, 1, null, 0);
			
		} catch (Exception e) {
			Log.e("msA", e.toString());
			return false;
		} /*finally {
			// clean up
			try {
				if (os != null)
				os.close();
				if (is != null)
				is.close();
				if (os != null && is != null)
				conn.disconnect();
			} catch (Exception e) {
				Log.e("msA", e.toString());
			}			
		}*/
		
	 	
	
		return sendplayerdata;
	}

	public void sendPlayerBestGoal(int index) {

		String nickname = msA.Engine.game.getWideStringData(13 + index * 2);
		String country = msA.Engine.game.getStringData(14 + index * 8);
		 
		int playerBestGoal = msA.Engine.game.getIntData(11 + index);

		/////// 1.4.8 patch ////////////////////////
		// dont send todays best goal unless it would make the player's own top 10 best goals list
		if (index == 1)
		{
			int playerTop10Score = msA.Engine.game.getIntData(57); // player's 10th (lowest) best goal score

			if (playerBestGoal < playerTop10Score)
				return;

			// dont re-upload a goal we already successfully sent today - getTodaysBestScores' "is my
			// score already in the server's list" check races the server's own write-then-read
			// consistency (a relaunch can query the list again before the previous upload is visible
			// in it), which was flooding the today's-best-goals list with duplicates of this player's
			// own goal. This is a durable local record of the last goal we actually sent, so a relaunch
			// never resends the same one regardless of what the server's list currently shows.
			SharedPreferences prefs = mContext.getSharedPreferences("ReplayNetUpdaterPrefs", Context.MODE_PRIVATE);
			int todayYear = msA.Engine.game.getIntData(23 + index * 3);
			int todayMonth = msA.Engine.game.getIntData(24 + index * 3);
			int todayDay = msA.Engine.game.getIntData(25 + index * 3);
			if (prefs.getInt("TodaysBestGoalSentScore", 0) == playerBestGoal &&
				prefs.getInt("TodaysBestGoalSentYear", 0) == todayYear &&
				prefs.getInt("TodaysBestGoalSentMonth", 0) == todayMonth &&
				prefs.getInt("TodaysBestGoalSentDay", 0) == todayDay)
				return;
		}

		//////////////////////////////////////////////////////////
		String playerdeviceid = msA.Engine.game.getStringData(1);
		
		int year = msA.Engine.game.getIntData(23 + index * 3);
		int month = msA.Engine.game.getIntData(24 + index * 3);
		int day = msA.Engine.game.getIntData(25 + index * 3);

		byte[] replaydata = msA.Engine.game.getBestGoalReplayData(index);
		
		String replaydataBase64 = android.util.Base64.encodeToString(
				replaydata, android.util.Base64.NO_WRAP);
	

		OutputStream os = null;
		InputStream is = null;
		HttpURLConnection conn = null;
		try {
	
			URL url = new URL(
					"https://www.digitaldashgames.com/services/digitalsoccer/addtoworldbestgoals.php");

			JSONObject jsonObject = new JSONObject();
			jsonObject.put("NICKNAME", nickname);
			jsonObject.put("SCORE", playerBestGoal);
			jsonObject.put("COUNTRY", country);
			jsonObject.put("DEVICEID", playerdeviceid);
			jsonObject.put("YEAR", year);
			jsonObject.put("MONTH", month);
			jsonObject.put("DAY", day);
			jsonObject.put("REPLAYDATA", replaydataBase64);
			jsonObject.put("REPLAYDATASIZE", replaydata.length);

			String message = jsonObject.toString();

			conn = (HttpURLConnection) url.openConnection();
			conn.setReadTimeout(10000 /* milliseconds */);
			conn.setConnectTimeout(15000 /* milliseconds */);
			conn.setRequestMethod("POST");
			conn.setDoInput(true);
			conn.setDoOutput(true);
			conn.setFixedLengthStreamingMode(message.getBytes().length);

			// make some HTTP header nicety
			conn.setRequestProperty("Content-Type",
					"application/json;charset=utf-8");
			conn.setRequestProperty("X-Requested-With", "XMLHttpRequest");

			// open
			conn.connect();

			// setup send
			os = new BufferedOutputStream(conn.getOutputStream());
			os.write(message.getBytes());
			// clean up
			os.flush();

			// do somehting with response
			is = conn.getInputStream();
			String result = inputStreamToString(is).toString();

			if (index == 1)
			{
				SharedPreferences prefs = mContext.getSharedPreferences("ReplayNetUpdaterPrefs", Context.MODE_PRIVATE);
				prefs.edit()
					.putInt("TodaysBestGoalSentScore", playerBestGoal)
					.putInt("TodaysBestGoalSentYear", year)
					.putInt("TodaysBestGoalSentMonth", month)
					.putInt("TodaysBestGoalSentDay", day)
					.apply();
			}

		} catch (Exception e) {
			Log.e("msA", e.toString());			
		} /*finally {
			// clean up
			try {
				if (os != null)
				os.close();
				if (is != null)
				is.close();
				if (os != null && is != null)
				conn.disconnect();
			} catch (Exception e) {
				Log.e("msA", e.toString());
			}
		}*/

	}

	

}
