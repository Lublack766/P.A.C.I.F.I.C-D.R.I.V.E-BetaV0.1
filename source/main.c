#include <stdio.h>
#include <malloc.h>
#include <unistd.h>
#include <ppu-types.h>
#include <sys/process.h>
#include <sysutil/sysutil.h>
#include <rsx/rsx.h>
#include "game.h"
#include "input.h"
#include "rsxutil.h"

static volatile int running = 1;

SYS_PROCESS_PARAM(1001, 0x100000);

static void system_exit_callback(u64 status, u64 param, void *userdata)
{
    (void)param;
    (void)userdata;
    if (status == SYSUTIL_EXIT_GAME) {
        running = 0;
    }
}

int main(void)
{
    DriveGame game;
    VehicleInput input;
    void *host_addr = memalign(1024 * 1024, HOST_SIZE);

    if (!host_addr) {
        printf("Unable to allocate RSX host memory\n");
        return 1;
    }

    sysUtilRegisterCallback(SYSUTIL_EVENT_SLOT0, system_exit_callback, NULL);
    init_screen(host_addr, HOST_SIZE);
    setRenderTarget(curr_fb);
    input_init();
    game_init(&game);

    /*
     * Núcleo inicial de la aplicación PS3. Los módulos de vídeo RSX, mando,
     * audio, física y streaming se conectarán aquí sin depender de PC.
     */
    printf("D.R.I.V.E P.A.C.I.F.I.C BetaV0.24\n");
    printf("PS3 native bootstrap online\n");

    while (running) {
        input_poll(&input);
        if (input.repair && game.state.current == STATE_TITLE) {
            state_request(&game.state, STATE_GARAGE);
        } else if (input.throttle > 0.05f && game.state.current == STATE_GARAGE) {
            state_request(&game.state, STATE_EXPEDITION);
            mission_start(&game.mission);
        }
        state_apply(&game.state);
        game_update(&game, &input, 1.0f / 60.0f);
        rsxSetClearColor(context, render_clear_color(&game.render_frame));
        rsxSetClearDepthStencil(context, 0xffff);
        rsxClearSurface(context, GCM_CLEAR_R | GCM_CLEAR_G | GCM_CLEAR_B |
                        GCM_CLEAR_A | GCM_CLEAR_Z);
        flip();
        sysUtilCheckCallback();
        usleep(16666);
    }

    input_shutdown();
    sysUtilUnregisterCallback(SYSUTIL_EVENT_SLOT0);
    return 0;
}
