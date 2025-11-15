#pragma once
#include "globals.h"

namespace Options
{
	namespace Misc
	{
		inline bool Bypass;
		inline float Walkspeed = 16.f;
		inline float JumpPower = 50.f;
		inline float FOV = 70.f;
		inline bool ThirdPerson = false;
		inline float ThirdPersonDistance = 8.0f;
		inline bool CustomCursor = false;
		inline bool CursorSpinning = false;
		inline float CursorSize = 10.0f;
		inline float CursorSpeed = 3.0f;
		inline float CursorColor[3] = {0.2f, 0.6f, 1.0f};
		inline int TPKey = 'F'; // default: F key
		inline int TPSelectedIndex = 0;

		// Keybind-based speed (micro-teleport forward)
		inline bool SpeedEnabled = false;
		inline int SpeedKey = VK_SHIFT; // hold Shift by default
		inline float SpeedValue = 50.0f; // studs per second

		// Screen particles
		inline bool Particles = false;
		inline float ParticleDensity = 80.0f; // particles per second

		// Hitsounds
		inline bool HitSounds = false;
		inline int HitSoundIndex = 0; // 0 = RCData_1, 1 = RCData_2
		inline int HitSoundMode = 0; // 0 = My hits only, 1 = Everyone
		inline int HitWindowMs = 350; // time window after shot to attribute damage

		inline bool Fly = false;
		inline float FlySpeed = 2.0f;
		inline int FlyType = 0; // 0=TP burst, 1=Velocity
		inline int FlyToggleKey = 'G'; // edge-toggle fly

		inline bool Skeleton;
		inline bool Name;
		inline bool Distance;
		inline bool Health;
		inline bool ESP3D;
		inline bool HeadCircle;
		inline bool FootCircle = false;
		inline bool CornerESP;

		inline float Color[3];
		inline float BoxColor[3];
		inline float CornerColor[3];
		inline float BoxFillColor[4] = {1.0f, 1.0f, 1.0f, 0.2f};
		inline float SkeletonColor[3];
		inline float DistanceColor[3];
		inline float TracerColor[3];
		inline float TracerThickness = 1.0f;
		inline bool RemoveBorders = false;
		inline float ESP3DColor[3];
		inline float HeadCircleColor[3];
		inline float HeadCircleMaxScale = 2.5f;
		inline float FootCircleSize = 12.0f;
		inline float FootCircleColor[3];
	}
	namespace ESP
	{
		inline bool TeamCheck;
		inline bool TransparencyCheck;
		inline bool Box;
		inline bool BoxFill = false;
		inline bool Tracers;
		inline int TracersStart;
		inline int TracerStyle = 0; // 0=Line, 1=Curve
		inline float TracerCurvature = 0.25f; // 0..1
		inline bool Skeleton;
		inline bool Name;
		inline bool Distance;
		inline bool Health;
		inline bool ESP3D;
		inline bool HeadCircle;
		inline bool FootCircle = false;
		inline bool CornerESP;

		inline float Color[3];
		inline float BoxColor[3];
		inline float CornerColor[3];
		inline float BoxFillColor[4] = {1.0f, 1.0f, 1.0f, 0.2f};
		inline float SkeletonColor[3];
		inline float DistanceColor[3];
		inline float TracerColor[3];
		inline float TracerThickness = 1.0f;
		inline bool RemoveBorders = false;
		inline float ESP3DColor[3];
		inline float HeadCircleColor[3];
		inline float HeadCircleMaxScale = 2.5f;
		inline float FootCircleSize = 12.0f;
		inline float FootCircleColor[3];

        inline bool ChinaHat = false;
        inline float ChinaHatHeight = 1.2f;
        inline float ChinaHatRadius = 1.6f;
        inline float ChinaHatHeadOffset = 0.6f;
        inline float ChinaHatColor[3] = {1.0f, 1.0f, 1.0f};
    }
    
    namespace World
    {
        inline bool EnableEffects = false;
        inline float Exposure = 1.0f;
        inline float Saturation = 1.0f;
        inline float Brightness = 1.0f;
        inline float Contrast = 1.0f;
        inline float BloomIntensity = 1.0f;
        inline float TimeOfDay = 14.0f; // 24-hour format
        inline bool FreezeTime = false;
    }
	namespace Menu
	{
		inline int MenuColorIndex = 1; // 0=Red, 1=Blue(default), 2=Green, 3=Yellow, 4=Pink, 5=Purple
	}
	namespace Aimbot
	{
		inline int AimbotKey = VK_RBUTTON;
		inline int AimingType;

		inline int ToggleType;

		inline bool Aimbot;
		inline bool TeamCheck;
		inline bool DownedCheck;
		inline bool DeathCheck = true;
		inline bool StickyAim;
		inline bool TransparencyCheck;
		inline float FOV;
		inline float Smoothness;
		inline bool ShowFOV;
		inline float Range = 100.f;

		// Screen-space prediction offsets (pixels)
		inline float PredictionX = 0.f;
		inline float PredictionY = 0.f;

		inline float FOVColor[3];
		inline float FOVFillColor[4];
		
		inline int TargetBone = 0;
		
		inline RobloxPlayer CurrentTarget;
		inline bool Toggled;

		inline bool SilentAim = false;
		inline float SilentFOV = 100.f;
		inline float HitChance = 100.f;
		inline bool ShowSilentFOV = false;

		// Prediction settings
		inline bool EnablePrediction = false;
		inline float PredictionStrength = 0.7f; // 0..1 blend toward predicted
		inline float ProjectileSpeed = 0.0f;    // studs/sec, 0 = hitscan
		inline float Gravity = 0.0f;            // studs/sec^2 (positive magnitude)
		inline int ReactionTimeMs = 50;         // ms
		inline float ErrorMarginPx = 0.0f;      // screen-space jitter
	}
}