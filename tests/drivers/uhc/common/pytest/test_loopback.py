# Copyright (c) 2026 Roman Leonov <jam_roma@yahoo.com>
# SPDX-License-Identifier: Apache-2.0

from twister_harness import DeviceAdapter

def test_interrupt_loopback_direct(
    unlaunched_duts: list[DeviceAdapter],
):
    assert len(unlaunched_duts) == 2

    host = unlaunched_duts[0]    # Host DUT
    device = unlaunched_duts[1]  # Device DUT

    device.launch()
    host.launch()

    # Run existing C ztest suite
    lines = host.readlines_until(
        regex=r"PROJECT EXECUTION (SUCCESSFUL|FAILED)",
        timeout=120,
    )

    assert any(
        "PROJECT EXECUTION SUCCESSFUL" in line
        for line in lines
    ), "UHC interrupt loopback test failed"