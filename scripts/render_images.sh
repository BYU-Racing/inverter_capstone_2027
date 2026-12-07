#!/usr/bin/env bash

# Runs the export_kicad.sh script for each board in the repo
# Add lines to this list as you make new boards

bash scripts/export_kicad.sh power/switches/V1_pcb HV_mosfets_V1 power/switches/imagesV1
bash scripts/export_kicad.sh power/switches/V2_pcb HV_mosfets_V2 power/switches/imagesV2
bash scripts/export_kicad.sh power/gate_driver/gate_driver_hat gate_driver_hat power/gate_driver/images
bash scripts/export_kicad.sh controls/control_board/PCB/inverter_master_pcb inverter_master_pcb controls/control_board/PCB/images
bash scripts/export_kicad.sh controls/control_board/PCB/inverter_control_pcb_v2 inverter_control_pcb_v2 controls/control_board/PCB/images_v2
bash scripts/export_kicad.sh controls/resolver_afe/pcb resolver_afe controls/resolver_afe/images

