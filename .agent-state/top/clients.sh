. /tmp/sp1/env.sh
rm -f /tmp/sp1/c?.txt
./test docking_manager frame_docking pane_docking dock_site mdi_frames pane_divider pane_container pane_containers > /tmp/sp1/c1.txt 2>&1
./test dockable_pane multi_pane_frame pane_frame base_pane docking_stubs dock_bar tabs outlook_bar > /tmp/sp1/c2.txt 2>&1
./test outlook_pane tasks_pane frame_impl class_tables overrides message_maps > /tmp/sp1/c3.txt 2>&1
