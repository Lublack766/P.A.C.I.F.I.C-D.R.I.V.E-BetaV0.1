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

    u32 visual_frame = 0;

    /*
     * Núcleo inicial de la aplicación PS3. Los módulos de vídeo RSX, mando,
     * audio, física y streaming se conectarán aquí sin depender de PC.
     */
    printf("D.R.I.V.E P.A.C.I.F.I.C BetaV0.35\n");
    printf("PS3 native bootstrap online\n");

    while (running) {
        input_poll(&input);
        if (game.state.current == STATE_TITLE) {
            if (input.menu_up) game.menu.selected = (game.menu.selected + 2) % 3;
            if (input.menu_down) game.menu.selected = (game.menu.selected + 1) % 3;
            if (input.menu_select || input.repair) state_request(&game.state, STATE_GARAGE);
        } else if (game.state.current == STATE_GARAGE && (input.menu_select || input.throttle > 0.05f)) {
            state_request(&game.state, STATE_EXPEDITION);
            mission_start(&game.mission);
        } else if (input.menu_back && game.state.current == STATE_EXPEDITION) {
            state_request(&game.state, STATE_PAUSE);
        } else if ((input.menu_back || input.menu_select) && game.state.current == STATE_PAUSE) {
            state_request(&game.state, STATE_EXPEDITION);
        } else if (input.menu_back && game.state.current == STATE_GARAGE) {
            state_request(&game.state, STATE_TITLE);
        }
        state_apply(&game.state);
        if (game.state.current != STATE_PAUSE) {
            game_update(&game, &input, 1.0f / 60.0f);
        }
        sysUtilCheckCallback();
        /* Keep the PPU responsive to the PS button: the CPU demo scene is
         * rendered at 15 Hz while simulation/input remain at 60 Hz. */
        if ((visual_frame++ & 3u) == 0u) {
            rsxDrawDemoFrame(render_clear_color(&game.render_frame), 0x18202c,
                             (u32)game.state.current, game.vehicle.fuel, game.vehicle.body_health,
                             game.vehicle.speed);
            flip();
        }
        usleep(16666);
    }

    input_shutdown();
    sysUtilUnregisterCallback(SYSUTIL_EVENT_SLOT0);
    return 0;
}
