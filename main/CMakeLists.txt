# Display rendering and existing visual assets only. No protocol generation,
# sensor drivers, forwarding, GPS or persistent accounting in this application.
idf_component_register(
    SRCS
        "main.c"
        "speedo_input.c"
        "speedo_preview.c"
        "display_dsi_compat.c"
        "tach_ui/ui.c"
        "tach_ui/screens/ui_Screen1.c"
        "tach_ui/fonts/tach_digits.c"
        "tach_ui/fonts/speedo_digits_170.c"
        "tach_ui/fonts/speedo_text_28.c"
        "tach_ui/images/ui_img_1656279599.c"
        "tach_ui/fonts/ui_font_DotoLarge.c"
        "tach_ui/fonts/ui_font_Doto_48.c"
        "tach_ui/fonts/school_bell_48.c"
        "tach_ui/images/ui_img_sti_logo_png.c"
        "tach_ui/boot/boot_screen.c"
    INCLUDE_DIRS "./tach_ui" "."
    EMBED_FILES "tach_ui/images/speedo_face.rgb565" "tach_ui/images/boost_face.rgb565"
)

# Preserve the hardware-validated ESP32-P4 revision compatibility wrapper.
target_link_libraries(${COMPONENT_LIB} INTERFACE
    "-Wl,--wrap=esp_lcd_new_dsi_bus"
    "-Wl,--undefined=__wrap_esp_lcd_new_dsi_bus"
)

# Opt-in local fixture; the approved demo is the default.
if(SPEEDO_TELEMETRY_PREVIEW)
    target_compile_definitions(${COMPONENT_LIB} PRIVATE SPEEDO_TELEMETRY_PREVIEW=1)
endif()
