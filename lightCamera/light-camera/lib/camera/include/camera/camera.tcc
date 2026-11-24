#include <debug/debugPrint.h>

#define VIDEO_FRAME_COUNT 5
#define VIDEO_FPS_RATE 1 //10fps
#define FPS_2_MS(ms) 1000.0/ms


template <typename SaveBufferCallback>
bool Camera::recordTimelapse(SaveBufferCallback&& storeBuffer)
{
    unsigned long frameDuration = FPS_2_MS(VIDEO_FPS_RATE);

    uint16_t frameCounter = 0;
    while(frameCounter < VIDEO_FRAME_COUNT)
    {
        unsigned long now = millis();
        static unsigned long lastTime = now;
        unsigned long elapsed = now - lastTime;

        if(elapsed > frameDuration )
        {
            camera_fb_t* fb = obtainBuffer();
            if(!fb)
            {
                DEBUG_PRINTLN("[Camera]: Failed to obtain buffer");
                return false;
            }
            if(!storeBuffer(fb->len, fb->buf))
            {
                releaseBuffer(fb);
                return false;
            }
            releaseBuffer(fb);
            DEBUG_PRINTLN("[Camera]: Made photo " + String(frameCounter));
            ++frameCounter;
            lastTime = now;
        }
    }
    return true;
}
