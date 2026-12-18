# diff_drive_hal
diff_drive_hal for different mcu boards

#pass the usb device to docker ttyUSB0 or ttyACM0 etc.
docker run -it --rm \
  --device=/dev/ttyUSB0 \
  -v "$(pwd)":/workspace \
  pio-robotics:22.04

#to build one board e.g uno_bt_l298n etc
pio run -e uno_bt_l298n
#or to upload as well
pio run -e uno_bt_l298n -t upload --upload-port /dev/ttyUSB0
