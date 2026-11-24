#pragma once
#include <esp_camera.h>

#include <sd/sd.hpp>

class Camera
{
    private:
        bool takePicture();
        camera_fb_t* obtainBuffer();
        void releaseBuffer(camera_fb_t*);
    public:
        bool init();
        bool init(const camera_config_t&);

        template <typename SaveBufferCallback>
        bool recordTimelapse(SaveBufferCallback&& storeBuffer);
};

#include "camera/camera.tcc"