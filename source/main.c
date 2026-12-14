#include <stdio.h>
#include <unistd.h>
#include <ppu-types.h>
#include <sys/process.h>
#include <sysutil/sysutil.h>

static volatile int running = 1;

SYS_PROCESS_PARAM(1001, 0x100000);

static void on_exit(u64 status, u64 param, void *userdata)
{
    (void)param;
    (void)userdata;
    if (status == SYSUTIL_EXIT_GAME) {
        running = 0;
    }
}

int main(void)
{
    sysUtilRegisterCallback(SYSUTIL_EVENT_SLOT0, on_exit, NULL);

    /*
     * Núcleo inicial de la aplicación PS3. Los módulos de vídeo RSX, mando,
     * audio, física y streaming se conectarán aquí sin depender de PC.
     */
    printf("D.R.I.V.E P.A.C.I.F.I.C BetaV01\n");
    printf("PS3 native bootstrap online\n");

    while (running) {
        sysUtilCheckCallback();
        usleep(16666);
    }

    return 0;
}
