#include <pspkernel.h>
#include <pspdebug.h>
#include <pspctrl.h>

PSP_MODULE_INFO("HelloPSP", 0, 1, 0); /* App Metadata: HelloPSP v1.0; no special kernel stuff (arg 2) */
PSP_MAIN_THREAD_ATTR(THREAD_ATTR_USER); /* permission level = user space */

int main(void)
{

    pspDebugScreenInit(); /* terminal-ish screen */

    pspDebugScreenPrintf("Hello brotha!\n");
    pspDebugScreenPrintf("This is my first PSP APP LESSSS GOOOO\n");
    pspDebugScreenPrintf("Press [START] to exit\n");
    pspDebugScreenPrintf("But why do you want to exit bruh\n");

    sceCtrlSetSamplingCycle(0); /* input polling speed */
    sceCtrlSetSamplingMode(PSP_CTRL_MODE_ANALOG); /* report analog (joystick) along with digital (button) inputs */

    while(1)
    {
        SceCtrlData pad;
        sceCtrlReadBufferPositive(&pad, 1); /* non-blocking */
        /* positive means pressed, negative means not pressed */

        if(pad.Buttons & PSP_CTRL_START)
            break;
    }

    sceKernelExitGame();

    return 0;
}
