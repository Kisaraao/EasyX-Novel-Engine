#pragma once
#include <iostream>
#include <SDL_mixer.h>
#include <vector>
#include <memory>

class Chunk
{
public:
	Chunk(const std::string& path) {
		chunk = Mix_LoadWAV(path.c_str());
	}

	~Chunk() {
		if (chunk) {
			Mix_FreeChunk(chunk);
		}
	}

	Mix_Chunk* getChunk() const { return chunk; } // 提供获取 Chunk 指针的方法

private:
	Mix_Chunk* chunk = nullptr;
};

class AudioManager
{
public:
	AudioManager() {
		// 初始化SDL_mixer
		if (Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048) < 0) {
			std::cerr << "SDL_mixer init failed: " << Mix_GetError() << "\n";
		}
	}
	~AudioManager() {
		clearList();
		Mix_CloseAudio();
	}

	void addChunk(const std::string& path) {
		chunk_list.push_back(std::make_unique<Chunk>(path));
	}

	void playAllLoadedChunk() {
		for (const auto& audio_chunk : chunk_list) {
			Mix_Chunk* chunk = audio_chunk->getChunk();
			if (chunk) {
				Mix_PlayChannel(-1, chunk, 0); // -1 自动选择通道
			}
		}
	}

	void setBgm(const std::string& path) {
		if (path != current_bgm_name)
		{
			stopBgm();
			if (bgm) { // 释放旧的 BGM
				Mix_FreeMusic(bgm);
			}
			bgm = Mix_LoadMUS(path.c_str());
			if (bgm)
			{
				current_bgm_name = path;
				Mix_PlayMusic(bgm, -1);
			}
			else {
				std::cout << "ERROR Bgm Load Failed." << "\n";
			}
		}
		else
		{
			//std::cout << "ERROR Same Bgm Name." << "\n";
		}
	}

	void pauseBgm() { Mix_PauseMusic(); }
	void resumeBgm() { Mix_ResumeMusic(); }
	void stopBgm() { Mix_HaltMusic(); }

	// 音效控制 (针对 Channel)
	void stopAllChannels() { Mix_HaltChannel(-1); } // 停止所有音效通道
	void pauseAllChannels() { Mix_Pause(-1); }      // 暂停所有通道 (包括 BGM 和音效)
	void resumeAll() { Mix_Resume(-1); }            // 恢复所有通道

	void setBgmVolume(int volume) {
		if (volume >= 0 && volume <= 128) {
			current_bgm_volume = volume;
			Mix_VolumeMusic(volume); // 只设置 Music 音量
		}
	}
	void setSfxVolume(int volume) {
		if (volume >= 0 && volume <= 128) {
			current_sfx_volume = volume;
			// 设置所有已加载音效的音量
			for (const auto& chunk_obj : chunk_list) {
				Mix_VolumeChunk(chunk_obj->getChunk(), volume);
			}
			// 注意：这只会改变列表中已加载音效的音量。
			// 未来 addAudio 的音效，需要在播放前设置其音量。
		}
	}
	int getBgmVolume() const {
		return current_bgm_volume;
	}
	int getSfxVolume() const {
		return current_sfx_volume;
	}

	void clearList() {
		stopAllChannels(); // 清理前停止所有音效
		chunk_list.clear();
		// 注意：不清除 bgm，因为它可能需要持续播放
	}

private:
	std::vector<std::unique_ptr<Chunk>> chunk_list;
	Mix_Music* bgm = nullptr;
	std::string current_bgm_name = "";
	int current_bgm_volume = 128; // 默认最大音量
	int current_sfx_volume = 128; // 默认最大音量
};