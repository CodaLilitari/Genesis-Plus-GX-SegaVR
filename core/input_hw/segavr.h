/***************************************************************************************
 *  Genesis Plus
 *  Sega VR (unreleased headset, port 2)
 *
 *  Copyright (C) 2026  Andrei Kiralv, with Red (Claude, by Anthropic)
 *
 *  Same license as Genesis Plus GX, see LICENSE.txt.
 ****************************************************************************************/

#ifndef _SEGAVR_H_
#define _SEGAVR_H_

/* Known games */
#define SEGAVR_GAME_NONE    0
#define SEGAVR_GAME_STEREO  1  /* has a picture for each eye (Nuclear Rush) */
#define SEGAVR_GAME_MONO    2  /* head tracking only (Iron Hammer) */

extern int segavr_enabled;

extern void segavr_reset(void);
extern unsigned char segavr_read(void);
extern void segavr_write(unsigned char data, unsigned char mask);

/* yaw: 0-359, higher values are further to the left; pitch: -30 (down) to 30 (up) */
extern void segavr_set_angles(int yaw, int pitch);

/* eye of the last reading (0: left, 1: right) and number of readings */
extern int segavr_eye(void);
extern unsigned int segavr_readings(void);

/* looks for a known game in the loaded ROM */
extern int segavr_detect(void);

/* connects the unused headset code of Iron Hammer (Sega Channel version) */
extern int segavr_patch_iron_hammer(void);

#endif
