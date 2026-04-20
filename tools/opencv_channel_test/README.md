# OpenCV Channel Test

This is a minimal standalone test for verifying OpenCV channel order.

## Build

```bash
cd /home/wangj/rm/Pacific_doorlock_sniper/tools/opencv_channel_test
mkdir -p build
cd build
cmake ..
make -j
```

## Run

```bash
./opencv_channel_test
```

Expected terminal output:

- Red block raw bytes should be `[0, 0, 255]`
- Green block raw bytes should be `[0, 255, 0]`
- Blue block raw bytes should be `[255, 0, 0]`

That demonstrates OpenCV `CV_8UC3` is conventionally handled as `BGR` in this code path.
