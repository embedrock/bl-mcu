#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <assert.h>
#include <stdint.h>
#include "app.h"
#include "bootutil/bootutil.h"
#include "bootutil/image.h"
#include "bootutil/bootutil_log.h"
#include "boot_hal.h"
#include "flash_map_backend/flash_map_backend.h"
#include "version.h"
#include "version_check.h"

void init(void){
}

static void do_boot(struct boot_rsp *rsp)
{
    struct boot_arm_vector_table *vt;
    uintptr_t flash_base;
    int rc = 0;

    /* The beginning of the image is the ARM vector table, containing
     * the initial stack pointer address and the reset vector
     * consecutively. Manually set the stack pointer and jump into the
     * reset vector
     */
    rc = flash_device_base(rsp->br_flash_dev_id, &flash_base);
    (void)rc;
    assert(rc == 0);

    if (rsp->br_hdr->ih_flags & IMAGE_F_RAM_LOAD) {
       /* The image has been copied to SRAM, find the vector table
        * at the load address instead of image's address in flash
        */
        vt = (struct boot_arm_vector_table *)(rsp->br_hdr->ih_load_addr +
                                         rsp->br_hdr->ih_hdr_size);
    } else {
        /* Using the flash address as not executing in SRAM */
        vt = (struct boot_arm_vector_table *)(flash_base +
                                         rsp->br_image_off +
                                         rsp->br_hdr->ih_hdr_size);
    }

#if defined(MCUBOOT_HAVE_LOGGING)
//    stdio_uninit();

#endif

    /* This function never returns, because it calls the secure application
     * Reset_Handler().
     */
    boot_platform_quit(vt);
}

void setup(void){
    uint32_t cnt = 0x1FFFFFF;
    while(cnt--);
    static const char *banner =
        "\r\n"
        "   ___   __         __  ___ _____ __  __\r\n"
        "  / _ ) / /   ____ /  |/  // ___// / / /\r\n"
        " / _  // /__ /___// /|_/ // /__ / /_/ / \r\n"
        "/____//____/     /_/  /_/ \\___/ \\____/  \r\n"
        "\r\n";

    printf("%s", banner);
    boot_platform_init();
    BOOT_LOG_INF("Bootloader v%s | target: %s | git: %s", FW_VERSION_STR, TARGET_NAME, FW_GIT_HASH);
    if (!is_git_hash_valid(FW_GIT_HASH)) {
        BOOT_LOG_WRN("Build has invalid or unknown git hash");
    } else if (strstr(FW_GIT_HASH, "-dirty") != NULL) {
        BOOT_LOG_WRN("Running uncommitted (dirty) build!");
    }
    BOOT_LOG_INF("Build: %s %s\n\r", FW_BUILD_DATE, FW_BUILD_TIME);
    
    struct boot_rsp rsp;
    fih_int fih_rc = FIH_FAILURE;
    FIH_CALL(boot_go, fih_rc, &rsp);
    if (fih_not_eq(fih_rc, FIH_SUCCESS)) {
        BOOT_LOG_ERR("Unable to find bootable image");
        boot_platform_noimage();
        FIH_PANIC;
    }

    BOOT_LOG_INF("Bootloader chainload address offset: 0x%x", (int)rsp.br_image_off);
    BOOT_LOG_INF("Jumping to the first image slot");
    do_boot(&rsp);

    BOOT_LOG_ERR("Something goes wrong. Boot fail!");
    boot_platform_noimage();
    FIH_PANIC;
}
