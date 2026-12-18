idf_component_register(
    SRCS "menu_frame.c" "menu_navbar_action.c" "menu_home_action.c"
         "menu_break_action.c" "idle_screen.c"
    INCLUDE_DIRS "."
    PRIV_INCLUDE_DIRS "../DESKMOO_UI"
    REQUIRES lvgl__lvgl
    PRIV_REQUIRES encoder
)

target_compile_definitions(${COMPONENT_LIB} PRIVATE LV_LVGL_H_INCLUDE_SIMPLE)
