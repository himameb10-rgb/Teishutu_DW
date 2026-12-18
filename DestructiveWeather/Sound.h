#pragma once

enum Sounds
{
	InGameBGM,
	TitleBGM,
	Result_WinBGM,
	Result_LoseBGM,
	RainSoundBGM,
	SettingClicked_Sound,
	Clicked_Sound,
	Evaporation_Sound,
	Rain_Sound,
	Thunder_Sound,
	Wind_Sound,
	Sound_Max
};

typedef struct
{
	int handle;
	int vol;
}Sound;

extern int masterVol;

extern Sound sounds[Sound_Max];

void Sounds_Init();

void Play_BGM(Sounds Sounds, float vol);

void Play_Sound(Sounds Sounds, float vol);

void Stop_Sound(Sounds Sounds);

void Stop_AllSound();

void Set_Vol(Sounds Sounds, float vol);