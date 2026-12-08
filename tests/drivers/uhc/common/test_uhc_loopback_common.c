/*
 * SPDX-License-Identifier: Apache-2.0
 */

#include <zephyr/ztest.h>
#include <zephyr/sys/byteorder.h>
#include <zephyr/sys/util.h>
#include <zephyr/usb/usb_ch9.h>

#include "test_uhc_common.h"
#include "test_uhc_loopback_common.h"

#define TEST_HUB_ADDR        1U
#define TEST_HUB_IFACE       0U
#define TEST_HUB_PORT        2U
#define TEST_CHILD_ADDR      2U
#define TEST_DIRECT_ADDR     1U

#define LOOPBACK_VID         0x2FE3U
#define LOOPBACK_PID         0x0100U

struct usb_device *test_uhc_loopback_prepare(struct test_uhc_loopback_ctx *ctx)
{
    struct usb_cfg_descriptor cfg;
    struct usb_device *udev;
    enum usb_device_speed speed;

    zassert_not_null(ctx, "Loopback context is NULL");
    udev = &ctx->loopback_udev;
    test_uhc_init();

    if (IS_ENABLED(CONFIG_UHC_TEST_HUB)) {
        test_uhc_prepare_addressed_device(&ctx->hub_udev, &speed,
                                          TEST_HUB_ADDR);
        ctx->hub_udev.speed = speed;
        ctx->hub_udev.level = 1U;

        zassert_equal(speed, USB_SPEED_SPEED_HS,
                      "Expected high-speed hub on root port");

        test_uhc_hub_init(&ctx->hub_udev, TEST_HUB_IFACE, &ctx->hub);
        test_uhc_hub_power_ports(&ctx->hub_udev, &ctx->hub);
        test_uhc_hub_prepare_child(&ctx->hub_udev, TEST_HUB_PORT,
                                   TEST_CHILD_ADDR, udev);
    } else {
        test_uhc_prepare_addressed_device(udev, &speed, TEST_DIRECT_ADDR);
        /* The existing enumeration helper returns speed separately. */
        udev->speed = speed;
        udev->level = 1U;
    }

    zassert_equal(udev->speed, USB_SPEED_SPEED_FS,
                  "Expected full-speed loopback device");
    zassert_equal(sys_le16_to_cpu(udev->dev_desc.idVendor), LOOPBACK_VID,
                  "Unexpected loopback VID");
    zassert_equal(sys_le16_to_cpu(udev->dev_desc.idProduct), LOOPBACK_PID,
                  "Unexpected loopback PID");

    test_uhc_dev_get_cfg_desc(udev, &cfg, sizeof(cfg));
    zassert_equal(cfg.bDescriptorType, USB_DESC_CONFIGURATION,
                  "Invalid configuration descriptor");
    zassert_equal(cfg.bNumInterfaces, 1U,
                  "Expected one loopback interface");
    test_uhc_dev_set_config(udev, cfg.bConfigurationValue);

    return udev;
}
