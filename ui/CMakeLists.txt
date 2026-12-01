set(ui_export_dir "${CMAKE_CURRENT_LIST_DIR}/DESKMOO_UI")
include("${ui_export_dir}/file_list_gen.cmake")

idf_component_register(
    SRCS "deskmoo_ui_app.c" "scene/scene_animation.c" ${LV_EDITOR_PROJECT_SOURCES}
    INCLUDE_DIRS "."
    PRIV_INCLUDE_DIRS "${ui_export_dir}"
    PRIV_REQUIRES lvgl__lvgl navigation
)

target_compile_definitions(${COMPONENT_LIB} PRIVATE LV_LVGL_H_INCLUDE_SIMPLE)
