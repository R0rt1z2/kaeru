//
// SPDX-FileCopyrightText: 2026 joggie <joggie@joggie.net>
// SPDX-License-Identifier: AGPL-3.0-or-later
//

#pragma once

#define BOARD_NAME          "Echo Studio (1st Generation)"
#define RECOVERY_PARTITION  "swdl"

#define HAVE_BOOT_KEYS

#define GPIO_KEY_VOLUME_UP                93
#define GPIO_KEY_VOLUME_DOWN              92
#define GPIO_KEY_ACTION                   42
#define GPIO_KEY_MUTE                     14

// Verified against octave LK 6f7225e-20230407_021107 (base 0x41E00000)
#define MDELAY_FUNC_ADDR                  0x41E127A8
#define THREAD_SLEEP_FUNC_ADDR            0x41E1B56C

#define FB_CMD_FLASH_FUNC_ADDR            0x41E1F90C
#define FB_CMD_ERASE_FUNC_ADDR            0x41E1FA54
#define FB_CMD_REBOOT_FUNC_ADDR           0x41E1EA74
#define FB_CMD_REBOOT_RECOVERY_FUNC_ADDR  0x41E1E950

#define FB_FLASH_CMD_REGISTER_CALLER      0x41E1E462
#define FB_ERASE_CMD_REGISTER_CALLER      0x41E1E476
#define FB_REBOOT_CMD_REGISTER_CALLER     0x41E1E4A0
#define FB_REBOOT_BL_CMD_REGISTER_CALLER  0x41E1E4B4
#define FB_SET_ACTIVE_CMD_REGISTER_CALLER 0x41E1E55E
#define FB_IDME_CMD_REGISTER_CALLER       0x41E1DB0A

#define FB_INIT_LOG_FUNC_CALLER_ADDR      0x41E1E3BC

#define GET_BOOT_PART_FUNC_ADDR           0x41E19790
#define GET_BOOT_PART_FUNC_CALLER_ADDR    0x41E1D4EE
#define GET_ACTIVE_SLOT_FUNC_CALLER_ADDR  0x41E1D4E8

// HAVE_EARLY_INIT / HAVE_LATE_INIT / HAVE_FASTBOOT_INIT /
// HAVE_FASTBOOT_CMD_REBOOT are not implemented yet.

#define BOOTIMG_CMDLINE_PRINT_CALL_ADDR   0x41E119D0
#define KERNEL_64BIT_FLAG_ADDR            0x41E423F0

#define MT_GET_GPIO_IN_FUNC_ADDR          0x41E0F3BE
#define MT_SET_GPIO_DIR_FUNC_ADDR         0x41E0F34E
#define MT_SET_GPIO_PULL_EN_FUNC_ADDR     0x41E0F36A
#define MT_SET_GPIO_PULL_SEL_FUNC_ADDR    0x41E0F386
#define MT_SET_GPIO_MODE_FUNC_ADDR        0x41E0F3D8

#define LK_BOOT_MODE_SELECT_CALL_ADDR     0x41E10B4A
#define MTK_DETECT_PMIC_JUST_RST_ADDR     0x41E128F4
#define IDME_BOOT_MODE_FUNC_ADDR          0x41E0030C
#define PMIC_READ_FUNC_ADDR               0x41E12FD0
#define PMIC_WRITE_FUNC_ADDR              0x41E12D96
#define RTC_WRITEIF_UNLOCK_FUNC_ADDR      0x41E13002
#define RTC_WRITE_TRIGGER_FUNC_ADDR       0x41E12FE8
#define BOOT_ARG_PTR_ADDR                 0x41E00020

#define UNLOCK_CHECK_FUNC_ADDR            0x41E0196C
#define SELINUX_CMDLINE_FUNC_ADDR         0x41E1D448
#define VERITY_CMDLINE_FUNC_ADDR          0x41E1E7E0
#define CMDLINE_APPEND_FUNC_ADDR          0x41E1BF8C

// Boot path branch that appends "skip_initramfs" for BOOTMODE_NORMAL.
// Octave's stock Fire OS is system-as-root; keep the ramdisk usable for
// Linux/techOS boot images instead.
#define SKIP_INITRAMFS_BRANCH_ADDR        0x41E1D7A8
