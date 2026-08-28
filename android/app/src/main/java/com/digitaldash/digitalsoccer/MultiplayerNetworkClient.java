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

	private WebSocket mWebSocket;
	private String mOpponentId;
	private boolean mMatched;
	private boolean mClosing;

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
	}

	public void sendShotConfirm() {
		if (mWebSocket == null || !mMatched) return;

		byte[] data = msA.Engine.game.getNetwotkData(3);
		if (data != null) {
			mWebSocket.send(ByteString.of(data));
		}
	}

	public void close() {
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
