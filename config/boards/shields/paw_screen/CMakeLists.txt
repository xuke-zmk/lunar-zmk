if(CONFIG_ZMK_DISPLAY)
  # 编进 app 目标，才能拿到 ZMK 的 include 路径（zephyr 库拿不到）
  target_sources(app PRIVATE custom_status_screen.c)
endif()
