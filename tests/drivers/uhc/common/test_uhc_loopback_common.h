/*
 * SPDX-License-Identifier: Apache-2.0
 */

#ifndef TEST_UHC_LOOPBACK_COMMON_H_
#define TEST_UHC_LOOPBACK_COMMON_H_

#include <zephyr/drivers/usb/uhc.h>

#include "test_uhc_hub_common.h"

struct test_uhc_loopback_ctx {
    /* The hub object must remain alive while child transfers are running. */
    struct usb_device hub_udev;
    struct usb_device loopback_udev;
    struct test_uhc_hub_info hub;
};

struct usb_device *test_uhc_loopback_prepare(struct test_uhc_loopback_ctx *ctx);

#endif /* TEST_UHC_LOOPBACK_COMMON_H_ */
