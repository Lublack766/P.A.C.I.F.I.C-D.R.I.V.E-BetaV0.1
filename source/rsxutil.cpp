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

typedef struct DemoPoint { int x, y; } DemoPoint;

static inline int demo_edge(DemoPoint a, DemoPoint b, int x, int y)
{
	return (x - a.x) * (b.y - a.y) - (y - a.y) * (b.x - a.x);
}

static void demo_triangle(u32 *pixels, u32 w, u32 h, DemoPoint a, DemoPoint b, DemoPoint c, u32 color)
{
	int minx = a.x, maxx = a.x, miny = a.y, maxy = a.y;
	if (b.x < minx) minx = b.x; if (c.x < minx) minx = c.x;
	if (b.x > maxx) maxx = b.x; if (c.x > maxx) maxx = c.x;
	if (b.y < miny) miny = b.y; if (c.y < miny) miny = c.y;
	if (b.y > maxy) maxy = b.y; if (c.y > maxy) maxy = c.y;
	if (minx < 0) minx = 0; if (miny < 0) miny = 0;
	if (maxx >= (int)w) maxx = (int)w - 1; if (maxy >= (int)h) maxy = (int)h - 1;
	int area = demo_edge(a, b, c.x, c.y);
	if (area == 0) return;
	for (int y = miny; y <= maxy; ++y) for (int x = minx; x <= maxx; ++x) {
		int w0 = demo_edge(b, c, x, y), w1 = demo_edge(c, a, x, y), w2 = demo_edge(a, b, x, y);
		if ((w0 >= 0 && w1 >= 0 && w2 >= 0) || (w0 <= 0 && w1 <= 0 && w2 <= 0)) pixels[y * w + x] = color;
	}
}

static void demo_quad(u32 *pixels, u32 w, u32 h, DemoPoint a, DemoPoint b, DemoPoint c, DemoPoint d, u32 color)
{
	demo_triangle(pixels, w, h, a, b, c, color);
	demo_triangle(pixels, w, h, a, c, d, color);
}

void rsxDrawDemoFrame(u32 sky_color, u32 road_color, u32 game_state, float fuel, float body_health, float speed)
{
	/* CPU-authored back-buffer scene: a safe RSX bring-up image before shaders. */
	u32 *pixels = color_buffer[curr_fb];
	u32 w = display_width, h = display_height;
	u32 horizon = h * 46 / 100;
	u32 y, x;
	static u32 anomaly_tick = 0;
	anomaly_tick++;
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
	/* animated anomaly particles, kept intentionally cheap for the PPU */
	for (u32 particle = 0; particle < 16; ++particle) {
		int px = cx + (int)((particle * 37u + anomaly_tick * (particle + 3u)) % (u32)(radius * 2 + 1)) - radius;
		int py = cy + (int)((particle * 61u + anomaly_tick * 2u) % (u32)(radius * 2 + 1)) - radius;
		int dx = px - cx, dy = py - cy;
		if (dx * dx + dy * dy < radius * radius && px >= 1 && py >= 1 && (u32)(px + 2) < w && (u32)(py + 2) < h) {
			for (int sy = 0; sy < 3; ++sy) for (int sx = 0; sx < 3; ++sx) pixels[(py + sy) * w + px + sx] = (particle & 1u) ? 0x54dff2 : 0x8a6cff;
		}
	}
	/* light rain streaks across the storm sky */
	for (u32 drop = 0; drop < 28; ++drop) {
		int dx = (int)((drop * 83u + anomaly_tick * 3u) % (w ? w : 1u));
		int dy = (int)((drop * 47u + anomaly_tick * 5u) % (h * 48 / 100u));
		for (int step = 0; step < 7; ++step) {
			int rx = dx - step * 2, ry = dy + step * 5;
			if (rx >= 0 && ry >= 0 && (u32)rx < w && (u32)ry < h) pixels[ry * w + rx] = 0x557b92;
		}
	}
	/* speed streaks respond to the vehicle physics */
	if (speed < 0.0f) speed = 0.0f;
	if (speed > 1.0f) speed = 1.0f;
	for (u32 streak = 0; streak < 10; ++streak) {
		int sx = (int)((streak * 97u + anomaly_tick * (3u + (u32)(speed * 8.0f))) % (w ? w : 1u));
		int sy = (int)(h * .58f + ((streak * 31u + anomaly_tick * 4u) % (h * 35u / 100u)));
		int length = 4 + (int)(speed * 22.0f);
		for (int step = 0; step < length; ++step) {
			int rx = sx, ry = sy + step * 2;
			if (rx >= 0 && ry >= 0 && (u32)rx < w && (u32)ry < h) pixels[ry * w + rx] = 0x31556a;
		}
	}
	/* low-poly 3D vehicle: perspective faces, cabin, glass and shadow */
	DemoPoint shadow_a = {(int)(w * .30f), (int)(h * .80f)}, shadow_b = {(int)(w * .70f), (int)(h * .80f)};
	demo_quad(pixels, w, h, shadow_a, (DemoPoint){shadow_b.x, shadow_b.y + 18}, (DemoPoint){shadow_b.x + 30, shadow_b.y + 8}, (DemoPoint){shadow_a.x - 30, shadow_a.y + 8}, 0x080b12);
	DemoPoint body_a = {(int)(w * .34f), (int)(h * .66f)}, body_b = {(int)(w * .66f), (int)(h * .66f)};
	DemoPoint body_c = {(int)(w * .70f), (int)(h * .76f)}, body_d = {(int)(w * .30f), (int)(h * .76f)};
	demo_quad(pixels, w, h, body_a, body_b, body_c, body_d, 0xa7bbc7);
	demo_quad(pixels, w, h, body_b, (DemoPoint){body_b.x + 20, body_b.y + 10}, (DemoPoint){body_c.x + 10, body_c.y - 4}, body_c, 0x536b79);
	demo_quad(pixels, w, h, body_a, (DemoPoint){body_a.x + 20, body_a.y + 10}, (DemoPoint){body_d.x - 10, body_d.y - 4}, body_d, 0x5c7484);
	DemoPoint cab_a = {(int)(w * .40f), (int)(h * .65f)}, cab_b = {(int)(w * .60f), (int)(h * .65f)};
	demo_quad(pixels, w, h, cab_a, cab_b, (DemoPoint){(int)(w * .56f), (int)(h * .54f)}, (DemoPoint){(int)(w * .44f), (int)(h * .54f)}, 0x263b4c);
	demo_quad(pixels, (u32)w, (u32)h, (DemoPoint){(int)(w * .445f), (int)(h * .595f)}, (DemoPoint){(int)(w * .50f), (int)(h * .595f)}, (DemoPoint){(int)(w * .50f), (int)(h * .555f)}, (DemoPoint){(int)(w * .45f), (int)(h * .555f)}, 0x6ea4b4);
	demo_quad(pixels, w, h, (DemoPoint){(int)(w * .505f), (int)(h * .595f)}, (DemoPoint){(int)(w * .555f), (int)(h * .595f)}, (DemoPoint){(int)(w * .55f), (int)(h * .555f)}, (DemoPoint){(int)(w * .505f), (int)(h * .555f)}, 0x4d8194);
	/* wheels */
	int wheel_y = (int)(h * .765f), wheel_r = (int)(h * .045f);
	for (int wheel = -1; wheel <= 1; wheel += 2) {
		int wx = (int)(w * .40f) + wheel * (int)(w * .16f);
		for (int yy = -wheel_r; yy <= wheel_r; ++yy) for (int xx = -wheel_r; xx <= wheel_r; ++xx)
			if (xx * xx + yy * yy < wheel_r * wheel_r && wx + xx >= 0 && wheel_y + yy >= 0 && (u32)(wx + xx) < w && (u32)(wheel_y + yy) < h) pixels[(wheel_y + yy) * w + wx + xx] = 0x05070b;
	}
	/* wet asphalt reflection under the vehicle */
	DemoPoint refl_a = {(int)(w * .37f), (int)(h * .79f)}, refl_b = {(int)(w * .63f), (int)(h * .79f)};
	demo_quad(pixels, w, h, refl_a, refl_b, (DemoPoint){(int)(w * .58f), (int)(h * .84f)}, (DemoPoint){(int)(w * .42f), (int)(h * .84f)}, 0x263c49);
	demo_quad(pixels, w, h, (DemoPoint){(int)(w * .42f), (int)(h * .81f)}, (DemoPoint){(int)(w * .58f), (int)(h * .81f)}, (DemoPoint){(int)(w * .55f), (int)(h * .825f)}, (DemoPoint){(int)(w * .45f), (int)(h * .825f)}, 0x365a68);
	/* anomaly light spill */
	DemoPoint glow_a = {(int)(w * .69f), (int)(h * .57f)}, glow_b = {(int)(w * .81f), (int)(h * .57f)};
	demo_quad(pixels, w, h, glow_a, glow_b, (DemoPoint){(int)(w * .78f), (int)(h * .62f)}, (DemoPoint){(int)(w * .72f), (int)(h * .62f)}, 0x1c5268);
	/* cockpit HUD panels: status, fuel, damage and objective */
	DemoPoint panel_a = {(int)(w * .055f), (int)(h * .08f)};
	DemoPoint panel_b = {(int)(w * .30f), (int)(h * .08f)};
	DemoPoint panel_c = {(int)(w * .30f), (int)(h * .20f)};
	DemoPoint panel_d = {(int)(w * .055f), (int)(h * .20f)};
	demo_quad(pixels, w, h, panel_a, panel_b, panel_c, panel_d, 0x111d2b);
	demo_quad(pixels, w, h, (DemoPoint){panel_a.x + 8, panel_a.y + 8}, (DemoPoint){panel_b.x - 8, panel_b.y + 8}, (DemoPoint){panel_b.x - 8, panel_a.y + 15}, (DemoPoint){panel_a.x + 8, panel_a.y + 15}, 0x2c83a0);
	/* fuel and body condition bars */
	demo_quad(pixels, w, h, (DemoPoint){panel_a.x + 12, panel_a.y + 34}, (DemoPoint){panel_a.x + 160, panel_a.y + 34}, (DemoPoint){panel_a.x + 160, panel_a.y + 43}, (DemoPoint){panel_a.x + 12, panel_a.y + 43}, 0x273542);
	if (fuel < 0.0f) fuel = 0.0f; if (fuel > 100.0f) fuel = 100.0f;
	if (body_health < 0.0f) body_health = 0.0f; if (body_health > 100.0f) body_health = 100.0f;
	int fuel_width = 12 + (int)(fuel * 1.03f);
	int body_width = 12 + (int)(body_health * 1.26f);
	demo_quad(pixels, w, h, (DemoPoint){panel_a.x + 12, panel_a.y + 34}, (DemoPoint){panel_a.x + fuel_width, panel_a.y + 34}, (DemoPoint){panel_a.x + fuel_width, panel_a.y + 43}, (DemoPoint){panel_a.x + 12, panel_a.y + 43}, 0x35b8d2);
	demo_quad(pixels, w, h, (DemoPoint){panel_a.x + 12, panel_a.y + 58}, (DemoPoint){panel_a.x + 160, panel_a.y + 58}, (DemoPoint){panel_a.x + 160, panel_a.y + 67}, (DemoPoint){panel_a.x + 12, panel_a.y + 67}, 0x273542);
	demo_quad(pixels, w, h, (DemoPoint){panel_a.x + 12, panel_a.y + 58}, (DemoPoint){panel_a.x + body_width, panel_a.y + 58}, (DemoPoint){panel_a.x + body_width, panel_a.y + 67}, (DemoPoint){panel_a.x + 12, panel_a.y + 67}, body_health < 30.0f ? 0xd04444 : 0xd58c4b);
	/* objective marker */
	DemoPoint obj_a = {(int)(w * .72f), (int)(h * .08f)}, obj_b = {(int)(w * .94f), (int)(h * .08f)};
	demo_quad(pixels, w, h, obj_a, obj_b, (DemoPoint){obj_b.x, obj_b.y + 54}, (DemoPoint){obj_a.x, obj_a.y + 54}, 0x111d2b);
	demo_quad(pixels, w, h, (DemoPoint){obj_a.x + 10, obj_a.y + 10}, (DemoPoint){obj_a.x + 18, obj_a.y + 10}, (DemoPoint){obj_a.x + 18, obj_a.y + 42}, (DemoPoint){obj_a.x + 10, obj_a.y + 42}, 0x2dd1ed);
	/* speedometer ring */
	int sx = (int)(w * .86f), sy = (int)(h * .82f), sr = (int)(h * .09f);
	for (int yy = -sr; yy <= sr; ++yy) for (int xx = -sr; xx <= sr; ++xx) {
		int d = xx * xx + yy * yy;
		if (d > sr * sr - sr * 3 && d < sr * sr + sr * 3 && sx + xx >= 0 && sy + yy >= 0 && (u32)(sx + xx) < w && (u32)(sy + yy) < h) pixels[(sy + yy) * w + sx + xx] = 0x35b8d2;
	}
	if (game_state == 0u || game_state == 1u) {
		DemoPoint a = {(int)(w * .08f), (int)(h * .30f)}, b = {(int)(w * .43f), (int)(h * .30f)};
		demo_quad(pixels, w, h, a, b, (DemoPoint){b.x, b.y + (int)(h * .26f)}, (DemoPoint){a.x, a.y + (int)(h * .26f)}, 0x0b1422);
		demo_quad(pixels, w, h, (DemoPoint){a.x + 12, a.y + 12}, (DemoPoint){b.x - 12, a.y + 12}, (DemoPoint){b.x - 12, a.y + 20}, (DemoPoint){a.x + 12, a.y + 20}, 0x35b8d2);
		for (u32 row = 0; row < 3; ++row) {
			int top = a.y + 42 + (int)row * 34;
			demo_quad(pixels, w, h, (DemoPoint){a.x + 20, top}, (DemoPoint){b.x - 20, top}, (DemoPoint){b.x - 20, top + 18}, (DemoPoint){a.x + 20, top + 18}, row == (game_state == 0u ? 0u : 1u) ? 0x24647d : 0x1a2836);
		}
	}
	if (game_state == 3u) {
		DemoPoint a = {(int)(w * .34f), (int)(h * .30f)}, b = {(int)(w * .66f), (int)(h * .30f)};
		demo_quad(pixels, w, h, a, b, (DemoPoint){b.x, b.y + (int)(h * .30f)}, (DemoPoint){a.x, a.y + (int)(h * .30f)}, 0x101d2c);
		demo_quad(pixels, w, h, (DemoPoint){a.x + 12, a.y + 12}, (DemoPoint){b.x - 12, a.y + 12}, (DemoPoint){b.x - 12, a.y + 20}, (DemoPoint){a.x + 12, a.y + 20}, 0xd58c4b);
		for (u32 row = 0; row < 2; ++row) {
			int top = a.y + 50 + (int)row * 42;
			demo_quad(pixels, w, h, (DemoPoint){a.x + 30, top}, (DemoPoint){b.x - 30, top}, (DemoPoint){b.x - 30, top + 22}, (DemoPoint){a.x + 30, top + 22}, row == 0u ? 0x24647d : 0x1a2836);
		}
	}
}
