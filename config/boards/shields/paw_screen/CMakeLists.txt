if(CONFIG_ZMK_DISPLAY)
  # 只用到 lvgl.h 和 zephyr 头文件；不依赖 ZMK 的 include 路径
  zephyr_library_sources(custom_status_screen.c)
endif()
