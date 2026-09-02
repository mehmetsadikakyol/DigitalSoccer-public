package com.digitaldash.digitalsoccer;

import org.json.JSONException;
import org.json.JSONObject;

import okhttp3.OkHttpClient;
import okhttp3.Request;
import okhttp3.Response;
import okhttp3.WebSocket;
import okhttp3.WebSocketListener;
import okio.ByteString;

// Talks to the Cloudflare Worker matchmaking/relay at MATCH_URL, which pairs
// two waiting players and relays raw binary frames between them untouched.
// The native engine already knows how to build/consume those frames
// (msA.Engine.game.getNetwotkData/sendNetwotkData) - this class is just the
// transport that used to be Google Play Games' real-time multiplayer API.
public class MultiplayerNetworkClient {

	private static final String MATCH_URL = "wss://digitaldashgames.com/services/digitalsoccer/match";

	private final DigitalSoccerActivity mActivity;
	private final OkHttpClient mClient = new OkHttpClient();

	// volatile: written from OkHttp's callback thread (marshaled onto the UI thread via
	// runOnUiThread) but read from the GLSurfaceView's render thread (pollCpuFallback/
	// pollCpuTurn, sendShotConfirm) - without this a stale read on the render thread could
	// see the old value right after it changed on the UI thread.
	private volatile WebSocket mWebSocket;
	private volatile String mOpponentId;
	private volatile boolean mMatched;
	private volatile boolean mClosing;

	// CPU-opponent fallback: only ever touched from the render thread (pollCpuFallback/
	// pollCpuTurn, called every frame from view.java), matching how mSendRivalNickName's
	// consumption is deferred to that same thread - native engine state must only be
	// written from there.
	private long mCpuFallbackAtMillis;
	private int mCpuShotScheduledForIndex = -1;
	private long mCpuShotReadyAtMillis;

	public MultiplayerNetworkClient(DigitalSoccerActivity activity) {
		mActivity = activity;
	}

	public void connect() {
		mClosing = false;
		mMatched = false;
		mOpponentId = null;

		Request request = new Request.Builder().url(MATCH_URL).build();
		mWebSocket = mClient.newWebSocket(request, new WebSocketListener() {
			@Override
			public void onMessage(WebSocket webSocket, String text) {
				handleControlMessage(text);
			}

			@Override
			public void onMessage(WebSocket webSocket, ByteString bytes) {
				handleGameMessage(bytes);
			}

			@Override
			public void onClosed(WebSocket webSocket, int code, String reason) {
				handleDisconnected();
			}

			@Override
			public void onFailure(WebSocket webSocket, Throwable t, Response response) {
				handleDisconnected();
			}
		});

		mCpuShotScheduledForIndex = -1;
		mCpuShotReadyAtMillis = 0;
		// Must fire safely before the native side's own fixed 60s auto-match timeout
		// (footballCraftApp::step, mAutoMatchTimer), which starts counting from the button
		// tap - earlier than this class's connect() does. Cutting it close to 60s here risked
		// losing that race (especially on a cold app start) and surfacing "Can not start
		// match" instead of silently falling back to a CPU opponent.
		long delayMs = 45_000 + (long) (Math.random() * 10_000);
		mCpuFallbackAtMillis = System.currentTimeMillis() + delayMs;
	}

	// Called every frame from view.java's updateGameRequest() (render thread). If no real
	// opponent has been found by the scheduled deadline, falls back to a CPU opponent -
	// injecting directly into native engine state, so this must run on the same thread the
	// engine itself steps on.
	public void pollCpuFallback() {
		if (mCpuFallbackAtMillis == 0) return;
		if (mMatched) {
			mCpuFallbackAtMillis = 0;
			return;
		}
		if (System.currentTimeMillis() < mCpuFallbackAtMillis) return;

		mCpuFallbackAtMillis = 0;

		// Marks this socket's pending callbacks as stale before closing it, so the
		// resulting onClosed/onFailure is ignored instead of clobbering the matched state
		// this method is about to set up for the CPU match.
		mClosing = true;
		mMatched = true;
		if (mWebSocket != null) {
			mWebSocket.close(1000, "cpu-fallback");
			mWebSocket = null;
		}

		msA.Engine.game.injectCpuMatch();
		mActivity.mView.mSendRivalNickName = true;
	}

	// Called every frame from view.java's updateGameRequest() (render thread), same
	// reasoning as pollCpuFallback() - injectCpuShot() writes native engine state directly.
	public void pollCpuTurn() {
		if (msA.Engine.game.getIntData(63) == 0) return; // not a CPU match
		if (msA.Engine.game.getIntData(9) != 11) return; // not ShotWatchStatus
		if (msA.Engine.game.getIntData(65) != 0) return; // it's our turn, not the CPU's

		int shotIndex = msA.Engine.game.getIntData(78);
		if (shotIndex != mCpuShotScheduledForIndex) {
			mCpuShotScheduledForIndex = shotIndex;
			long delayMs = 2_000 + (long) (Math.random() * 3_000);
			mCpuShotReadyAtMillis = System.currentTimeMillis() + delayMs;
			return;
		}

		if (mCpuShotReadyAtMillis != 0 && System.currentTimeMillis() >= mCpuShotReadyAtMillis) {
			mCpuShotReadyAtMillis = 0;
			msA.Engine.game.injectCpuShot();
		}
	}

	public void sendShotConfirm() {
		if (msA.Engine.game.getIntData(63) != 0) return; // CPU match - nothing to send, no real peer
		if (mWebSocket == null || !mMatched) return;

		byte[] data = msA.Engine.game.getNetwotkData(3);
		if (data != null) {
			mWebSocket.send(ByteString.of(data));
		}
	}

	public void close() {
		mCpuFallbackAtMillis = 0;
		mCpuShotScheduledForIndex = -1;
		mCpuShotReadyAtMillis = 0;
		msA.Engine.game.sendIntData(63, 0);

		mClosing = true;
		if (mWebSocket != null) {
			mWebSocket.close(1000, "client-closed");
			mWebSocket = null;
		}
		mMatched = false;
		mOpponentId = null;
	}

	private void handleControlMessage(String text) {
		mActivity.runOnUiThread(new Runnable() {
			public void run() {
				try {
					JSONObject obj = new JSONObject(text);
					String type = obj.getString("type");
					if ("matched".equals(type)) {
						onMatched(obj.getString("playerId"), obj.getString("opponentId"));
					} else if ("opponent-left".equals(type)) {
						handleDisconnected();
					}
				} catch (JSONException e) {
					// ignore malformed control message
				}
			}
		});
	}

	private void onMatched(String myId, String opponentId) {
		mMatched = true;
		mOpponentId = opponentId;

		msA.Engine.game.sendStringData(61, myId);

		byte[] initData = msA.Engine.game.getNetwotkData(2);
		if (mWebSocket != null && initData != null) {
			mWebSocket.send(ByteString.of(initData));
		}
	}

	private static final int MSG_TYPE_INIT = 2;

	private void handleGameMessage(ByteString bytes) {
		mActivity.runOnUiThread(new Runnable() {
			public void run() {
				if (mOpponentId == null) return;

				if (bytes.size() >= 4 && readMessageType(bytes) == MSG_TYPE_INIT) {
					// The rival's cosmetic data (mRivalInitNetworkInfo) is only valid
					// starting now - trigger the existing (already-wired, just never
					// triggered) mechanism that renders their nickname/shirt number
					// into a texture: view.java's mSendRivalNickName flag.
					mActivity.mView.mSendRivalNickName = true;
				}

				msA.Engine.game.sendNetwotkData(bytes.toByteArray(), bytes.size(), mOpponentId);
			}
		});
	}

	private static int readMessageType(ByteString bytes) {
		return ((bytes.getByte(0) & 0xFF) << 24) | ((bytes.getByte(1) & 0xFF) << 16)
				| ((bytes.getByte(2) & 0xFF) << 8) | (bytes.getByte(3) & 0xFF);
	}

	private void handleDisconnected() {
		mActivity.runOnUiThread(new Runnable() {
			public void run() {
				// A drop while still waiting for an opponent is a real matchmaking
				// failure. A drop mid-match is left to the native engine's own
				// rival-silence timeout (footballCraftApp::prestep) to detect and
				// clean up, matching how it already worked when this transport
				// was Play Games' RTMP. An intentional close() shouldn't report
				// a failure either way.
				if (!mClosing && !mMatched) {
					msA.Engine.game.sendIntData(62, 1);
				}
				mMatched = false;
				mOpponentId = null;
				mWebSocket = null;
			}
		});
	}
}
