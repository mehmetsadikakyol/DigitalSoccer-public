//
//  CloudflareMatchClient.h
//  Digital Soccer
//
//  Transport for online multiplayer matchmaking, replacing GameKit's
//  GKMatch (which only pairs Apple IDs) with the same Cloudflare Workers
//  relay the Android build uses, so iOS and Android players can be matched
//  together. Wraps NSURLSessionWebSocketTask talking to a Durable Object
//  that pairs two waiting connections and relays raw binary frames between
//  them - it never parses the game's wire protocol, so all message
//  construction/interpretation stays in the shared C++ engine exactly as
//  it already worked when this was GKMatch.
//

#import <Foundation/Foundation.h>

@interface CloudflareMatchClient : NSObject

// Set on the WebSocket's background delivery thread when the rival's init packet
// arrives; consumed on the main/GL thread (GameViewController's postUpdate) because
// generating the rival's shirt-number texture involves UIKit drawing and a native GL
// texture upload, both of which require the thread that owns the GLKView's context.
@property (atomic, assign) BOOL pendingRivalInfo;

- (void)connect;

- (void)sendShotConfirm;

- (void)close;

// Called every frame from GameViewController's postUpdate. If this match fell back to a
// CPU opponent and it's now the CPU's turn to shoot, schedules (once per shot) a short
// "thinking" delay after which a fake shot is injected into the native engine.
- (void)pollCpuTurn;

@end
