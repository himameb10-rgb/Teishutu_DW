#include "Sound.h"
#include "DxLib.h"
#include "Publics.h"

int masterVol;

Sound sounds[Sound_Max];

void Sounds_Init()
{
	masterVol = 100;

	sounds[Thunder_Sound].handle = LoadSoundMem(ASSETS"ThunderSound.mp3");
	sounds[RainSoundBGM].handle = LoadSoundMem(ASSETS"RainSound.mp3");
	sounds[Wind_Sound].handle = LoadSoundMem(ASSETS"WindSound.mp3");
	sounds[Evaporation_Sound].handle = LoadSoundMem(ASSETS"EvaporationSound.mp3");
	sounds[Clicked_Sound].handle = LoadSoundMem(ASSETS"ClickSound.mp3");
	sounds[SettingClicked_Sound].handle = LoadSoundMem(ASSETS"SettingClickSound.mp3");
	sounds[Rain_Sound].handle = LoadSoundMem(ASSETS"RainSound.mp3");
	sounds[TitleBGM].handle = LoadSoundMem(ASSETS"TitleBGM.mp3");
	sounds[Result_WinBGM].handle = LoadSoundMem(ASSETS"Result_WinBGM.mp3");
	sounds[Result_LoseBGM].handle = LoadSoundMem(ASSETS"Result_LoseBGM.mp3");
	sounds[InGameBGM].handle = LoadSoundMem(ASSETS"InGameBGM.mp3");
}

void Play_BGM(Sounds Sounds, float vol)
{
	Set_Vol(Sounds, vol);

	PlaySoundMem(sounds[Sounds].handle , DX_PLAYTYPE_LOOP);
}

void Play_Sound(Sounds Sounds, float vol)
{
	Set_Vol(Sounds, vol);

	PlaySoundMem(sounds[Sounds].handle, DX_PLAYTYPE_BACK);
}

void Stop_Sound(Sounds Sounds)
{
	StopSoundMem(sounds[Sounds].handle);
}

void Stop_AllSound()
{
	for (int i = 0; i < Sounds::Sound_Max; i++)
	{
		if (i != Sounds::Clicked_Sound && i != Sounds::SettingClicked_Sound) StopSoundMem(sounds[i].handle);
	}
}

void Change_MasterVol(float Percent)
{
	masterVol = 100 * Percent;

	float MasterVol = (float)masterVol / 100.0f;

	for (int i = 0; i < Sounds::Sound_Max; i++)
	{
		int Vol = sounds[i].vol * MasterVol;

		ChangeVolumeSoundMem(Vol, sounds[i].handle);
	}
}

void Set_Vol(Sounds Sounds, float vol)
{
	sounds[Sounds].vol = 255 * (vol / 100.0f);
	float MasterVol = (float)masterVol / 100.0f;

	int Vol = sounds[Sounds].vol * MasterVol;

	ChangeVolumeSoundMem(Vol, sounds[Sounds].handle);
}