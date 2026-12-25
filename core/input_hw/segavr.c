/***************************************************************************************
 *  Genesis Plus
 *  Sega VR (unreleased headset, port 2)
 *
 *  Copyright (C) 2026  Andrei Kiralv, with Red (Claude, by Anthropic)
 *
 *  Same license as Genesis Plus GX, see LICENSE.txt.
 *
 *  Written after the comments in Sega's driver, version 3.6 (12/28/93), which is part
 *  of the source code of Nuclear Rush. It wasn't tested with a real headset.
 *
 *  The console sets TH and TR. The headset answers with TL and four data bits.
 *
 *    TH TR   TL
 *     1  1    1   idle, data is 0
 *     1  0    0   reset
 *     0  1    0   first data, then every second one
 *     0  0    1   second data, then every second one
 *
 *  Data after a reset: ID (8), reserved, then the position as below.
 *  Position:           L R X8 Y8 | X7-X4 | X3-X0 | Y7-Y4 | Y3-Y0
 ****************************************************************************************/

#include "shared.h"
#include "segavr.h"

#define TH 0x40
#define TR 0x20
#define TL 0x10

int segavr_enabled = 0;

static struct
{
  uint8 state;        /* TH and TR */
  uint8 step;         /* number of the data */
  uint8 id;           /* the ID comes first */
  uint8 eye;          /* next eye */
  uint8 last;         /* eye of the last complete reading */
  unsigned int count; /* complete readings */
  int yaw;
  int pitch;
} vr;

void segavr_reset(void)
{
  vr.state = TH | TR;
  vr.step = 0;
  vr.id = 0;
  vr.eye = 0;
  vr.last = 0;
}

void segavr_set_angles(int yaw, int pitch)
{
  vr.yaw = ((yaw % 360) + 360) % 360;
  vr.pitch = (pitch > 30) ? 30 : (pitch < -30) ? -30 : pitch;
}

int segavr_eye(void)
{
  return vr.last;
}

unsigned int segavr_readings(void)
{
  return vr.count;
}

static uint8 segavr_data(void)
{
  int y = vr.pitch & 0x1ff;
  int n = vr.step - 1;

  if (vr.id)
  {
    if (n == 0) return 8;
    if (n == 1) return 0;
    n -= 2;
  }

  switch (n)
  {
    case 0:  return (vr.eye ? 4 : 8) | (((vr.yaw >> 8) & 1) << 1) | (y >> 8);
    case 1:  return (vr.yaw >> 4) & 15;
    case 2:  return vr.yaw & 15;
    case 3:  return (y >> 4) & 15;
    case 4:  return y & 15;
    default: return 0;
  }
}

void segavr_write(unsigned char data, unsigned char mask)
{
  uint8 state = ((vr.state & ~mask) | (data & mask)) & (TH | TR);

  if (state == vr.state)
    return;

  if (state == (TH | TR))
  {
    if (!(vr.state & TH))
    {
      /* end of a reading */
      if (vr.step >= (vr.id ? 7 : 5))
      {
        vr.last = vr.eye;
        vr.eye ^= 1;
        vr.count++;
      }
      vr.id = 0;
    }
    vr.step = 0;
  }
  else if (state == TH)
  {
    vr.id = 1;
    vr.step = 0;
  }
  else if (vr.step < 255)
  {
    vr.step++;
  }

  vr.state = state;
}

unsigned char segavr_read(void)
{
  if (vr.state == (TH | TR))
    return vr.state | TL;
  if (vr.state == TH)
    return vr.state;
  return vr.state | ((vr.state & TR) ? 0 : TL) | segavr_data();
}

/* ROM access; cart.rom has swapped bytes on little endian systems */
#ifdef LSB_FIRST
#define ROM8(a) cart.rom[(a) ^ 1]
#else
#define ROM8(a) cart.rom[(a)]
#endif

static int rom_match(uint32 addr, const uint8 *data, int size)
{
  int i;
  for (i = 0; i < size; i++)
    if (ROM8(addr + i) != data[i]) return 0;
  return 1;
}

static void rom_patch(uint32 addr, const uint8 *data, int size)
{
  int i;
  for (i = 0; i < size; i++)
    ROM8(addr + i) = data[i];
}

static int is_iron_hammer(void)
{
  return (cart.romsize == 0x200000) && rom_match(0x120, (const uint8 *)"IRON HAMMER", 11);
}

int segavr_detect(void)
{
  if ((cart.romsize >= 0x200) && rom_match(0x120, (const uint8 *)"NUCLEAR RUSH", 12))
    return SEGAVR_GAME_STEREO;
  if (is_iron_hammer())
    return SEGAVR_GAME_MONO;
  return SEGAVR_GAME_NONE;
}

/* The Sega Channel version of Iron Hammer still has the headset driver ($1738, $1746) and
   the code that uses the position ($3BB4), but nothing calls the driver. */
int segavr_patch_iron_hammer(void)
{
  static const struct { uint32 addr; int size; uint8 old[20]; uint8 new_[20]; } patch[] =
  {
    /* vertical interrupt */
    { 0x78, 4,
      { 0x00, 0x00, 0x2b, 0x64 },
      { 0x00, 0x18, 0xb7, 0xa0 } },
    /* hardware setup at power on, followed by the start of the headset */
    { 0x76e, 6,
      { 0x4e, 0xb9, 0x00, 0x00, 0x65, 0x5a },
      { 0x4e, 0xb9, 0x00, 0x18, 0xb7, 0x80 } },
    /* the same after the game */
    { 0xb9e, 6,
      { 0x4e, 0xb9, 0x00, 0x00, 0x65, 0x5a },
      { 0x4e, 0xb9, 0x00, 0x18, 0xb7, 0x80 } },
    /* second controller, not read if there is a headset */
    { 0x168c, 6,
      { 0x54, 0x4e, 0x7e, 0x01, 0x61, 0x26 },
      { 0x4e, 0xb9, 0x00, 0x18, 0xb7, 0xc0 } },
    /* new: hardware setup, then jsr $1738 */
    { 0x18b780, 20,
      { 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff },
      { 0x4e, 0xb9, 0x00, 0x00, 0x65, 0x5a, 0x48, 0xe7, 0xff, 0xfe, 0x4e, 0xb8, 0x17, 0x38, 0x4c, 0xdf, 0x7f, 0xff, 0x4e, 0x75 } },
    /* new: jsr $1746 if there is a headset, then the normal interrupt */
    { 0x18b7a0, 20,
      { 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff },
      { 0x48, 0xe7, 0xff, 0xfe, 0x4a, 0x38, 0xfd, 0x1c, 0x67, 0x04, 0x4e, 0xb8, 0x17, 0x46, 0x4e, 0xf9, 0x00, 0x00, 0x2b, 0x68 } },
    /* new: second controller */
    { 0x18b7c0, 16,
      { 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff },
      { 0x4a, 0x38, 0xfd, 0x1c, 0x66, 0x08, 0x54, 0x4e, 0x7e, 0x01, 0x4e, 0xb8, 0x16, 0xb8, 0x4e, 0x75 } }
  };
  int i;

  if (!is_iron_hammer())
    return 0;

  for (i = 0; i < (int)(sizeof(patch) / sizeof(patch[0])); i++)
    if (!rom_match(patch[i].addr, patch[i].old, patch[i].size)) return 0;
  for (i = 0; i < (int)(sizeof(patch) / sizeof(patch[0])); i++)
    rom_patch(patch[i].addr, patch[i].new_, patch[i].size);
  return 1;
}
