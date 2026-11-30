#include <Windows.h>

#include "./inc/natives.h"
#include "./inc/types.h"
#include "./inc/main.h"
#include "script.h"

static const Hash INPUT_SPRINT = 0x8FFC75D6;
static const ULONGLONG TAP_MAX_MS = 300;
static const float WALK_RATIO = 1.0f;

void ScriptMain() {
	bool wasRunningAtPress = false;
	bool wasDown = false;
	ULONGLONG pressTime = 0;

	while (true) {
		Ped ped = PLAYER::PLAYER_PED_ID();
		if (PED::IS_PED_IN_ANY_VEHICLE(ped, true)) {
			wasDown = false;
			wasRunningAtPress = false;
			scriptWait(0);
			continue;
		}
		bool down = CONTROLS::IS_CONTROL_PRESSED(0, INPUT_SPRINT);

		if (down && !wasDown) {
			pressTime = GetTickCount64();
			wasRunningAtPress = AI::IS_PED_RUNNING(ped) || AI::IS_PED_SPRINTING(ped);
		}
		else if (!down && wasDown) {
			bool isTap = (GetTickCount64() - pressTime) < TAP_MAX_MS;

			if (isTap && wasRunningAtPress) {
				PED::SET_PED_MAX_MOVE_BLEND_RATIO(ped, WALK_RATIO);
			}
			wasRunningAtPress = false;
		}

		wasDown = down;

		scriptWait(0);
	}
}