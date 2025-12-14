#!/bin/bash
export PATH=$(pwd)/.venv/bin:$PATH
rm -rf ble_lbs_memfault/build
.venv/bin/west build --pristine -d ble_lbs_memfault/build -b bm_nrf54l15dk/nrf54l15/cpuapp/s115_softdevice ble_lbs_memfault
