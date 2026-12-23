#define MOD_QUEEN_CHILDREN 5
#define MOD_QUEEN_BURST_DAMAGE 0x64
#define MOD_QUEEN_BURST_RADIUS 0x12C

/* Mod: death of the Spyder Queens. She stays on her legs and swells up, leaking blood (884C0.c draws her bigger:
 * ModAlienLook.swell), then bursts, throwing out Mites in Greece and Java, or Mental HCUs of all three sizes in America
 * and Siberia. They are not part of her wave.
 *
 * Those levels' code each include this, as memory for code that every level loads is short. They define:
 * MOD_QUEEN_DEATH, the function's name there, and MOD_QUEEN_MITE_TYPE, the level's Mite, if it throws out Mites. */
void MOD_QUEEN_DEATH(u8 arg0) {
	AlienInstance *queen = &alienInstances[arg0];
#ifndef MOD_QUEEN_MITE_TYPE
	static u8 sizes[MOD_QUEEN_CHILDREN] = { 0, 2, 1, 2, 1 }; /* 0 large, 1 medium, 2 small */
#endif
	AlienInstance *child;
	s32 i;
	s32 angle;
	u8 id;

	if (!(queen->flags & (ALIEN_FLAG_ACTIVATION_PENDING | ALIEN_FLAG_IN_ACTIVE_LIST))) {
		return;
	}
	if (!(queen->flags & ALIEN_FLAG_DEAD)) {
		func_80137468_146418(arg0, 0xE);
		queen->unk2C = MOD_QUEEN_SWELL_FRAMES;
		return;
	}
	if (queen->unk2C > 1) {
		if ((queen->unk2C % ((queen->unk2C > (MOD_QUEEN_SWELL_FRAMES / 2)) ? 8 : 4)) == 0) {
			func_800E093C_EF8EC(queen->positionX, queen->positionY + 0x28, queen->positionZ, 0);
		}
		if (queen->unk2C & 2) {
			queen->flags |= ALIEN_FLAG_HIT_FLASH;
		}
		return;
	}
	if (queen->unk2C != 1) {
		return;
	}

	for (i = 0; i < 3; i++) {
		func_800E093C_EF8EC(queen->positionX, queen->positionY + 0x28, queen->positionZ, 0);
	}
	func_80137130_1460E0(0, 0xF4, queen->positionX, queen->positionY, queen->positionZ);
	CreateColoredExplosionEffect(queen->positionX, queen->positionY, queen->positionZ, alienTypes[queen->typeIndex].collisionRadius * 2, 0);
	/* Before her children are there, or it would kill them */
	func_80124170_133120(queen->positionX, queen->positionY, queen->positionZ, MOD_QUEEN_BURST_DAMAGE, MOD_QUEEN_BURST_RADIUS, queen);

	angle = func_800038E0_44E0();
	for (i = 0; i < MOD_QUEEN_CHILDREN; i++) {
#ifdef MOD_QUEEN_MITE_TYPE
		id = func_8007956C_8851C(MOD_QUEEN_MITE_TYPE);
#else
		id = func_8007956C_8851C(ALIEN_MENTAL_HCU);
#endif
		if (id == 0xFF) {
			break;
		}
		child = &alienInstances[id];
		child->direction = child->facing = child->desiredDirection = angle;
		child->positionX = child->previousX = queen->positionX + ((coss(angle & 0xFFFF) * 60) >> 15);
		child->positionZ = child->previousZ = queen->positionZ + ((sins(angle & 0xFFFF) * 60) >> 15);
		child->stage = queen->stage;
#ifdef MOD_QUEEN_MITE_TYPE
		child->unk48 = queen->positionY + 0x28; /* it starts in the air */
#else
		child->unk26 = sizes[i];
#endif
		/* Forced, as touching the player or each other would send them to the edge of the screen. With no room among the
		 * active aliens (0x40) or their joints (0x78, at most 3 each), they wait until there is some. */
		if ((D_8014ECCC < 0x40) && (D_8014ECD0 < (0x78 - 3))) {
			ForceAddActiveObject(id);
		}
		child->positionY = child->previousY = queen->positionY + 0x28;
		child->flags |= ALIEN_FLAG_FALL;
#ifdef MOD_QUEEN_MITE_TYPE
		child->velocityY = 0x240;
		child->speed = alienTypes[child->typeIndex].defaultSpeed;
#else
		child->velocityY = 0x320;
		child->speed = 0x380;
#endif
		angle += 0x10000 / MOD_QUEEN_CHILDREN;
	}
}
