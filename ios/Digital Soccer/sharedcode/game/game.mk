


include $(CLEAR_VARS)
LOCAL_MODULE    := DigitalSoccer
LOCAL_CFLAGS    := -Werror
LOCAL_C_INCLUDES := $(LOCAL_PATH)/../libfreetype/include
LOCAL_SRC_FILES := footballCraftApp.cpp interface.cpp gui.cpp soccerField.cpp ball.cpp shotInputs.cpp goalKeeper.cpp sign.cpp aim.cpp player.cpp replay.cpp shotCalculator.cpp defender.cpp timer.cpp gameModeManager.cpp scoreBoard.cpp replayManager.cpp targetModel.cpp profile.cpp playerData.cpp playerGraphics.cpp stage.cpp maps.cpp matchScreen.cpp multiPlayer.cpp localization.cpp
LOCAL_SRC_FILES += menu/baseMenu.cpp menu/mainMenu.cpp menu/profileMenu.cpp menu/bestGoalsMenu.cpp menu/playMenu.cpp menu/storeMenu.cpp
LOCAL_LDLIBS    := -llog -lGLESv2 
LOCAL_SHARED_LIBRARIES := libfreetype libzip msAPhysics msAGui msAGraphics msAUtil msAEngine msASound
include $(BUILD_SHARED_LIBRARY)         