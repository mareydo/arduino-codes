#pragma once
#include <cstdint>
#include <esp_camera.h>

#include "dir_name/dir_name.hpp"

class SD
{
    private:
        DirName actualDirName;
        uint16_t actualFileName;
        bool dirNameLoadedFromEEPROM;

        bool isConnected;

        void loadDirNameEEPROM();
        void storeDirNameEEPROM();

        bool loadDirNameFS();

        void loadDirName();
        void storeDirName();

        bool connect();
        void disconnect();

        bool createDir();
        bool removeOldest();

    public:
        explicit SD();
        SD(const SD& ) = delete;
        SD& operator=(const SD&) = delete;

        bool createDirAndConnect();
        void closeDirAndDisconnect();

        bool storeBuffer(const uint16_t, const uint8_t*);


};