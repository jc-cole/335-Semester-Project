#include <3ds.h>
#include <stdio.h>

int main(void) {
    gfxInitDefault();
    consoleInit(GFX_TOP, NULL);
    printf("Life controller - development test\n\n");
    printf("Touch the bottom screen.\nPress START to exit.\n");
    consoleInit(GFX_BOTTOM, NULL);

    while (aptMainLoop()) {
        hidScanInput();
        if (hidKeysDown() & KEY_START) break;
        if (hidKeysHeld() & KEY_TOUCH) {
            touchPosition touch;
            hidTouchRead(&touch);
            printf("\x1b[1;1HTouch: %3u, %3u   ", touch.px, touch.py);
        }
        gfxFlushBuffers();
        gfxSwapBuffers();
        gspWaitForVBlank();
    }
    gfxExit();
    return 0;
}
