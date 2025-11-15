#include <iostream>
#include <thread>
#include <sstream>
#include <iomanip>
#include <filesystem>
#include <string>
#include <chrono>
#include <sys/stat.h>
#include <windows.h>  // Add this include

#include "Memory/MemoryManager.h" 
#include "Utils/console.h"
#include "Renderer/renderer.h"
#include "Hacks/misc.h"
#include "Caches/playercache.h"
#include "Caches/playerobjectscache.h"
#include "Caches/TPHandler.h"
#include "globals.h"

using namespace std;

bool IsGameRunning(const wchar_t* windowTitle)
{
    HWND hwnd = FindWindowW(NULL, windowTitle);
    return hwnd != NULL;
}

string GetExecutableDir()
{
    char path[MAX_PATH];
    GetModuleFileNameA(NULL, path, MAX_PATH);
    filesystem::path exePath(path);
    return exePath.parent_path().string();
}

int main()
{
    // Set console title
    SetConsoleTitleA("Gunflict.cc - Roblox Utility");
    
    // Initialize critical sections and handles first
    InitializeCriticalSection(&Globals::Roblox::PlayerCacheMutex);
    InitializeCriticalSection(&Globals::Roblox::PlayerObjectsCacheMutex);
    
    // Get executable path and create config directory
    try {
        Globals::executablePath = GetExecutableDir();
        log("Executable path: " + Globals::executablePath, 5);
        
        struct stat buffer;
        Globals::configsPath = Globals::executablePath + "\\configs";
        if (stat(Globals::configsPath.c_str(), &buffer) != 0) {
            if (!filesystem::create_directory(Globals::configsPath)) {
                log("Failed to create configs directory", 2);
            } else {
                log("Created configs directory", 5);
            }
        }
    } catch (const exception& e) {
        log("Error initializing paths: " + string(e.what()), 2);
    }

    // Initialize memory manager first
    log("Initializing memory manager...", 5);
    try {
        // Check if Roblox is running first
        if (IsGameRunning(L"Roblox")) {
            log("Roblox detected - Starting mapping process", 5);
            
            bool attached = Memory->attachToProcess("RobloxPlayerBeta.exe");
            if (attached) {
                log("Successfully attached to Roblox process", 1);
                log(string("Roblox PID -> " + to_string(Memory->getProcessId())), 1);
                log(string("Roblox Base Address -> " + toHexString(Memory->getBaseAddress(), true, true)), 1);
            } else {
                log("Failed to attach to Roblox process", 2);
            }
        } else {
            log("Roblox not found! (Starting UI only mode)", 2);
        }
    } catch (const exception& e) {
        log("Error initializing memory: " + string(e.what()), 2);
    }
    
    // Start UI thread after all critical initialization is done
    log("Starting UI thread...", 5);
    try {
        thread uiThread(ShowImgui);
        uiThread.detach();
        this_thread::sleep_for(chrono::milliseconds(500)); // Give UI thread time to initialize
    } catch (const exception& e) {
        log("Failed to start UI thread: " + string(e.what()), 2);
        return 1;
    }

    if (Memory->getProcessId("RobloxPlayerBeta.exe") != 0) {
        log(string("Roblox PID -> " + to_string(Memory->getProcessId())), 1);
        log(string("Roblox Base Address -> " + toHexString(Memory->getBaseAddress(), true, true)), 1);
    }

    // Configuration directory already handled at startup

    // Mapping process - get pointers with better error handling
    log("Starting memory mapping...", 5);

    try {
        // Check if we're attached to Roblox
        if (Memory->getProcessId() == 0) {
            log("Not attached to Roblox process, skipping memory mapping", 2);
            return 1;
        }

        uintptr_t baseAddress = Memory->getBaseAddress();
        if (baseAddress == 0) {
            log("Failed to get base address", 2);
            return 1;
        }
        
        log(string("Base Address: " + toHexString(baseAddress, true, true)), 5);

        // Read FakeDataModel pointer
        uintptr_t fakeDataModelAddr = baseAddress + offsets::FakeDataModelPointer;
        log(string("FakeDataModel Address: " + toHexString(fakeDataModelAddr, true, true)), 5);

        uintptr_t fakeDataModel = 0;
        try {
            fakeDataModel = Memory->read<uintptr_t>(fakeDataModelAddr);
            if (fakeDataModel == 0) {
                log("FakeDataModel is null", 2);
                return 1;
            }
        } catch (const exception& e) {
            log("Failed to read FakeDataModel pointer: " + string(e.what()), 2);
            return 1;
        }
        
        if (fakeDataModel != 0) {
            log(string("FakeDataModel -> " + toHexString(fakeDataModel, true, true)), 1);
        } else {
            log("FakeDataModel is null", 2);
            return 1;
        }

        // Read DataModel from FakeDataModel
        uintptr_t dataModelAddr = fakeDataModel + offsets::FakeDataModelToDataModel;
        uintptr_t dataModelPtr = Memory->read<uintptr_t>(dataModelAddr);
        if (dataModelPtr == 0) {

        }
        else {
            RobloxInstance dataModel(dataModelPtr);
            Globals::Roblox::DataModel = dataModel;
            log(string("DataModel -> " + toHexString(dataModelPtr, true, true)), 1);

            // Try to find children
            log("Finding workspace...", 5);
            Globals::Roblox::Workspace = Globals::Roblox::DataModel.FindFirstChildWhichIsA("Workspace");
            if (Globals::Roblox::Workspace.address) {
                log(string("Workspace -> " + toHexString(Globals::Roblox::Workspace.address, true, true)), 1);
            }
            else {
                log("Workspace not found - trying alternative method", 2);
                // Try getting workspace directly from DataModel children
            }

            log("Finding players...", 5);
            Globals::Roblox::Players = Globals::Roblox::DataModel.FindFirstChildWhichIsA("Players");
            if (Globals::Roblox::Players.address) {
                log(string("Players -> " + toHexString(Globals::Roblox::Players.address, true, true)), 1);

                // Try to get LocalPlayer
                uintptr_t localPlayerAddr = Globals::Roblox::Players.address + offsets::LocalPlayer;
                uintptr_t localPlayerPtr = Memory->read<uintptr_t>(localPlayerAddr);
                if (localPlayerPtr != 0) {
                    Globals::Roblox::LocalPlayer = RobloxInstance(localPlayerPtr);
                    log(string("Local Player -> " + Globals::Roblox::LocalPlayer.Name()), 1);
                }
                else {
                    log("LocalPlayer not found", 2);
                }
            }
            else {
                log("Players not found - trying alternative method", 2);
            }

            // Try to get Camera from Workspace if available
            if (Globals::Roblox::Workspace.address) {
                log("Finding camera...", 5);
                Globals::Roblox::Camera = Globals::Roblox::Workspace.FindFirstChildWhichIsA("Camera");
                if (Globals::Roblox::Camera.address) {
                    log(string("Camera -> " + toHexString(Globals::Roblox::Camera.address, true, true)), 1);
                }
                else {
                    log("Camera not found", 2);
                }
            }

            // Try to get PlaceId
            uintptr_t placeIdAddr = dataModelPtr + offsets::PlaceId;
            int placeId = Memory->read<int>(placeIdAddr);
            if (placeId != 0) {
                Globals::Roblox::lastPlaceID = placeId;
                log(string("Place ID -> " + to_string(placeId)), 1);
            }
            else {
                log("Place ID not found", 2);
            }
        }

        // Try to get VisualEngine
        uintptr_t visualEngineAddr = baseAddress + offsets::VisualEnginePointer;
        uintptr_t visualEngine = Memory->read<uintptr_t>(visualEngineAddr);
        if (visualEngine != 0) {
            Globals::Roblox::VisualEngine = visualEngine;
            log(string("VisualEngine -> " + toHexString(visualEngine, true, true)), 1);
        }
        else {
            log("VisualEngine not found", 2);
        }

        log("Memory mapping completed", 1);

    }
    catch (const exception& e) {
        log(string("Mapping failed: ") + e.what(), 2);
    }

    // Start background threads anyway (they might work with partial data)
    vector<thread> threads;

    log("Starting offsets auto-updater thread...", 5);
    threads.emplace_back([]() {
        log("Offsets thread started", 1);
        offsets::autoupdate();
    });
    this_thread::sleep_for(chrono::milliseconds(50));

    log("Starting player cache thread...", 5);
    threads.emplace_back([]() {
        log("PlayerCache thread started", 1);
        CachePlayers();
    });
    this_thread::sleep_for(chrono::milliseconds(50));

    log("Starting player objects cache thread...", 5);
    threads.emplace_back([]() {
        log("PlayerObjects thread started", 1);
        CachePlayerObjects();
    });

    // Detach all threads
    for (auto& t : threads) {
        t.detach();
    }

    // Keep main alive and allow exit with END
    while (true) {
        if (GetAsyncKeyState(VK_END) & 1) break;
        this_thread::sleep_for(chrono::milliseconds(100));
    }

    return 0;
}