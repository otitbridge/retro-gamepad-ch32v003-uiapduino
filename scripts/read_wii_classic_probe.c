// SPDX-License-Identifier: MIT
// Read Classic format 1 samples from the diagnostic sketch on interface 0.
#include <libusb.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

int main(int argc, char **argv) {
    const int showTriggers = argc == 2 && strcmp(argv[1], "--trigger-probe") == 0;
    if (argc != 1 && !showTriggers) {
        fprintf(stderr, "Usage: %s [--trigger-probe]\n", argv[0]);
        return 2;
    }
    if (libusb_init(NULL)) return 1;
    libusb_device_handle *dev = libusb_open_device_with_vid_pid(NULL, 0x20d6, 0xa711);
    if (!dev) {
        fputs("Connect the Wii diagnostic board as the only compatible gamepad.\n", stderr);
        libusb_exit(NULL);
        return 1;
    }
    unsigned char r[8], previous[8];
    int first = 1, status = 0;
    for (int i = 0; i < 600; ++i) {
        int n = libusb_control_transfer(dev, 0xa1, 1, 0x100, 0, r, sizeof(r), 500);
        if (n != sizeof(r)) {
            fprintf(stderr, "GET_REPORT returned %d\n", n);
            status = 1;
            break;
        }
        if (first || memcmp(previous, r, sizeof(r))) {
            if (r[7] & 1) {
                static const char *names[] = {"Y","A","B","X","L","R","ZL","ZR",NULL,"Plus",NULL,"Minus"};
                unsigned buttons = r[0] | ((unsigned)r[1] << 8);
                printf("buttons:");
                for (unsigned bit=0; bit<sizeof(names)/sizeof(names[0]); ++bit)
                    if (names[bit] && (buttons & (1u << bit))) printf(" %s", names[bit]);
                if (r[7] & 2) printf(" Home");
                printf(" hat=%u LX=%u LY=%u RX=%u RY=%u", r[2] & 15, r[3]/4, (252-r[4])/4, r[5]/8, (248-r[6])/8);
                if (showTriggers)
                    printf(" LT=%u RT=%u", (r[7] >> 2) & 31, ((r[2] >> 4) << 1) | (r[7] >> 7));
                putchar('\n');
            } else puts("Waiting for a valid Classic Controller sample");
            fflush(stdout);
            memcpy(previous, r, sizeof(r));
            first = 0;
        }
        usleep(50000);
    }
    libusb_close(dev);
    libusb_exit(NULL);
    return status;
}
