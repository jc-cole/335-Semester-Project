#include <3ds.h>
#include <arpa/inet.h>
#include <errno.h>
#include <fcntl.h>
#include <malloc.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <unistd.h>

#define SERVER_IP "10.93.173.1"
#define SERVER_PORT 49530
#define SOC_BUFFER_SIZE 0x100000
static unsigned char packet[520];
static unsigned char grid[512];
static LightLock state_lock;
static unsigned revision;
static int launch_requested, pause_requested, speed_requested, touch_requested, stopping;
static char status[80] = "Ready to draw!";
static int view_x, view_y, view_size = 64, zoom_armed;
static int presets_open;
static PrintConsole top_console;

static void set_status(const char *message) {
    LightLock_Lock(&state_lock);
    snprintf(status, sizeof(status), "%s", message);
    LightLock_Unlock(&state_lock);
}

static int wait_socket(int fd, int writing) {
    fd_set fds;
    FD_ZERO(&fds);
    FD_SET(fd, &fds);
    struct timeval timeout = {.tv_sec = 5, .tv_usec = 0};
    return select(fd + 1, writing ? NULL : &fds, writing ? &fds : NULL, NULL, &timeout);
}

static u32 checksum(const unsigned char *data, size_t length) {
    u32 crc = 0xffffffffU;
    for (size_t i = 0; i < length; ++i) {
        crc ^= data[i];
        for (int bit = 0; bit < 8; ++bit)
            crc = (crc >> 1) ^ ((crc & 1) ? 0xedb88320U : 0);
    }
    return crc ^ 0xffffffffU;
}

static int send_command(const char *command, const unsigned char *diff, size_t diff_size, const unsigned char *snapshot) {
    memset(packet, 0, sizeof(packet));
    memcpy(packet, command, 4);
    if (snapshot) memcpy(packet + 4, snapshot, sizeof(grid));
    u32 crc = checksum(packet + 4, 512);
    for (int i = 0; i < 4; ++i) packet[516 + i] = (crc >> (8 * i)) & 0xff;
    size_t packet_size = 4;
    if (memcmp(command, "LIFE", 4) == 0 || memcmp(command, "EDIT", 4) == 0) packet_size = 520;
    if (memcmp(command, "DIFF", 4) == 0) {
        memcpy(packet + 4, diff, diff_size);
        crc = checksum(diff, diff_size);
        for (int i = 0; i < 4; ++i) packet[4 + diff_size + i] = (crc >> (8 * i)) & 0xff;
        packet_size = 8 + diff_size;
    }
    int fd = socket(AF_INET, SOCK_STREAM, 0);
    if (fd < 0) { set_status("Network unavailable. Retrying..."); return 0; }
    struct sockaddr_in server = {0};
    server.sin_family = AF_INET;
    server.sin_port = htons(SERVER_PORT);
    inet_pton(AF_INET, SERVER_IP, &server.sin_addr);
    if (connect(fd, (struct sockaddr *)&server, sizeof(server)) < 0) {
        set_status("Bridge unavailable. Retrying..."); close(fd); return 0;
    }
    // libctru's SO_ERROR after a nonblocking connect can retain EINPROGRESS.
    if (fcntl(fd, F_SETFL, O_NONBLOCK) < 0) { set_status("Network setup failed."); close(fd); return 0; }
    size_t sent = 0;
    while (sent < packet_size) {
        if (wait_socket(fd, 1) <= 0) { set_status("Send timed out. Retrying..."); close(fd); return 0; }
        ssize_t n = send(fd, packet + sent, packet_size - sent, 0);
        if (n <= 0) { set_status("Send failed. Retrying..."); close(fd); return 0; }
        sent += (size_t)n;
    }
    char reply[3];
    size_t received = 0;
    while (received < sizeof(reply)) {
        if (wait_socket(fd, 0) <= 0) { set_status("Reply timed out; check display."); close(fd); return 0; }
        ssize_t n = recv(fd, reply + received, sizeof(reply) - received, 0);
        if (n <= 0) { set_status("No acknowledgement; check display."); close(fd); return 0; }
        received += (size_t)n;
    }
    int ok = memcmp(reply, "OK\n", 3) == 0;
    if (!ok || memcmp(command, "TOUC", 4) != 0)
        set_status(ok ? "Display synchronized!" : "Bridge or Arduino error.");
    close(fd);
    return ok;
}

static int send_diff(const unsigned char *snapshot, unsigned char *synced) {
    unsigned char diff[1 + 64 * 3];
    int count = 0;
    for (int y = 0; y < 64; ++y) for (int x = 0; x < 64; ++x) {
        int idx = y * 8 + x / 8, mask = 1 << (7 - x % 8);
        if ((snapshot[idx] ^ synced[idx]) & mask) {
            diff[1 + count * 3] = x; diff[2 + count * 3] = y;
            diff[3 + count * 3] = !!(snapshot[idx] & mask); ++count;
            if (count == 64) goto send_batch;
        }
    }
send_batch:
    if (count) {
        diff[0] = count;
        if (!send_command("DIFF", diff, 1 + count * 3, NULL)) return 0;
        for (int i = 0; i < count; ++i) {
            int x = diff[1 + i * 3], y = diff[2 + i * 3], idx = y * 8 + x / 8, mask = 1 << (7 - x % 8);
            if (snapshot[idx] & mask) synced[idx] |= mask; else synced[idx] &= ~mask;
        }
    }
    return 1;
}

static void network_worker(void *arg) {
    (void)arg;
    unsigned char synced[512] = {0}, snapshot[512];
    unsigned handled = 0;
    int editing = 0;
    while (1) {
        int launch, pause, speed, touch, stop;
        unsigned current;
        LightLock_Lock(&state_lock);
        stop = stopping;
        launch = launch_requested; launch_requested = 0;
        pause = pause_requested; pause_requested = 0;
        speed = speed_requested; speed_requested = 0;
        touch = touch_requested;
        current = revision;
        memcpy(snapshot, grid, sizeof(snapshot));
        LightLock_Unlock(&state_lock);
        if (stop) break;
        if (launch) {
            if (pause || speed) {
                LightLock_Lock(&state_lock);
                if (pause) pause_requested = 1;
                if (speed) speed_requested = 1;
                LightLock_Unlock(&state_lock);
            }
            if (send_command("LIFE", NULL, 0, snapshot)) { editing = 0; handled = current; }
            else { set_status("Launch failed; press A to retry."); }
        } else if (pause || speed) {
            if (!send_command(pause ? "PAUS" : "FAST", NULL, 0, NULL))
                set_status("Control failed; check display.");
            if (pause && speed) {
                LightLock_Lock(&state_lock); speed_requested = 1; LightLock_Unlock(&state_lock);
            }
        } else if (current != handled || (editing && memcmp(snapshot, synced, sizeof(synced)))) {
            if (!editing) {
                if (send_command("EDIT", NULL, 0, snapshot)) { memcpy(synced, snapshot, sizeof(synced)); editing = 1; handled = current; }
                else svcSleepThread(1000000000LL);
            } else if (!send_diff(snapshot, synced)) {
                editing = 0;
                svcSleepThread(1000000000LL);
            } else if (!memcmp(snapshot, synced, sizeof(synced))) handled = current;
        } else if (touch) {
            LightLock_Lock(&state_lock); touch_requested = 0; LightLock_Unlock(&state_lock);
            if (!send_command("TOUC", NULL, 0, NULL)) set_status("Wake failed; check connection.");
        } else svcSleepThread(25000000LL);
    }
}

static void cell(int x, int y, int alive) {
    if (x < 0 || y < 0 || x >= 64 || y >= 64) return;
    unsigned char mask = 1U << (7 - x % 8);
    if (alive) grid[y * 8 + x / 8] |= mask;
    else grid[y * 8 + x / 8] &= (unsigned char)~mask;
}

static void line(int x0, int y0, int x1, int y1, int alive) {
    int dx = abs(x1 - x0), sx = x0 < x1 ? 1 : -1;
    int dy = -abs(y1 - y0), sy = y0 < y1 ? 1 : -1, error = dx + dy;
    for (;;) {
        cell(x0, y0, alive);
        if (x0 == x1 && y0 == y1) break;
        int e2 = 2 * error;
        if (e2 >= dy) { error += dy; x0 += sx; }
        if (e2 <= dx) { error += dx; y0 += sy; }
    }
}

static void preset(int which) {
    // Coordinates follow the canonical LifeWiki patterns listed in the README.
    static const unsigned char gun[][2] = {
        {24,0}, {22,1}, {24,1}, {12,2}, {13,2}, {20,2}, {21,2}, {34,2}, {35,2},
        {11,3}, {15,3}, {20,3}, {21,3}, {34,3}, {35,3}, {0,4}, {1,4}, {10,4},
        {16,4}, {20,4}, {21,4}, {0,5}, {1,5}, {10,5}, {14,5}, {16,5}, {17,5},
        {22,5}, {24,5}, {10,6}, {16,6}, {24,6}, {11,7}, {15,7}, {12,8}, {13,8}
    };
    memset(grid, 0, sizeof(grid));
    // Return to full view so even the 36-cell-wide gun is visible in full.
    view_size = 64; view_x = view_y = zoom_armed = 0;
    if (which == 0) {
        for (size_t i = 0; i < sizeof(gun) / sizeof(gun[0]); ++i)
            cell(14 + gun[i][0], 8 + gun[i][1], 1);
    } else if (which == 1) {
        cell(31, 30, 1); cell(32, 30, 1); cell(30, 31, 1);
        cell(31, 31, 1); cell(31, 32, 1);
    } else {
        cell(29, 30, 1); cell(31, 31, 1);
        cell(28, 32, 1); cell(29, 32, 1); cell(32, 32, 1);
        cell(33, 32, 1); cell(34, 32, 1);
    }
}

static void zoom_at(int x, int y) {
    if (view_size == 16) { zoom_armed = 0; return; }
    view_size /= 2;
    view_x = x - view_size / 2; view_y = y - view_size / 2;
    if (view_x < 0) view_x = 0;
    if (view_y < 0) view_y = 0;
    if (view_x > 64 - view_size) view_x = 64 - view_size;
    if (view_y > 64 - view_size) view_y = 64 - view_size;
    zoom_armed = 0;
}

static void draw_canvas(void) {
    u8 *fb = gfxGetFramebuffer(GFX_BOTTOM, GFX_LEFT, NULL, NULL);
    int scale = 238 / view_size;
    int size = scale * view_size, left = (320 - size) / 2, top = (240 - size) / 2;
    for (int x = 0; x < 320; ++x) for (int y = 0; y < 240; ++y) {
        int r = 0, g = 0, b = 0;
        if (x >= left && x < left + size && y >= top && y < top + size) {
            int cx = (x - left) / scale + view_x, cy = (y - top) / scale + view_y;
            int on = (grid[cy * 8 + cx / 8] >> (7 - cx % 8)) & 1;
            if (on) r = g = b = 255;
        } else if (((x == left - 1 || x == left + size) && y >= top - 1 && y <= top + size) || ((y == top - 1 || y == top + size) && x >= left - 1 && x <= left + size)) {
            r = g = b = 255;
        }
        size_t pos = ((size_t)x * 240 + (239 - y)) * 3;
        fb[pos] = b; fb[pos + 1] = g; fb[pos + 2] = r;
    }
}

// A compact built-in font keeps the preset menu in the same BGR8 framebuffer
// as the canvas, without initializing a second console or loading assets.
static const unsigned char letters[26][7] = {
    [0] = {14,17,17,31,17,17,17}, [1] = {30,17,17,30,17,17,30},
    [2] = {14,17,16,16,16,17,14}, [3] = {30,17,17,17,17,17,30},
    [4] = {31,16,16,30,16,16,31}, [6] = {14,17,16,23,17,17,15},
    [8] = {31,4,4,4,4,4,31}, [10] = {17,18,20,24,20,18,17},
    [11] = {16,16,16,16,16,16,31}, [12] = {17,27,21,21,17,17,17},
    [13] = {17,25,21,19,17,17,17}, [14] = {14,17,17,17,17,17,14},
    [15] = {30,17,17,30,16,16,16}, [17] = {30,17,17,30,20,18,17},
    [19] = {31,4,4,4,4,4,4}, [20] = {17,17,17,17,17,17,14}
};

static void menu_pixel(u8 *fb, int x, int y, int r, int g, int b) {
    size_t pos = ((size_t)x * 240 + (239 - y)) * 3;
    fb[pos] = b; fb[pos + 1] = g; fb[pos + 2] = r;
}

static void menu_label(u8 *fb, const char *label, int center_y) {
    int x0 = (320 - ((int)strlen(label) * 12 - 2)) / 2;
    int y0 = center_y - 7;
    for (int i = 0; label[i]; ++i) {
        for (int row = 0; row < 7; ++row) {
            unsigned char bits = label[i] == '-' ? (row == 3 ? 31 : 0) : letters[label[i] - 'A'][row];
            for (int col = 0; col < 5; ++col) if (bits & (1 << (4 - col)))
                for (int dy = 0; dy < 2; ++dy) for (int dx = 0; dx < 2; ++dx)
                    menu_pixel(fb, x0 + i * 12 + col * 2 + dx, y0 + row * 2 + dy, 255, 255, 255);
        }
    }
}

static void draw_presets(void) {
    u8 *fb = gfxGetFramebuffer(GFX_BOTTOM, GFX_LEFT, NULL, NULL);
    memset(fb, 0, 320 * 240 * 3);
    const char *labels[] = {"GLIDER-GUN", "R-PENTOMINO", "ACORN", "BACK"};
    for (int i = 0; i < 4; ++i) {
        int top = 14 + i * 56;
        for (int y = top; y < top + 44; ++y) for (int x = 32; x < 288; ++x) {
            int edge = (x == 32 || x == 287 || y == top || y == top + 43);
            menu_pixel(fb, x, y, edge ? 105 : 10, edge ? 190 : 32, edge ? 120 : 18);
        }
        menu_label(fb, labels[i], top + 22);
    }
}

static void draw_help(void) {
    static char last_status[80];
    char current_status[80];
    LightLock_Lock(&state_lock); snprintf(current_status, sizeof(current_status), "%s", status); LightLock_Unlock(&state_lock);
    if (!strcmp(current_status, last_status)) return;
    snprintf(last_status, sizeof(last_status), "%s", current_status);
    consoleSelect(&top_console);
    consoleClear();
    printf("\x1b[2;14H\x1b[32mCONWAY'S GAME OF LIFE\x1b[0m");
    printf("\x1b[8;9H\x1b[31mA\x1b[0m  Launch       \x1b[33mB\x1b[0m  Pause / play");
    printf("\x1b[10;9H\x1b[32mY\x1b[0m  Presets      \x1b[34mX\x1b[0m  Clear canvas");
    printf("\x1b[12;9H\x1b[35mR\x1b[0m  Speed        L + stylus  Erase");
    printf("\x1b[14;10HD-pad UP: zoom, then tap grid");
    printf("\x1b[16;14HD-pad DOWN: full view");
    printf("\x1b[18;18HSTART: exit");
    printf("\x1b[26;2H%-48.48s\x1b[0m", current_status);
}

int main(void) {
    LightLock_Init(&state_lock);
    gfxInitDefault();
    gfxSetDoubleBuffering(GFX_TOP, false);
    gfxSetDoubleBuffering(GFX_BOTTOM, false);
    consoleInit(GFX_TOP, &top_console);
    gfxSetScreenFormat(GFX_BOTTOM, GSP_BGR8_OES);
    u32 *buffer = memalign(0x1000, SOC_BUFFER_SIZE);
    Result result = buffer ? socInit(buffer, SOC_BUFFER_SIZE) : -1;
    Thread worker = NULL;
    if (buffer && R_SUCCEEDED(result)) worker = threadCreate(network_worker, NULL, 32 * 1024, 0x30, -2, false);
    if (!worker) set_status("Network unavailable. Restart app.");
    int previous_x = -1, previous_y = -1, suppress_touch = 0;
    u64 last_touch_signal = 0;
    bool sent_activity = false;
    while (aptMainLoop()) {
        hidScanInput();
        u32 keys = hidKeysDown();
        u32 held = hidKeysHeld();
        if (keys & KEY_START) break;
        int changed = 0;
        LightLock_Lock(&state_lock);
        u64 now = osGetTime();
        if ((keys || (held & KEY_TOUCH)) && (!sent_activity || now - last_touch_signal >= 1000)) {
            touch_requested = 1; last_touch_signal = now; sent_activity = true;
        }
        if (keys & KEY_Y) {
            presets_open = !presets_open; zoom_armed = 0;
            previous_x = previous_y = -1; suppress_touch = 1;
            snprintf(status, sizeof(status), presets_open ? "Choose a preset or tap BACK." : "Back to canvas.");
        }
        if (presets_open && (keys & KEY_B)) {
            presets_open = 0; suppress_touch = 1;
            snprintf(status, sizeof(status), "Back to canvas.");
        } else if (!presets_open && !(keys & KEY_Y)) {
            if (keys & KEY_X) { memset(grid, 0, sizeof(grid)); changed = 1; }
            if (keys & KEY_DUP) { zoom_armed = 1; previous_x = previous_y = -1; snprintf(status, sizeof(status), "Tap the grid to zoom in."); }
            if (keys & KEY_DDOWN) { view_size = 64; view_x = view_y = zoom_armed = 0; previous_x = previous_y = -1; snprintf(status, sizeof(status), "Full 64x64 view."); }
            if (keys & KEY_A) { launch_requested = 1; snprintf(status, sizeof(status), "Launching..."); }
            if (keys & KEY_B) pause_requested = 1;
            if (keys & KEY_R) speed_requested = 1;
        }
        if (!(held & KEY_TOUCH)) suppress_touch = 0;
        if (presets_open && (keys & KEY_TOUCH) && !suppress_touch) {
            touchPosition t; hidTouchRead(&t);
            if (t.px >= 32 && t.px < 288 && t.py >= 14 && t.py < 226 && (t.py - 14) % 56 < 44) {
                int choice = (t.py - 14) / 56;
                if (choice < 3) {
                    preset(choice); changed = 1;
                    snprintf(status, sizeof(status), "Preset loaded; press A to launch.");
                } else snprintf(status, sizeof(status), "Back to canvas.");
                presets_open = 0; suppress_touch = 1;
                previous_x = previous_y = -1;
            }
        } else if (!presets_open && (held & KEY_TOUCH) && !suppress_touch) {
            touchPosition t; hidTouchRead(&t);
            int scale = 238 / view_size, size = scale * view_size;
            int left = (320 - size) / 2, top = (240 - size) / 2;
            if (t.px >= left && t.px < left + size && t.py >= top && t.py < top + size) {
                int x = view_x + (t.px - left) / scale, y = view_y + (t.py - top) / scale;
                if (zoom_armed && (keys & KEY_TOUCH)) {
                    zoom_at(x, y); previous_x = previous_y = -1;
                    suppress_touch = 1;
                    snprintf(status, sizeof(status), "Zoom: %dx%d", view_size, view_size);
                } else if (!zoom_armed) {
                    if (previous_x >= 0) line(previous_x, previous_y, x, y, !(held & KEY_L));
                    else cell(x, y, !(held & KEY_L));
                    previous_x = x; previous_y = y; changed = 1;
                }
            } else previous_x = previous_y = -1;
        } else previous_x = previous_y = -1;
        if (changed) ++revision;
        LightLock_Unlock(&state_lock);
        draw_help();
        if (presets_open) draw_presets(); else draw_canvas();
        gfxFlushBuffers(); gfxSwapBuffers(); gspWaitForVBlank();
    }
    if (worker) {
        LightLock_Lock(&state_lock); stopping = 1; LightLock_Unlock(&state_lock);
        threadJoin(worker, U64_MAX);
        threadFree(worker);
    }
    if (buffer && R_SUCCEEDED(result)) socExit();
    free(buffer);
    gfxExit();
    return 0;
}
