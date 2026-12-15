#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <malloc.h>
#include <ppu-types.h>

#include <sysutil/video.h>

#include "rsxutil.h"

#define GCM_LABEL_INDEX		255

videoResolution res;
gcmContextData *context = NULL;

u32 curr_fb = 0;
u32 first_fb = 1;

u32 display_width;
u32 display_height;

u32 depth_pitch;
u32 depth_offset;
u32 *depth_buffer;

u32 color_pitch;
u32 color_offset[2];
u32 *color_buffer[2];

static u32 sLabelVal = 1;

static void waitFinish()
{
	rsxSetWriteBackendLabel(context,GCM_LABEL_INDEX,sLabelVal);

	rsxFlushBuffer(context);

	while(*(vu32*)gcmGetLabelAddress(GCM_LABEL_INDEX)!=sLabelVal)
		usleep(30);

	++sLabelVal;
}

static void waitRSXIdle()
{
	rsxSetWriteBackendLabel(context,GCM_LABEL_INDEX,sLabelVal);
	rsxSetWaitLabel(context,GCM_LABEL_INDEX,sLabelVal);

	++sLabelVal;

	waitFinish();
}

void setRenderTarget(u32 index)
{
	gcmSurface sf;

	sf.colorFormat		= GCM_SURFACE_X8R8G8B8;
	sf.colorTarget		= GCM_SURFACE_TARGET_0;
	sf.colorLocation[0]	= GCM_LOCATION_RSX;
	sf.colorOffset[0]	= color_offset[index];
	sf.colorPitch[0]	= color_pitch;

	sf.colorLocation[1]	= GCM_LOCATION_RSX;
	sf.colorLocation[2]	= GCM_LOCATION_RSX;
	sf.colorLocation[3]	= GCM_LOCATION_RSX;
	sf.colorOffset[1]	= 0;
	sf.colorOffset[2]	= 0;
	sf.colorOffset[3]	= 0;
	sf.colorPitch[1]	= 64;
	sf.colorPitch[2]	= 64;
	sf.colorPitch[3]	= 64;

	sf.depthFormat		= GCM_SURFACE_ZETA_Z16;
	sf.depthLocation	= GCM_LOCATION_RSX;
	sf.depthOffset		= depth_offset;
	sf.depthPitch		= depth_pitch;

	sf.type				= GCM_SURFACE_TYPE_LINEAR;
	sf.antiAlias		= GCM_SURFACE_CENTER_1;

	sf.width			= display_width;
	sf.height			= display_height;
	sf.x				= 0;
	sf.y				= 0;

	rsxSetSurface(context,&sf);
}

void init_screen(void *host_addr,u32 size)
{
	rsxInit(&context,CB_SIZE,size,host_addr);

	videoState state;
	videoGetState(0,0,&state);

	videoGetResolution(state.displayMode.resolution,&res);

	videoConfiguration vconfig;
	memset(&vconfig,0,sizeof(videoConfiguration));

	vconfig.resolution = state.displayMode.resolution;
	vconfig.format = VIDEO_BUFFER_FORMAT_XRGB;
	vconfig.pitch = res.width*sizeof(u32);

	waitRSXIdle();

	videoConfigure(0,&vconfig,NULL,0);
	videoGetState(0,0,&state);

	gcmSetFlipMode(GCM_FLIP_VSYNC);

	display_width = res.width;
	display_height = res.height;

	color_pitch = display_width*sizeof(u32);
	color_buffer[0] = (u32*)rsxMemalign(64,(display_height*color_pitch));
	color_buffer[1] = (u32*)rsxMemalign(64,(display_height*color_pitch));

	rsxAddressToOffset(color_buffer[0],&color_offset[0]);
	rsxAddressToOffset(color_buffer[1],&color_offset[1]);

	gcmSetDisplayBuffer(0,color_offset[0],color_pitch,display_width,display_height);
	gcmSetDisplayBuffer(1,color_offset[1],color_pitch,display_width,display_height);

	depth_pitch = display_width*sizeof(u32);
	depth_buffer = (u32*)rsxMemalign(64,(display_height*depth_pitch)*2);
	rsxAddressToOffset(depth_buffer,&depth_offset);
}

void waitflip()
{
	while(gcmGetFlipStatus()!=0)
		usleep(200);
	gcmResetFlipStatus();
}

void flip()
{
	if(!first_fb) waitflip();
	else gcmResetFlipStatus();

	gcmSetFlip(context,curr_fb);
	rsxFlushBuffer(context);

	gcmSetWaitFlip(context);

	curr_fb ^= 1;
	setRenderTarget(curr_fb);

	first_fb = 0;
}

static inline u32 demo_mix(u32 a, u32 b, u32 t)
{
	u32 ar = (a >> 16) & 0xff, ag = (a >> 8) & 0xff, ab = a & 0xff;
	u32 br = (b >> 16) & 0xff, bg = (b >> 8) & 0xff, bb = b & 0xff;
	return (((ar * (255 - t) + br * t) / 255) << 16) |
	       (((ag * (255 - t) + bg * t) / 255) << 8) |
	       ((ab * (255 - t) + bb * t) / 255);
}

void rsxDrawDemoFrame(u32 sky_color, u32 road_color)
{
	/* CPU-authored back-buffer scene: a safe RSX bring-up image before shaders. */
	u32 *pixels = color_buffer[curr_fb];
	u32 w = display_width, h = display_height;
	u32 horizon = h * 46 / 100;
	u32 y, x;
	for (y = 0; y < h; ++y) {
		u32 t = (y < horizon) ? (y * 255 / (horizon ? horizon : 1)) : 255;
		u32 row_color = (y < horizon) ? demo_mix(sky_color, 0x18203c, t) : road_color;
		for (x = 0; x < w; ++x) pixels[y * w + x] = row_color;
	}
	/* horizon glow */
	for (y = horizon > 18 ? horizon - 18 : 0; y < horizon; ++y)
		for (x = 0; x < w; ++x) pixels[y * w + x] = demo_mix(pixels[y * w + x], 0x2b7ca8, 80);
	/* road perspective lane */
	for (y = horizon; y < h; ++y) {
		u32 depth = y - horizon;
		u32 half = 20 + depth * w / (h * 2);
		u32 center = w / 2;
		for (x = center > half ? center - half : 0; x < center + half && x < w; ++x)
			pixels[y * w + x] = demo_mix(pixels[y * w + x], 0x0a0d16, 140);
	}
	/* road markings */
	for (y = horizon + 35; y < h; y += 88) {
		u32 mark = 8 + (y - horizon) / 18;
		for (u32 yy = y; yy < y + mark && yy < h; ++yy)
			for (x = w / 2 - mark / 2; x < w / 2 + mark / 2; ++x) pixels[yy * w + x] = 0xb7a06a;
	}
	/* anomaly ring */
	int cx = (int)(w * 72 / 100), cy = (int)(h * 37 / 100), radius = (int)(h * 18 / 100);
	for (int yy = -radius; yy <= radius; ++yy) for (int xx = -radius; xx <= radius; ++xx) {
		int d = xx * xx + yy * yy, r2 = radius * radius;
		if (d > r2 - radius * 3 && d < r2 + radius * 3) {
			int px = cx + xx, py = cy + yy;
			if (px >= 0 && py >= 0 && (u32)px < w && (u32)py < h) pixels[py * w + px] = 0x28bce8;
		}
	}
	/* vehicle silhouette */
	u32 carx = w * 50 / 100, cary = h * 68 / 100, carw = w * 24 / 100, carh = h * 10 / 100;
	for (y = cary; y < cary + carh && y < h; ++y)
		for (x = carx - carw / 2; x < carx + carw / 2 && x < w; ++x) if (x < w) pixels[y * w + x] = 0xa7bbc7;
	for (y = cary - carh * 7 / 10; y < cary + 2 && y < h; ++y)
		for (x = carx - carw * 3 / 10; x < carx + carw * 3 / 10 && x < w; ++x) if (x < w) pixels[y * w + x] = 0x243746;
	for (int wheel = -1; wheel <= 1; wheel += 2) {
		int wx = (int)carx + wheel * (int)(carw * 34 / 100), wy = (int)(cary + carh);
		for (int yy = -12; yy <= 12; ++yy) for (int xx = -12; xx <= 12; ++xx)
			if (xx * xx + yy * yy < 144 && wx + xx >= 0 && wy + yy >= 0 && (u32)(wx + xx) < w && (u32)(wy + yy) < h) pixels[(wy + yy) * w + wx + xx] = 0x05070b;
	}
}
