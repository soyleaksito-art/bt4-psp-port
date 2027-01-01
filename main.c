#include <pspkernel.h>
#include <pspdebug.h>
#include <pspctrl.h>
#include <pspdisplay.h>

PSP_MODULE_INFO("BT4PSP", 0, 1, 0);
PSP_MAIN_THREAD_ATTR(THREAD_ATTR_USER);

int exit_callback(int arg1, int arg2, void *common) {
    sceKernelExitGame();
    return 0;
}

int callback_thread(SceSize args, void *argp) {
    int cbid = sceKernelCreateCallback("Exit Callback", exit_callback, NULL);
    sceKernelRegisterExitCallback(cbid);
    sceKernelSleepThreadCB();
    return 0;
}

int setup_callbacks(void) {
    int thid = sceKernelCreateThread("update_thread", callback_thread, 0x11, 0xFA0, 0, 0);
    if (thid >= 0) sceKernelStartThread(thid, 0, 0);
    return thid;
}

int main(void) {
    setup_callbacks();
    pspDebugScreenInit();

    sceCtrlSetSamplingCycle(0);
    sceCtrlSetSamplingMode(PSP_CTRL_MODE_ANALOG);

    int pantalla = 0; // 0 = titulo, 1 = menu
    int frame = 0;
    int start_antes = 0;
    int circulo_antes = 0;

    while (1) {
        SceCtrlData pad;
        sceCtrlReadBufferPositive(&pad, 1);

        int start_ahora = (pad.Buttons & PSP_CTRL_START) ? 1 : 0;
        int circulo_ahora = (pad.Buttons & PSP_CTRL_CIRCLE) ? 1 : 0;

        if (pantalla == 0 && start_ahora && !start_antes) pantalla = 1;
        if (pantalla == 1 && circulo_ahora && !circulo_antes) pantalla = 0;

        start_antes = start_ahora;
        circulo_antes = circulo_ahora;

        pspDebugScreenClear();

        if (pantalla == 0) {
            pspDebugScreenSetXY(26, 10);
            pspDebugScreenPrintf("BT4 PSP");
            pspDebugScreenSetXY(18, 12);
            pspDebugScreenPrintf("Dragon Ball Z Budokai Tenkaichi 4");

            if ((frame / 30) % 2 == 0) {
                pspDebugScreenSetXY(24, 20);
                pspDebugScreenPrintf("PRESS START");
            }
        } else {
            pspDebugScreenSetXY(27, 8);
            pspDebugScreenPrintf("MENU");
            pspDebugScreenSetXY(22, 12);
            pspDebugScreenPrintf("> Combate VS");
            pspDebugScreenSetXY(22, 14);
            pspDebugScreenPrintf("  Torneo");
            pspDebugScreenSetXY(22, 16);
            pspDebugScreenPrintf("  Entrenamiento");
            pspDebugScreenSetXY(18, 24);
            pspDebugScreenPrintf("Circulo: volver al titulo");
        }

        frame++;
        sceDisplayWaitVblankStart();
    }
    return 0;
}
