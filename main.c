#include <pspkernel.h>
#include <pspdebug.h>
#include <pspdisplay.h>

PSP_MODULE_INFO("BT4 PSP", 0, 1, 0);
PSP_MAIN_THREAD_ATTR(THREAD_ATTR_USER);

int main(void) {
    pspDebugScreenInit();

    while (1) {
        pspDebugScreenSetXY(18, 15);
        pspDebugScreenPrintf("BT4 PSP");
        pspDebugScreenSetXY(10, 17);
        pspDebugScreenPrintf("Primera version en camino");
        sceDisplayWaitVblankStart();
    }

    return 0;
}
