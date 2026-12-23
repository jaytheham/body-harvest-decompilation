#define MOD_QUEEN_MITES 5
#define MOD_QUEEN_BURST_DAMAGE 0x64
#define MOD_QUEEN_BURST_RADIUS 0x12C

/* Mod: death of Greece's and Java's Spyder Queens. She stays on her legs and swells up, leaking blood (884C0.c draws her
 * bigger: ModAlienLook.swell), then bursts, throwing out Mites. They are not part of her wave.
 *
 * Greece's and Java's code each include this, as memory for code that every level loads is short. They define:
 * MOD_QUEEN_DEATH, the function's name there, and MOD_QUEEN_MITE_TYPE, the level's Mite. */
void MOD_QUEEN_DEATH(u8 arg0) {
	AlienInstance *queen = &alienInstances[arg0];
	AlienInstance *mite;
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
	/* Before the Mites are there, or it would kill them */
	func_80124170_133120(queen->positionX, queen->positionY, queen->positionZ, MOD_QUEEN_BURST_DAMAGE, MOD_QUEEN_BURST_RADIUS, queen);

	angle = func_800038E0_44E0();
	for (i = 0; i < MOD_QUEEN_MITES; i++) {
		id = func_8007956C_8851C(MOD_QUEEN_MITE_TYPE);
		if (id == 0xFF) {
			break;
		}
		mite = &alienInstances[id];
		mite->direction = mite->facing = mite->desiredDirection = angle;
		mite->positionX = mite->previousX = queen->positionX + ((coss(angle & 0xFFFF) * 60) >> 15);
		mite->positionZ = mite->previousZ = queen->positionZ + ((sins(angle & 0xFFFF) * 60) >> 15);
		mite->positionY = mite->previousY = mite->unk48 = queen->positionY + 0x28; /* unk48: it starts in the air */
		mite->stage = queen->stage;
		mite->velocityY = 0x240;
		mite->speed = alienTypes[mite->typeIndex].defaultSpeed;
		mite->flags |= ALIEN_FLAG_FALL;
		/* Forced, as touching the player or each other would send them to the edge of the screen. With no room among the
		 * active aliens (0x40) or their joints (0x78, 3 for each Mite), they wait until there is some. */
		if ((D_8014ECCC < 0x40) && (D_8014ECD0 < (0x78 - 3))) {
			ForceAddActiveObject(id);
		}
		angle += 0x10000 / MOD_QUEEN_MITES;
	}
}
