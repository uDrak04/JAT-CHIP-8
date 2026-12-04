#include <string>
#include <cstdlib>
#include <chrono>
#include <iostream>
#include "chip8.h"
#include "platform.h"

int main(int argc, char** argv)
{
	if (argc != 4) {
		std::cerr << "Usage: " << argv[0] << " <Scale> <Delay> <ROM>\n";
		std::exit(EXIT_FAILURE);
	}

	int videoScale = std::stoi(argv[1]);
	int cycleDelay = std::stoi(argv[2]);
	char const* romFilename = argv[3];

	Platform platform("CHIP-8 Emulator", Chip8::VIDEO_WIDTH * videoScale, Chip8::VIDEO_HEIGHT * videoScale, Chip8::VIDEO_WIDTH, Chip8::VIDEO_HEIGHT);

	Chip8 chip8;
	chip8.LoadRom(romFilename);

	int videoPitch = sizeof(chip8.video[0]) * Chip8::VIDEO_WIDTH;

	auto lastCycleTime = std::chrono::high_resolution_clock::now();
    auto lastTimerTime = lastCycleTime;
	bool quit = false;

    constexpr float TIMER_INTERVAL = 1000.0f / 60.0f;

	while (!quit) {
		quit = platform.ProcessInput(chip8.keypad);

		auto currentTime = std::chrono::high_resolution_clock::now();
		float dt = std::chrono::duration<float, std::chrono::milliseconds::period>(currentTime - lastCycleTime).count();

		if (dt > cycleDelay) {
			lastCycleTime = currentTime;
			chip8.Cycle();
		}

        float timerDt = std::chrono::duration<float, std::chrono::milliseconds::period>(currentTime - lastTimerTime).count();
        if (timerDt >= TIMER_INTERVAL) {
            lastTimerTime += std::chrono::duration_cast<std::chrono::high_resolution_clock::duration>(
                std::chrono::duration<float, std::milli>(TIMER_INTERVAL));
            chip8.TickTimers();
            platform.Update(chip8.video, videoPitch);
        }
        SDL_Delay(1);
	}

	return 0;
}